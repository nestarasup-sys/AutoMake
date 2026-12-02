"""Valida narração declarativa importada automaticamente sem duplicação."""
import copy
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from automake_import import load_script, make_project, ImportErrorAutoMake

SAMPLE = Path(__file__).resolve().parents[1] / "examples" / "peixes-desaparecidos.json"


def validate_doc(data):
    with tempfile.TemporaryDirectory() as d:
        file = Path(d) / "source.json"
        file.write_text(json.dumps(data), encoding="utf-8")
        return load_script(file)


class NarrationTests(unittest.TestCase):
    def setUp(self):
        self.sample = json.loads(SAMPLE.read_text(encoding="utf-8"))

    def test_missing_voice_keeps_place_and_duration(self):
        data = validate_doc(copy.deepcopy(self.sample))
        project = make_project(data, [])
        voice = next(c for c in project["clips"] if c["id"] == "__narration__")
        self.assertEqual(voice["type"], "audio")
        self.assertEqual(voice["track"], 3)
        self.assertEqual(voice["timelineStartFrame"], 0)
        self.assertEqual(voice["durationFrames"], 180)
        self.assertEqual(voice["status"], "missing")
        self.assertEqual(len(project["warnings"]), 3)

    def test_found_voice_is_ready_and_offset_preserved(self):
        data = copy.deepcopy(self.sample)
        data["narration"]["offsetFrames"] = 15
        with tempfile.TemporaryDirectory() as tmp:
            Path(tmp, "narracao.wav").write_bytes(b"RIFFfake")
            project = make_project(validate_doc(data), [tmp])
            voice = next(c for c in project["clips"] if c["id"] == "__narration__")
            self.assertEqual(voice["timelineStartFrame"], 15)
            self.assertEqual(voice["durationFrames"], 165)
            self.assertEqual(voice["status"], "ready")

    def test_does_not_duplicate_explicit_voice(self):
        data = copy.deepcopy(self.sample)
        data["scenes"][0]["elements"].append({
            "id": "manual_voice", "type": "audio",
            "assetId": "voice01", "track": 3,
            "startFrame": 0, "durationFrames": 180
        })
        project = make_project(validate_doc(data), [])
        self.assertEqual(sum(c["assetId"] == "voice01" for c in project["clips"]
                             if c.get("assetId")), 1)
        self.assertFalse(any(c["id"] == "__narration__" for c in project["clips"]))

    def test_rejects_narration_bound_to_image(self):
        data = copy.deepcopy(self.sample)
        data["narration"]["assetId"] = "fish01"
        with self.assertRaises(ImportErrorAutoMake):
            validate_doc(data)

    def test_rejects_offset_after_end(self):
        data = copy.deepcopy(self.sample)
        data["narration"]["offsetFrames"] = 180
        with self.assertRaises(ImportErrorAutoMake):
            validate_doc(data)


if __name__ == "__main__":
    unittest.main()
