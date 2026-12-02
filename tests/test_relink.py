import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from automake_import import write_project, ImportErrorAutoMake
from automake_relink import relink_project

EXAMPLE = Path(__file__).resolve().parents[1] / "examples" / "peixes-desaparecidos.json"


class RelinkTests(unittest.TestCase):
    def test_relink_exact_media_preserves_timeline(self):
        with tempfile.TemporaryDirectory() as root:
            root = Path(root)
            target, before = write_project(EXAMPLE, root / "project", [])
            media = root / "media"
            media.mkdir()
            (media / "rio.mp4").write_bytes(b"video")
            after = relink_project(target, [media])
            self.assertEqual(len(after["warnings"]), 2)
            self.assertEqual(after["clips"][0]["status"], "ready")
            self.assertEqual(after["clips"][0]["timelineStartFrame"], before["clips"][0]["timelineStartFrame"])
            self.assertEqual(next(x for x in after["clips"] if x["id"] == "__narration__")["status"], "missing")
            self.assertEqual(json.loads(target.read_text(encoding="utf-8"))["clips"], after["clips"])

    def test_missing_stays_placeholder(self):
        with tempfile.TemporaryDirectory() as root:
            root = Path(root)
            target, _ = write_project(EXAMPLE, root / "project", [])
            after = relink_project(target, [root])
            self.assertEqual(len(after["warnings"]), 3)
            self.assertTrue(all(c["status"] == "missing" for c in after["clips"] if c.get("assetId")))

    def test_reject_unsafe_tampered_project(self):
        with tempfile.TemporaryDirectory() as root:
            root = Path(root)
            target, _ = write_project(EXAMPLE, root / "project", [])
            content = json.loads(target.read_text(encoding="utf-8"))
            content["assets"][0]["fileName"] = "../secret.txt"
            target.write_text(json.dumps(content), encoding="utf-8")
            with self.assertRaises(ImportErrorAutoMake):
                relink_project(target, [root])

    def test_reject_missing_asset_reference(self):
        with tempfile.TemporaryDirectory() as root:
            root = Path(root)
            target, _ = write_project(EXAMPLE, root / "project", [])
            content = json.loads(target.read_text(encoding="utf-8"))
            content["clips"][0]["assetId"] = "unlisted"
            target.write_text(json.dumps(content), encoding="utf-8")
            with self.assertRaises(ImportErrorAutoMake):
                relink_project(target, [root])


if __name__ == "__main__":
    unittest.main()
