"""Verifica a saída MP4 de uma montagem AutoMake usando FFprobe local."""
import argparse
import json
import subprocess
from fractions import Fraction
from pathlib import Path


def validate(probe_data, expected):
    streams = probe_data.get("streams", [])
    video = next((s for s in streams if s.get("codec_type") == "video"), None)
    audio = next((s for s in streams if s.get("codec_type") == "audio"), None)
    if video is None or audio is None:
        raise ValueError("Saída deve conter vídeo e áudio")
    if video.get("codec_name") != "h264" or audio.get("codec_name") != "aac":
        raise ValueError("Codecs esperados: H.264/AAC")
    if (video.get("width"), video.get("height")) != (expected["width"], expected["height"]):
        raise ValueError("Resolução incorreta")
    if Fraction(video["avg_frame_rate"]) != expected["fps"]:
        raise ValueError("FPS incorreto")
    if int(video.get("nb_read_frames", -1)) != expected["frames"]:
        raise ValueError("Contagem de quadros incorreta ou ausente")
    duration = float(probe_data["format"]["duration"])
    if abs(duration - expected["seconds"]) > 0.15:
        raise ValueError("Duração incorreta")
    return {"seconds": duration, "frames": expected["frames"], "fps": expected["fps"],
            "width": video["width"], "height": video["height"], "audio": audio["codec_name"]}


def main():
    p = argparse.ArgumentParser()
    p.add_argument("--ffprobe", required=True)
    p.add_argument("--video", required=True, type=Path)
    p.add_argument("--expected", required=True, type=Path)
    p.add_argument("--report", type=Path)
    args = p.parse_args()
    info = subprocess.run([args.ffprobe, "-v", "error", "-count_frames",
                           "-show_streams", "-show_format", "-of", "json", str(args.video.resolve())],
                          check=True, capture_output=True, text=True, encoding="utf-8", timeout=600)
    result = validate(json.loads(info.stdout), json.loads(args.expected.read_text(encoding="utf-8")))
    print(json.dumps(result, ensure_ascii=False))
    if args.report:
        args.report.write_text(json.dumps(result, indent=2)+"\n", encoding="utf-8")


if __name__ == "__main__":
    main()
