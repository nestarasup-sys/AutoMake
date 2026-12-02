"""Testes do gerador de projeto usado pelo CI real da exportação MLT."""
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from create_mlt_integration_project import create_project


class IntegrationProjectTests(unittest.TestCase):
    def test_generates_three_tracks_and_stable_frame_times(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            media = [base / n for n in ("red.mp4", "blue.mp4", "voice.wav")]
            for file in media:
                file.write_bytes(b"fixture")
            path = create_project(base / "project.automake.json", *media)
            project = json.loads(path.read_text(encoding="utf-8"))
            self.assertEqual(project["projectVersion"], "0.1.0")
            self.assertEqual(len(project["clips"]), 3)
            self.assertEqual([x["track"] for x in project["clips"]], [0, 1, 2])
            self.assertEqual([x["timelineStartFrame"] for x in project["clips"]], [0, 30, 0])
            self.assertEqual([x["durationFrames"] for x in project["clips"]], [90, 60, 90])
            self.assertTrue(all(x["status"] == "ready" for x in project["clips"]))

    def test_optional_text_title_with_fade(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            media = [base / n for n in ("red.mp4", "blue.mp4", "voice.wav")]
            for file in media:
                file.write_bytes(b"fixture")
            path = create_project(base / "project.json", *media, with_text=True)
            project = json.loads(path.read_text(encoding="utf-8"))
            self.assertEqual(len(project["clips"]), 4)
            title = project["clips"][3]
            self.assertEqual(title["type"], "text")
            self.assertEqual(title["timelineStartFrame"], 5)
            self.assertEqual(title["animation"]["preset"], "fade-in")
            self.assertEqual(title["animation"]["durationFrames"], 12)

    def test_rejects_missing_media(self):
        with tempfile.TemporaryDirectory() as tmp:
            base = Path(tmp)
            with self.assertRaises(FileNotFoundError):
                create_project(base / "proj.json", base / "notfound.mp4",
                               base / "another.mp4", base / "voice.wav")


if __name__ == "__main__":
    unittest.main()
