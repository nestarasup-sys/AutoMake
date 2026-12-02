import copy
import json
import sys
import tempfile
import unittest
import wave
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from generate_documentary_demo import build_demo
from verify_documentary_export import validate
from automake_import import load_script, make_project


class DocumentaryDemoTests(unittest.TestCase):
    def test_three_minute_project_and_audio(self):
        with tempfile.TemporaryDirectory() as tmp:
            script = build_demo(tmp)
            source = load_script(script)
            project = make_project(source, [script.parent / "media"])
            self.assertEqual(len(project["clips"]), 13)
            self.assertEqual(project["warnings"], [])
            self.assertEqual(max(c["timelineStartFrame"]+c["durationFrames"] for c in project["clips"]), 5400)
            self.assertEqual(sum(c["type"] == "audio" for c in project["clips"]), 1)
            with wave.open(str(script.parent / "media/narracao.wav"), "rb") as f:
                self.assertEqual(f.getnframes(), f.getframerate()*180)
            self.assertTrue((script.parent/"media/scene-01.png").read_bytes().startswith(b"\x89PNG\r\n\x1a\n"))

    def test_refuses_overwrite(self):
        with tempfile.TemporaryDirectory() as tmp:
            Path(tmp, "important.txt").write_text("preserve")
            with self.assertRaises(FileExistsError):
                build_demo(tmp)
            self.assertEqual(Path(tmp, "important.txt").read_text(), "preserve")

    def test_invalid_fps(self):
        with tempfile.TemporaryDirectory() as tmp:
            with self.assertRaises(ValueError):
                build_demo(tmp, fps=25)

    def test_export_validation(self):
        expected = {"width":1920, "height":1080, "fps":30, "frames":5400, "seconds":180}
        actual = {"streams":[{"codec_type":"video","codec_name":"h264","width":1920,"height":1080,
                              "avg_frame_rate":"30/1","nb_read_frames":"5400"},
                             {"codec_type":"audio","codec_name":"aac"}],
                  "format":{"duration":"180.005"}}
        self.assertEqual(validate(actual, expected)["frames"], 5400)
        broken = copy.deepcopy(actual)
        broken["streams"][0]["nb_read_frames"] = "5399"
        with self.assertRaises(ValueError):
            validate(broken, expected)
        with self.assertRaises(ValueError):
            validate({"streams":actual["streams"][:1]}, expected)


if __name__ == "__main__":
    unittest.main()
