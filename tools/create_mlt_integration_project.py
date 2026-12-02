"""Gera project.automake.json de integração para render com MLT (arquivos de teste existentes).

Exige que clips sejam fornecidos explicitamente pelo workflow. Não gera código executável.
"""
import argparse
import json
from pathlib import Path


def create_project(destination, video_a, video_b, audio, with_text=False):
    for f in (video_a, video_b, audio):
        if not Path(f).is_file():
            raise FileNotFoundError(f)
    result = {
        "projectVersion": "0.1.0",
        "sourceSchemaVersion": "1.0.0",
        "title": "MLT integration via Qt",
        "video": {"width": 640, "height": 360, "fps": {"num": 30, "den": 1}},
        "clips": [
            {"id":"background", "type":"video", "track":0, "timelineStartFrame":0,
             "durationFrames":90, "status":"ready", "resolvedPath":str(Path(video_a).resolve())},
            {"id":"overlay", "type":"video", "track":1, "timelineStartFrame":30,
             "durationFrames":60, "status":"ready", "resolvedPath":str(Path(video_b).resolve())},
            {"id":"voice", "type":"audio", "track":2, "timelineStartFrame":0,
             "durationFrames":90, "status":"ready", "resolvedPath":str(Path(audio).resolve())}
        ],
        "assets": [], "warnings": [], "editable": True
    }
    if with_text:
        result["clips"].append({
            "id": "title", "type": "text", "track": 3,
            "timelineStartFrame": 5, "durationFrames": 45,
            "status": "ready", "text": "AUTO MAKE",
            "style": {"fontSize": 64, "color": "#FFFFFF"},
            "animation": {"preset": "fade-in", "durationFrames": 12}
        })
    dest = Path(destination)
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(json.dumps(result, ensure_ascii=False, indent=2)+"\n", encoding="utf-8")
    return dest


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--destination", required=True)
    p.add_argument("--background", required=True)
    p.add_argument("--overlay", required=True)
    p.add_argument("--audio", required=True)
    p.add_argument("--with-text", action="store_true", help="Adicionar título e fade-in de teste")
    args = p.parse_args()
    path = create_project(args.destination, args.background, args.overlay, args.audio, args.with_text)
    print(path)


if __name__ == "__main__":
    main()
