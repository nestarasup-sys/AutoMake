"""Validação normativa JSON Schema 2020-12 (dependência dev MIT)."""
import copy
import json
import sys
import unittest
from pathlib import Path

try:
    from jsonschema import Draft202012Validator
except ImportError:
    Draft202012Validator = None

BASE = Path(__file__).resolve().parents[1]


@unittest.skipUnless(Draft202012Validator is not None,
                     "Instale requirements-dev.txt para validar JSON Schema")
class SchemaContractTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.schema = json.loads((BASE / "schemas" / "automake-script-v1.schema.json").read_text(encoding="utf-8"))
        Draft202012Validator.check_schema(cls.schema)
        cls.validator = Draft202012Validator(cls.schema)
        cls.example = json.loads((BASE / "examples" / "peixes-desaparecidos.json").read_text(encoding="utf-8"))

    def test_example_is_valid(self):
        self.validator.validate(self.example)

    def test_narration_import_requires_asset(self):
        doc = copy.deepcopy(self.example)
        del doc["narration"]["assetId"]
        self.assertFalse(self.validator.is_valid(doc))

    def test_negative_offset_is_rejected(self):
        doc = copy.deepcopy(self.example)
        doc["narration"]["offsetFrames"] = -3
        self.assertFalse(self.validator.is_valid(doc))

    def test_invalid_font_color_is_rejected(self):
        doc = copy.deepcopy(self.example)
        doc["scenes"][0]["elements"][2]["style"]["color"] = "javascript:evil()"
        self.assertFalse(self.validator.is_valid(doc))

    def test_invalid_fps_is_rejected(self):
        doc = copy.deepcopy(self.example)
        doc["project"]["fps"]["den"] = 0
        self.assertFalse(self.validator.is_valid(doc))


if __name__ == "__main__":
    unittest.main()
