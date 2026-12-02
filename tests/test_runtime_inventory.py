import hashlib
import json
import stat
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from audit_runtime_archive import inventory, category


class RuntimeInventoryTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.archive = Path(self.temp.name) / "fixture.zip"

    def make(self, extra=()):
        with zipfile.ZipFile(self.archive, "w") as z:
            z.writestr("runtime/melt.exe", b"melt fixture")
            z.writestr("runtime/ffprobe.exe", b"probe fixture")
            z.writestr("runtime/LICENSE.txt", b"license fixture")
            z.writestr("runtime/lib.dll", b"dll fixture")
            z.writestr("runtime/image.png", b"not included")
            for name, data in extra:
                z.writestr(name, data)
        return {"id": "fixture", "version": "1", "sourceRelease": "fixture",
                "sha256": hashlib.sha256(self.archive.read_bytes()).hexdigest()}

    def test_inventory(self):
        result = inventory(self.archive, self.make())
        self.assertEqual(result["binaryCount"], 3)
        self.assertEqual(result["licenseCandidateCount"], 1)
        self.assertFalse(result["distributionApproved"])
        self.assertEqual(result["requiredExecutables"]["melt.exe"], "runtime/melt.exe")
        self.assertEqual(len(result["entries"]), 4)
        self.assertEqual(json.loads(json.dumps(result)), result)
        self.assertEqual(list(Path(self.temp.name).iterdir()), [self.archive])

    def test_wrong_digest(self):
        lock = self.make()
        lock["sha256"] = "0" * 64
        with self.assertRaisesRegex(ValueError, "mismatch"):
            inventory(self.archive, lock)

    def test_traversal(self):
        for path in ("../outside.dll", "/outside.dll", "C:/outside.dll", "runtime/../outside.dll"):
            with self.subTest(path=path):
                with self.assertRaisesRegex(ValueError, "Unsafe ZIP path"):
                    inventory(self.archive, self.make([(path, b"x")]))
        # Windows zipfile normalizes backslashes at write time. Patch both
        # ZIP filename fields (same length) to exercise a raw external ZIP.
        lock = self.make([("runtime/outside.dll", b"x")])
        raw = self.archive.read_bytes().replace(b"runtime/outside.dll", b"runtime\\outside.dll")
        self.archive.write_bytes(raw)
        lock["sha256"] = hashlib.sha256(raw).hexdigest()
        with self.assertRaisesRegex(ValueError, "Unsafe ZIP path"):
            inventory(self.archive, lock)

    def test_case_duplicate(self):
        with self.assertRaisesRegex(ValueError, "Duplicate Windows path"):
            inventory(self.archive, self.make([("RUNTIME/LIB.DLL", b"duplicate")]))

    def test_symlink(self):
        link = zipfile.ZipInfo("runtime/link.dll")
        link.create_system = 3
        link.external_attr = (stat.S_IFLNK | 0o777) << 16
        with self.assertRaisesRegex(ValueError, "symlink"):
            inventory(self.archive, self.make([(link, b"lib.dll")]))

    def test_ambiguous_runtime(self):
        with self.assertRaisesRegex(ValueError, "exactly one melt.exe"):
            inventory(self.archive, self.make([("other/melt.exe", b"x")]))

    def test_categories(self):
        self.assertEqual(category("runtime/licenses/Qt.txt"), "license_candidate")
        self.assertEqual(category("runtime/avcodec-61.DLL"), "binary")
        self.assertEqual(category("runtime/photo.png"), "other")


if __name__ == "__main__":
    unittest.main()
