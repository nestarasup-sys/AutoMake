import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from automake_import import load_script, make_project, ImportErrorAutoMake

EXAMPLE = Path(__file__).resolve().parents[1] / "examples/peixes-desaparecidos.json"


class SourceInTests(unittest.TestCase):
    def validate(self, source_in):
        with tempfile.TemporaryDirectory() as tmp:
            doc = json.loads(EXAMPLE.read_text(encoding="utf-8"))
            doc["scenes"][0]["elements"][0]["sourceInFrame"] = source_in
            file = Path(tmp, "script.json")
            file.write_text(json.dumps(doc), encoding="utf-8")
            return make_project(load_script(file), [])

    def test_source_in_preserved(self):
        project = self.validate(45)
        clip = next(c for c in project["clips"] if c["id"] == "river")
        self.assertEqual(clip["sourceInFrame"], 45)
        self.assertEqual(clip["timelineStartFrame"], 0)
        self.assertEqual(clip["durationFrames"], 180)

    def test_invalid_source_in(self):
        for value in (-1, 1.5, 5000000):
            with self.subTest(value=value), self.assertRaises(ImportErrorAutoMake):
                self.validate(value)


if __name__ == "__main__":
    unittest.main()
