"""Reconecta arquivos ausentes num projeto AutoMake existente.

Nao procura alternativas semanticamente similares; apenas correspondencias exatas
nas pastas indicadas explicitamente. Nao executa dados do projeto.
"""
import argparse
import json
import os
from pathlib import Path, PurePosixPath

from automake_import import resolve_assets, ImportErrorAutoMake


def _check_media_path(name):
    if not isinstance(name, str) or not name or "\\" in name or ":" in name:
        raise ImportErrorAutoMake("Nome de mídia inseguro no projeto")
    path = PurePosixPath(name)
    if path.is_absolute() or any(part in ("", ".", "..") for part in name.split("/")):
        raise ImportErrorAutoMake("Caminho de mídia inseguro no projeto")


def relink_project(project_file, media_folders):
    target = Path(project_file).resolve()
    data = json.loads(target.read_text(encoding="utf-8"))
    if not isinstance(data, dict) or data.get("projectVersion") != "0.1.0":
        raise ImportErrorAutoMake("Versão de projeto incompatível")
    assets, clips = data.get("assets"), data.get("clips")
    if not isinstance(assets, list) or not isinstance(clips, list):
        raise ImportErrorAutoMake("Projeto sem ativos ou clipes válidos")
    ids = set()
    for asset in assets:
        if not isinstance(asset, dict) or not isinstance(asset.get("id"), str):
            raise ImportErrorAutoMake("Mídia com ID inválido")
        if asset["id"] in ids:
            raise ImportErrorAutoMake("ID de mídia duplicado")
        ids.add(asset["id"])
        _check_media_path(asset.get("fileName"))
    linked = resolve_assets(assets, media_folders)
    warnings = []
    resolved_clips = []
    for clip in clips:
        if not isinstance(clip, dict):
            raise ImportErrorAutoMake("Clipe inválido")
        current = dict(clip)
        asset_id = current.get("assetId")
        if asset_id:
            if asset_id not in linked:
                raise ImportErrorAutoMake("Referência de mídia inexistente")
            asset = linked[asset_id]
            missing = asset["status"] == "missing"
            current["status"] = "missing" if missing else "ready"
            current["resolvedPath"] = asset["resolvedPath"]
            if missing:
                warnings.append(f"Mídia ausente: {asset['fileName']} (clip {current.get('id', '?')})")
        resolved_clips.append(current)
    data["assets"] = [linked[asset["id"]] for asset in assets]
    data["clips"] = resolved_clips
    data["warnings"] = warnings
    # Mesma pasta para garantir rename atômico quando o filesystem permitir.
    temp = target.with_name(target.name + ".tmp")
    temp.write_text(json.dumps(data, ensure_ascii=False, indent=2), encoding="utf-8")
    os.replace(temp, target)
    return data


def main():
    parser = argparse.ArgumentParser(description="Reconectar mídias por nome/caminho exatos")
    parser.add_argument("project", help="Caminho project.automake.json")
    parser.add_argument("--media-dir", action="append", required=True, help="Pasta permitida de mídia (repetível)")
    args = parser.parse_args()
    try:
        project = relink_project(args.project, args.media_dir)
    except (OSError, ImportErrorAutoMake, ValueError) as exc:
        parser.error(str(exc))
    print(f"Clipes: {len(project['clips'])} | arquivos ausentes: {len(project['warnings'])}")
    for warning in project["warnings"]:
        print("AVISO:", warning)


if __name__ == "__main__":
    main()
