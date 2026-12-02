import copy
import json
import sys
import tempfile
import unittest
from pathlib import Path

BASE = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(BASE / "tools"))
from automake_preflight import analyze
from generate_documentary_demo import build_demo


class PreflightTests(unittest.TestCase):
    def test_generated_demo_compatible_and_media_found(self):
        with tempfile.TemporaryDirectory() as tmp:
            source = build_demo(tmp, seconds=6)
            report = analyze(source, [source.parent/"media"])
            self.assertTrue(report["compatible"], report)
            self.assertTrue(report["readyForMediaCheck"])
            self.assertEqual(report["clips"], 13)
            self.assertEqual(report["durationFrames"], 180)

    def test_original_ambitious_example_reports_unsupported_fields(self):
        report = analyze(BASE/"examples"/"peixes-desaparecidos.json")
        self.assertFalse(report["compatible"])
        self.assertTrue(any(x["code"] == "unsupported_field" and x.get("clipId") == "fish" for x in report["issues"]))

    def test_compatible_example_missing_media_is_not_silent(self):
        report = analyze(BASE/"examples"/"peixes-renderizavel.json")
        self.assertTrue(report["compatible"], report)
        self.assertFalse(report["readyForMediaCheck"])
        self.assertEqual(report["missingMediaClips"], 3)

    def check(self, mutate):
        source = json.loads((BASE/"examples"/"peixes-renderizavel.json").read_text(encoding="utf-8"))
        mutate(source)
        with tempfile.TemporaryDirectory() as tmp:
            p = Path(tmp)/"script.json"
            p.write_text(json.dumps(source), encoding="utf-8")
            return analyze(p)

    def test_overlap_rejected(self):
        def mutate(s): s["scenes"][0]["elements"][1]["track"] = 0
        report = self.check(mutate)
        self.assertFalse(report["compatible"])
        self.assertTrue(any(x["code"]=="overlap" for x in report["issues"]))

    def test_bad_color_and_fade_rejected(self):
        def mutate(s):
            e=s["scenes"][0]["elements"][2]
            e["style"]["color"]="red"
            e["animation"]["durationFrames"]=1
        report=self.check(mutate)
        codes={i["code"] for i in report["issues"]}
        self.assertTrue({"title_style","title_animation"} <= codes)
        self.assertFalse(report["compatible"])

    def test_unimplemented_narration_mode(self):
        report=self.check(lambda s:s["narration"].update(mode="tts"))
        self.assertTrue(any(i["code"]=="narration_mode" for i in report["issues"]))
        self.assertFalse(report["compatible"])

    def test_rejects_track_outside_renderer_limit(self):
        report=self.check(lambda s:s["scenes"][0]["elements"][0].update(track=257))
        self.assertTrue(any(i["code"]=="render_range" for i in report["issues"]))


if __name__ == "__main__":
    unittest.main()
