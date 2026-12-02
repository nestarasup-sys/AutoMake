"""Gera uma cena MLT declarativa com 2 faixas de vídeo e áudio WAV de teste.

Este gerador é apenas uma prova independente do AutoMake, sem mídia do usuário.
Não executa instruções fornecidas por JSON de IA.
"""
import argparse
import json
import math
import struct
import wave
from pathlib import Path
from xml.etree import ElementTree as ET


FRAME_RATE = 30
TOTAL_FRAMES = 90
WAVE_RATE = 44100


def build_fixture(destination):
    root = Path(destination).resolve()
    root.mkdir(parents=True, exist_ok=True)
    wav_file = root / "narration-tone.wav"
    with wave.open(str(wav_file), "wb") as out:
        out.setnchannels(1)
        out.setsampwidth(2)
        out.setframerate(WAVE_RATE)
        samples = bytearray()
        for n in range(WAVE_RATE * TOTAL_FRAMES // FRAME_RATE):
            amplitude = int(0.17 * 32767 * math.sin(2 * math.pi * 440 * n / WAVE_RATE))
            samples.extend(struct.pack("<h", amplitude))
        out.writeframes(samples)

    mlt = ET.Element("mlt", attrib={"producer": "main", "root": root.as_posix()})
    ET.SubElement(mlt, "profile", attrib={
        "description": "AutoMake MLT two-layer smoke", "width": "640", "height": "360",
        "progressive": "1", "sample_aspect_num": "1", "sample_aspect_den": "1",
        "display_aspect_num": "16", "display_aspect_den": "9",
        "frame_rate_num": str(FRAME_RATE), "frame_rate_den": "1", "colorspace": "709"
    })

    def producer(name, service, resource):
        p = ET.SubElement(mlt, "producer", attrib={"id": name})
        ET.SubElement(p, "property", attrib={"name": "mlt_service"}).text = service
        ET.SubElement(p, "property", attrib={"name": "resource"}).text = resource

    producer("red", "color", "#B72D42")
    producer("blue", "color", "#1468C8")
    producer("tone", "avformat", wav_file.as_posix())

    def playlist(name):
        return ET.SubElement(mlt, "playlist", attrib={"id": name})

    base = playlist("main_video")
    ET.SubElement(base, "entry", attrib={"producer": "red", "in": "0", "out": "89"})
    overlay = playlist("overlay_video")
    ET.SubElement(overlay, "blank", attrib={"length": "30"})
    ET.SubElement(overlay, "entry", attrib={"producer": "blue", "in": "0", "out": "59"})
    audio = playlist("narration_audio")
    ET.SubElement(audio, "entry", attrib={"producer": "tone", "in": "0", "out": "89"})

    tractor = ET.SubElement(mlt, "tractor", attrib={"id": "main", "in": "0", "out": "89"})
    tracks = ET.SubElement(tractor, "multitrack")
    ET.SubElement(tracks, "track", attrib={"producer": "main_video", "hide": "audio"})
    ET.SubElement(tracks, "track", attrib={"producer": "overlay_video", "hide": "audio"})
    ET.SubElement(tracks, "track", attrib={"producer": "narration_audio", "hide": "video"})

    blend = ET.SubElement(tractor, "transition", attrib={"id": "video_blend", "in": "30", "out": "89"})
    for name, value in {
        "a_track": "0", "b_track": "1", "mlt_service": "qtblend",
        "rect": "320 180 300 160 0.85", "always_active": "1"
    }.items():
        ET.SubElement(blend, "property", attrib={"name": name}).text = value

    mix = ET.SubElement(tractor, "transition", attrib={"id": "audio_mix", "in": "0", "out": "89"})
    for name, value in {
        "a_track": "0", "b_track": "2", "mlt_service": "mix",
        "start": "1", "end": "1", "always_active": "1"
    }.items():
        ET.SubElement(mix, "property", attrib={"name": name}).text = value

    xml_file = root / "automake-multitrack.mlt"
    ET.ElementTree(mlt).write(xml_file, encoding="utf-8", xml_declaration=True)
    (root / "expected.json").write_text(
        json.dumps({"fps": FRAME_RATE, "frames": TOTAL_FRAMES,
                    "videoTracks": 2, "audioTracks": 1,
                    "description": "Background + overlay + synthetic narration test"}, indent=2) + "\n",
        encoding="utf-8"
    )
    return xml_file, wav_file


def main():
    parser = argparse.ArgumentParser(description="Cria fixture de timeline MLT de 3 faixas")
    parser.add_argument("--output", type=Path, required=True)
    args = parser.parse_args()
    xml, audio = build_fixture(args.output)
    print("MLT:", xml)
    print("WAV:", audio)


if __name__ == "__main__":
    main()
