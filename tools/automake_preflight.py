"""Preflight de roteiro para a IA: diagnóstico conservador e sem gravação do projeto."""
import argparse
import json
import re
from fractions import Fraction
from pathlib import Path
from automake_import import load_script, make_project, ImportErrorAutoMake

PROFILE_PATH = Path(__file__).resolve().parents[1] / "schemas" / "automake-render-capabilities-v1.json"


def analyze(script_path, media_dirs=()):
    caps = json.loads(PROFILE_PATH.read_text(encoding="utf-8"))
    issues = []
    def add(severity, code, message, clip_id=None):
        issue = {"severity": severity, "code": code, "message": message}
        if clip_id is not None:
            issue["clipId"] = clip_id
        issues.append(issue)
    def result(clips=0, missing=0, duration=0):
        compatible = not any(i["severity"] == "error" for i in issues)
        return {"capabilityVersion": caps["capabilityVersion"], "compatible": compatible,
                "readyForMediaCheck": compatible and missing == 0,
                "clips": clips, "missingMediaClips": missing, "durationFrames": duration,
                "issues": issues}
    try:
        script = load_script(script_path)
        project = make_project(script, media_dirs)
    except (ImportErrorAutoMake, OSError, TypeError, ValueError) as exc:
        add("error", "invalid_script", str(exc))
        return result()
    p = project["video"]
    lim = caps["limits"]
    if p["width"] > lim["maxWidth"] or p["height"] > lim["maxHeight"] or p["width"] % 2 or p["height"] % 2:
        add("error", "render_dimensions", "Use dimensões pares, até 7680x4320; 1920x1080 recomendado.")
    fps = Fraction(p["fps"]["num"], p["fps"]["den"])
    if not any(p == q for q in caps["verifiedProfiles"]):
        add("warning", "profile_unverified", "Perfil fora dos três perfis Full HD testados; validar no Windows.")
    if set(script) - {"schemaVersion", "project", "assets", "scenes", "narration", "export"}:
        add("error", "unknown_root_fields", "O roteiro contém campos raiz sem contrato de execução.")
    for asset in script["assets"]:
        if any(part in ("", ".", "..") for part in asset["fileName"].split("/")):
            add("error", "asset_path", "Use caminhos relativos sem partes vazias, . ou ...")
    narration = script.get("narration")
    if narration is not None and narration.get("mode") not in caps["narrationModes"]:
        add("error", "narration_mode", "Somente narração importada é executável; TTS ainda não é implementado.")
    export = script.get("export", caps["export"])
    if not isinstance(export, dict) or any(export.get(k) != v for k,v in caps["export"].items()) or set(export) - set(caps["export"]):
        add("error", "export_profile", "A exportação atual usa MP4 H.264/AAC.")
    clips = project["clips"]
    if not 1 <= len(clips) <= lim["maxClips"]:
        add("error", "clip_count", "Quantidade de clipes fora do limite do motor.")
    groups = {}
    missing = 0
    end = 0
    common = {"id", "type", "assetId", "track", "startFrame", "durationFrames", "sourceInFrame",
              "sceneId", "timelineStartFrame", "status", "resolvedPath"}
    for clip in clips:
        key, kind, track = clip["id"], clip["type"], clip["track"]
        start, length = clip["timelineStartFrame"], clip["durationFrames"]
        end = max(end, start + length)
        if kind not in caps["renderedTypes"]:
            add("error", "unsupported_type", f"Tipo {kind} ainda não renderizável.", key)
        if track > lim["maxTrack"] or start+length > lim["maxFrame"]:
            add("error", "render_range", "Faixa ou duração acima do limite do motor.", key)
        groups.setdefault(("audio" if kind == "audio" else "visual", track), []).append((start, start+length, key))
        if clip["status"] == "missing":
            missing += 1
            add("warning", "missing_media", "Mídia não encontrada nas pastas fornecidas; placeholder preservado.", key)
        supported = common | ({"text", "style", "animation"} if kind == "text" else set())
        for field in sorted(set(clip) - supported):
            add("error", "unsupported_field", f"Campo {field} ainda não tem execução fiel neste motor.", key)
        if kind == "text":
            text = clip.get("text")
            style = clip.get("style", {})
            animation = clip.get("animation", {})
            if not isinstance(text, str) or not text.strip() or len(text) > caps["text"]["maxCharacters"]:
                add("error", "title_text", "Título vazio ou acima de 4000 caracteres.", key)
            if not isinstance(style, dict):
                add("error", "title_style", "style precisa ser objeto.", key)
            else:
                size = style.get("fontSize", 48)
                color = style.get("color", "#FFFFFF")
                if set(style)-{"fontSize","color"} or type(size) is not int or not 8 <= size <= 240 or not isinstance(color, str) or not re.fullmatch(caps["text"]["colorPattern"], color):
                    add("error", "title_style", "Estilo suportado: fontSize 8–240 e color #RRGGBB.", key)
            if not isinstance(animation, dict):
                add("error", "title_animation", "animation precisa ser objeto.", key)
            elif animation:
                fade = animation.get("durationFrames")
                if set(animation) != {"preset","durationFrames"} or animation.get("preset") != "fade-in" or type(fade) is not int or not 2 <= fade <= length:
                    add("error", "title_animation", "Somente fade-in de 2 a durationFrames quadros.", key)
        if kind == "video":
            add("info", "video_audio_hidden", "O áudio do vídeo fonte não é misturado; use clipe de áudio separado.", key)
    if len(groups) > lim["maxTrackGroups"]:
        add("error", "track_groups", "Mais de 128 grupos de faixa áudio/visual.")
    for group, intervals in groups.items():
        furthest = -1
        previous = None
        for start, stop, key in sorted(intervals):
            if start < furthest:
                add("error", "overlap", f"Sobreposição na faixa {group[1]} ({group[0]}) com {previous}.", key)
            if stop > furthest:
                furthest, previous = stop, key
    scene_end = max(s["startFrame"]+s["durationFrames"] for s in script["scenes"])
    if end < scene_end:
        add("warning", "trailing_gap", "O motor termina no último clipe; a última cena contém tempo vazio não garantido.")
    if Fraction(end, 1)/fps > lim["maxPreviewSeconds"]:
        add("warning", "preview_duration", "Prévia atual limitada a 30 minutos; exportação tem limites próprios.")
    return result(len(clips), missing, end)


def main():
    parser = argparse.ArgumentParser(description="Verificar roteiro JSON antes de importar no AutoMake")
    parser.add_argument("script", type=Path)
    parser.add_argument("--media-dir", action="append", default=[])
    parser.add_argument("--require-media", action="store_true", help="Falhar também com mídias ausentes")
    args = parser.parse_args()
    report = analyze(args.script, args.media_dir)
    print(json.dumps(report, ensure_ascii=False, indent=2))
    return 0 if report["compatible"] and (not args.require_media or report["readyForMediaCheck"]) else 2


if __name__ == "__main__":
    raise SystemExit(main())
