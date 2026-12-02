"""Importador de referência AutoMake v1. Somente stdlib; não executa o JSON."""
import argparse
import json
import os
import shutil
from pathlib import Path

MAX_BYTES = 8 * 1024 * 1024
MAX_ITEMS = 10000

class ImportErrorAutoMake(ValueError):
    pass

def required_int(value, label, minimum=0, maximum=10_000_000):
    if type(value) is not int or not minimum <= value <= maximum:
        raise ImportErrorAutoMake(f"{label}: inteiro entre {minimum} e {maximum} esperado")
    return value

def load_script(path):
    path = Path(path)
    if path.stat().st_size > MAX_BYTES:
        raise ImportErrorAutoMake("Arquivo de instruções excede 8 MiB")
    try:
        data = json.loads(path.read_text(encoding="utf-8"))
    except (UnicodeError, json.JSONDecodeError) as exc:
        raise ImportErrorAutoMake(f"JSON inválido: {exc}") from exc
    if not isinstance(data, dict) or data.get("schemaVersion") != "1.0.0":
        raise ImportErrorAutoMake("schemaVersion 1.0.0 obrigatório")
    p = data.get("project")
    if not isinstance(p, dict) or not isinstance(p.get("title"), str) or not p["title"].strip():
        raise ImportErrorAutoMake("project.title obrigatório")
    for field in ("width", "height"):
        required_int(p.get(field), "project." + field, 64, 16384)
    fps = p.get("fps")
    if not isinstance(fps, dict):
        raise ImportErrorAutoMake("project.fps obrigatório")
    required_int(fps.get("num"), "fps.num", 1, 240000)
    required_int(fps.get("den"), "fps.den", 1, 1001)
    for field in ("assets", "scenes"):
        if not isinstance(data.get(field), list) or len(data[field]) > MAX_ITEMS:
            raise ImportErrorAutoMake(f"{field}: lista inválida ou muito grande")
    if not data["scenes"]:
        raise ImportErrorAutoMake("Pelo menos uma cena é obrigatória")
    ids = set()
    asset_kinds = {}
    for asset in data["assets"]:
        if not isinstance(asset, dict) or not isinstance(asset.get("id"), str) or not asset["id"] or asset["id"] in ids:
            raise ImportErrorAutoMake("ID de mídia vazio ou duplicado")
        ids.add(asset["id"])
        asset_kinds[asset["id"]] = asset.get("kind")
        if asset.get("kind") not in ("image", "video", "audio", "model3d"):
            raise ImportErrorAutoMake("Tipo de mídia inválido")
        name = asset.get("fileName")
        if not isinstance(name, str) or not name or Path(name).is_absolute() or '\\' in name or ':' in name or any(x in ('.', '..') for x in Path(name).parts):
            raise ImportErrorAutoMake("fileName deve ser um caminho relativo seguro usando /")
    scene_ids = set()
    global_element_ids = set()
    for scene in data["scenes"]:
        if not isinstance(scene, dict) or not isinstance(scene.get("elements"), list) or len(scene["elements"]) > MAX_ITEMS:
            raise ImportErrorAutoMake("Cena inválida")
        if not isinstance(scene.get("id"), str) or not scene["id"] or scene["id"] in scene_ids:
            raise ImportErrorAutoMake("ID de cena vazio ou duplicado")
        scene_ids.add(scene["id"])
        start = required_int(scene.get("startFrame"), "scene.startFrame")
        duration = required_int(scene.get("durationFrames"), "scene.durationFrames", 1)
        for e in scene["elements"]:
            if not isinstance(e, dict) or not isinstance(e.get("id"), str) or not e["id"] or e["id"] in global_element_ids:
                raise ImportErrorAutoMake("Elemento sem ID ou duplicado no projeto")
            global_element_ids.add(e["id"])
            if e.get("type") not in ("image", "video", "audio", "text", "shape", "scene3d"):
                raise ImportErrorAutoMake("Tipo de elemento inválido")
            required_int(e.get("track"), "element.track", 0, 1000)
            loc = required_int(e.get("startFrame"), "element.startFrame")
            dur = required_int(e.get("durationFrames"), "element.durationFrames", 1)
            if loc + dur > duration:
                raise ImportErrorAutoMake("Elemento ultrapassa o fim da cena")
            if e.get("assetId") is not None and e["assetId"] not in ids:
                raise ImportErrorAutoMake("assetId inexistente")
            if e["type"] in ("image", "video", "audio", "scene3d"):
                if not e.get("assetId"):
                    raise ImportErrorAutoMake("Elemento de mídia sem assetId")
                expected = "model3d" if e["type"] == "scene3d" else e["type"]
                if asset_kinds[e["assetId"]] != expected:
                    raise ImportErrorAutoMake("Tipo de mídia incompatível com elemento")
    return data

def resolve_assets(assets, folders):
    out = {}
    bases = [Path(p).resolve() for p in folders]
    for a in assets:
        match = None
        for base in bases:
            candidate = (base / a["fileName"]).resolve()
            try:
                candidate.relative_to(base)
            except ValueError:
                continue
            if candidate.is_file():
                match = str(candidate)
                break
        out[a["id"]] = {**a, "status": "found" if match else "missing", "resolvedPath": match}
    return out

def make_project(script, folders):
    assets = resolve_assets(script["assets"], folders)
    clips = []
    warnings = []
    for scene in script["scenes"]:
        origin = scene["startFrame"]
        for e in scene["elements"]:
            asset = assets.get(e.get("assetId"))
            state = "missing" if asset and asset["status"] == "missing" else "ready"
            clip = {**e, "sceneId": scene["id"], "timelineStartFrame": origin + e["startFrame"],
                    "status": state, "resolvedPath": asset["resolvedPath"] if asset else None}
            clips.append(clip)
            if state == "missing":
                warnings.append(f"Mídia ausente: {asset['fileName']} (clip {e['id']})")
    return {"projectVersion": "0.1.0", "sourceSchemaVersion": script["schemaVersion"],
            "title": script["project"]["title"], "video": {k:script["project"][k] for k in ("width", "height", "fps")},
            "assets": list(assets.values()), "clips": sorted(clips, key=lambda x:(x["timelineStartFrame"],x["track"])),
            "warnings": warnings, "editable": True}

def write_project(script_file, output_dir, media_dirs):
    data = load_script(script_file)
    project = make_project(data, media_dirs)
    root = Path(output_dir).resolve()
    root.mkdir(parents=True, exist_ok=True)
    inp = root / "input"
    inp.mkdir(exist_ok=True)
    for folder in ("cache", "renders", "proxies", "thumbnails", "logs"):
        (root / folder).mkdir(exist_ok=True)
    # JSON não é código: preservar a fonte do usuário sem executar nada.
    shutil.copy2(script_file, inp / "automake-script.json")
    target = root / "project.automake.json"
    temp = root / "project.automake.json.tmp"
    temp.write_text(json.dumps(project, ensure_ascii=False, indent=2), encoding="utf-8")
    os.replace(temp, target)
    return target, project

def main():
    p = argparse.ArgumentParser(description="Importador AutoMake JSON v1")
    p.add_argument("script", help="Arquivo JSON da IA")
    p.add_argument("--media-dir", action="append", default=[], help="Pasta local autorizada para busca")
    p.add_argument("--output-dir", required=True, help="Pasta do novo projeto")
    args = p.parse_args()
    try:
        path, proj = write_project(args.script, args.output_dir, args.media_dir)
    except (ImportErrorAutoMake, OSError) as err:
        p.error(str(err))
    print(f"Projeto criado: {path}")
    print(f"Clipes: {len(proj['clips'])}; mídias ausentes: {len(proj['warnings'])}")
    for warning in proj["warnings"]:
        print("AVISO:", warning)

if __name__ == '__main__':
    main()
