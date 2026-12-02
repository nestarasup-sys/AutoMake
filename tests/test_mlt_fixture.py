"""Teste offline da prova de composição MLT, sem instalar nem executar MLT."""
import json
import sys
import tempfile
import unittest
import wave
from pathlib import Path
from xml.etree import ElementTree as ET

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from generate_mlt_fixture import build_fixture, FRAME_RATE, TOTAL_FRAMES, WAVE_RATE


class MLTFixtureTests(unittest.TestCase):
    def test_creates_two_video_tracks_and_audio(self):
        with tempfile.TemporaryDirectory() as folder:
            xml_path, wav_path = build_fixture(folder)
            xml = ET.parse(xml_path).getroot()
            self.assertEqual(xml.tag, "mlt")
            self.assertEqual(len(xml.findall("./tractor/multitrack/track")), 3)
            self.assertEqual([p.attrib["id"] for p in xml.findall("playlist")],
                             ["main_video", "overlay_video", "narration_audio"])
            self.assertTrue(wav_path.is_file())

    def test_frame_timing(self):
        with tempfile.TemporaryDirectory() as folder:
            xml_path, _ = build_fixture(folder)
            root = ET.parse(xml_path).getroot()
            profile = root.find("profile")
            self.assertEqual(int(profile.get("frame_rate_num")), FRAME_RATE)
            self.assertEqual(root.find("tractor").get("out"), str(TOTAL_FRAMES-1))
            self.assertEqual(root.find("playlist[@id='overlay_video']/blank").get("length"), "30")

    def test_audio_has_samples(self):
        with tempfile.TemporaryDirectory() as folder:
            _, wav = build_fixture(folder)
            with wave.open(str(wav), "rb") as f:
                self.assertEqual(f.getframerate(), WAVE_RATE)
                self.assertEqual(f.getnchannels(), 1)
                self.assertEqual(f.getnframes(), WAVE_RATE * TOTAL_FRAMES // FRAME_RATE)

    def test_metadata_is_consistent(self):
        with tempfile.TemporaryDirectory() as folder:
            build_fixture(folder)
            obj = json.loads((Path(folder) / "expected.json").read_text(encoding="utf-8"))
            self.assertEqual(obj["videoTracks"], 2)
            self.assertEqual(obj["audioTracks"], 1)
            self.assertEqual(obj["frames"], 90)


if __name__ == "__main__":
    unittest.main()
