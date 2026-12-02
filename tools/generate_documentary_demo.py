"""Gera uma montagem de referência AutoMake sem bibliotecas externas ou mídia de terceiros.

O WAV é sinal técnico, NÃO voz humana. Um WAV narrado próprio pode ser fornecido
explicitamente. As imagens são padrões originais de teste, não fotos de um rio real.
"""
import argparse
import json
import math
import shutil
import struct
import wave
import zlib
from pathlib import Path

RATE = 16000
TITLES = ("ABERTURA", "O ECOSSISTEMA", "AS MARGENS", "A BIODIVERSIDADE",
          "O MONITORAMENTO", "CONCLUSÃO")
PALETTES = ((14, 67, 91), (29, 95, 78), (92, 79, 45),
            (25, 67, 116), (46, 98, 113), (33, 48, 75))


def png_chunk(kind, data):
    return struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data) & 0xffffffff)


def make_image(path, index):
    # PNG RGB original, sem dependência de Pillow.
    width, height = 640, 360
    r, g, b = PALETTES[index]
    rows = []
    for y in range(height):
        row = bytearray([0])
        for x in range(width):
            stripe = ((x + y + index * 30) // 38) % 2
            band = 32 if y > 220 + int(16 * math.sin(x / 40)) else 0
            row.extend((min(255, r + stripe * 16 + band),
                        min(255, g + stripe * 12 + band),
                        min(255, b + stripe * 20 + band)))
        rows.append(bytes(row))
    path.write_bytes(b"\x89PNG\r\n\x1a\n" +
                     png_chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 2, 0, 0, 0)) +
                     png_chunk(b"IDAT", zlib.compress(b"".join(rows), 6)) +
                     png_chunk(b"IEND", b""))


def build_demo(destination, fps=30, seconds=180, narration_wav=None):
    if fps not in (24, 30, 60) or type(seconds) is not int or not 6 <= seconds <= 180:
        raise ValueError("Use FPS 24/30/60 e duração de 6 a 180 segundos")
    root = Path(destination).resolve()
    # Refuse to overwrite a user's existing project or media.
    root.mkdir(parents=True, exist_ok=True)
    if any(root.iterdir()):
        raise FileExistsError("A pasta de demonstração precisa estar vazia")
    media = root / "media"
    media.mkdir()
    voice = media / "narracao.wav"
    if narration_wav is not None:
        with wave.open(str(narration_wav), "rb") as source:
            if source.getnframes() / source.getframerate() < seconds:
                raise ValueError("O WAV narrado deve ter pelo menos a duração do projeto")
        shutil.copyfile(narration_wav, voice)
    else:
        # Tone pulsed once per second for objective decoding tests.
        pulse = struct.pack("<" + "h"*RATE, *(
            int(5000 * math.sin(2 * math.pi * 440 * n / RATE)) if n < RATE // 5 else 0
            for n in range(RATE)))
        with wave.open(str(voice), "wb") as out:
            out.setnchannels(1)
            out.setsampwidth(2)
            out.setframerate(RATE)
            for _ in range(seconds):
                out.writeframesraw(pulse)
    assets = [{"id": "voice01", "kind": "audio", "fileName": voice.name, "required": True}]
    scenes = []
    total = fps * seconds
    for i, title in enumerate(TITLES):
        name = f"scene-{i+1:02}.png"
        make_image(media / name, i)
        asset_id = f"visual-{i+1:02}"
        assets.append({"id": asset_id, "kind": "image", "fileName": name, "required": True})
        start, end = total*i//len(TITLES), total*(i+1)//len(TITLES)
        duration = end-start
        scenes.append({"id": f"scene-{i+1:02}", "startFrame": start,
                       "durationFrames": duration, "elements": [
            {"id": f"image-{i+1:02}", "type": "image", "assetId": asset_id, "track": 0,
             "startFrame": 0, "durationFrames": duration},
            {"id": f"title-{i+1:02}", "type": "text", "track": 1, "startFrame": 0,
             "durationFrames": duration, "text": title,
             "style": {"fontSize": 64, "color": "#FFFFFF"},
             "animation": {"preset": "fade-in", "durationFrames": min(fps//2, duration)}}
        ]})
    script = {"schemaVersion": "1.0.0", "project": {"title": "AutoMake — montagem de referência",
              "width": 1920, "height": 1080, "fps": {"num": fps, "den": 1}},
              "narration": {"mode": "import", "assetId": "voice01", "offsetFrames": 0,
                            "text": "Sinal de teste; não é narração humana." if narration_wav is None else "Narração fornecida pelo operador."},
              "assets": assets, "scenes": scenes,
              "export": {"container": "mp4", "videoCodec": "h264", "audioCodec": "aac"}}
    target = root / "automake-script.json"
    target.write_text(json.dumps(script, ensure_ascii=False, indent=2)+"\n", encoding="utf-8")
    (root / "expected.json").write_text(json.dumps(
        {"width": 1920, "height": 1080, "fps": fps, "frames": total,
         "seconds": seconds, "audio": "provided WAV" if narration_wav else "synthetic pulses",
         "scenes": len(scenes), "clips": len(scenes)*2+1}, indent=2)+"\n", encoding="utf-8")
    (root / "LEIA-ME.txt").write_text(
        "Montagem sintética para teste técnico AutoMake. Imagens são padrões gerados pelo script.\n"
        "O áudio padrão é um sinal de teste, não uma narração. Nenhuma mídia externa foi baixada.\n"
        "Importe automake-script.json no AutoMake e escolha a pasta media.\n",
        encoding="utf-8")
    return target


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", required=True)
    parser.add_argument("--fps", type=int, choices=(24,30,60), default=30)
    parser.add_argument("--seconds", type=int, default=180)
    parser.add_argument("--narration-wav", type=Path)
    args = parser.parse_args()
    print(build_demo(args.output, args.fps, args.seconds, args.narration_wav))


if __name__ == "__main__":
    main()
