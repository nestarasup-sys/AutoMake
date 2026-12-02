import hashlib
import json
import sys
import tempfile
import unittest
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from verify_portable_package import verify, REQUIRED, PREFIX

COMMIT = "a" * 40


class PortablePackageTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.zip = Path(self.temp.name) / "preview.zip"
        self.checksum = Path(self.temp.name) / "SHA256SUMS.txt"

    def build(self, change=None, extra=None, omit=None, commit=COMMIT):
        files = {name: b"fixture" for name in REQUIRED}
        bins = [{"path": name, "bytes": len(data), "sha256": hashlib.sha256(data).hexdigest()}
                for name, data in files.items() if name.lower().endswith((".exe", ".dll"))]
        files["BINARY-INVENTORY.json"] = json.dumps({"schemaVersion": 1, "sourceCommit": commit, "binaries": bins}).encode()
        files["demo/expected.json"] = json.dumps({"clips": 13, "scenes": 6, "frames": 180, "fps": 30}).encode()
        files["product-health.json"] = json.dumps({"schemaVersion": 1, "releaseReady": False}).encode()
        if change:
            files[change] = b"modified"
        if extra:
            files[extra] = b"extra"
        if omit:
            del files[omit]
        with zipfile.ZipFile(self.zip, "w") as z:
            for name, data in files.items():
                z.writestr(PREFIX + name, data)
        self.checksum.write_text(hashlib.sha256(self.zip.read_bytes()).hexdigest() + "  preview.zip\n", encoding="utf-8")

    def test_valid(self):
        self.build()
        result = verify(self.zip, self.checksum, COMMIT)
        self.assertEqual(result["verifiedBinaries"], 3)
        self.assertFalse(result["distributionApproved"])

    def test_modified_binary(self):
        self.build(change="AutoMake.exe")
        with self.assertRaisesRegex(ValueError, "Binary inventory mismatch"):
            verify(self.zip, self.checksum, COMMIT)

    def test_extra_binary(self):
        self.build(extra="extra.dll")
        with self.assertRaisesRegex(ValueError, "Binary set"):
            verify(self.zip, self.checksum, COMMIT)

    def test_missing_demo(self):
        self.build(omit="demo/media/scene-01.png")
        with self.assertRaisesRegex(ValueError, "Missing required"):
            verify(self.zip, self.checksum, COMMIT)

    def test_wrong_commit(self):
        self.build(commit="b"*40)
        with self.assertRaisesRegex(ValueError, "commit/schema"):
            verify(self.zip, self.checksum, COMMIT)

    def test_mlt_not_bundled(self):
        self.build(extra="melt.exe")
        with self.assertRaisesRegex(ValueError, "Unexpected MLT"):
            verify(self.zip, self.checksum, COMMIT)

    def test_bad_archive_checksum(self):
        self.build()
        self.checksum.write_text("0"*64 + "  preview.zip", encoding="utf-8")
        with self.assertRaisesRegex(ValueError, "ZIP checksum mismatch"):
            verify(self.zip, self.checksum, COMMIT)


if __name__ == "__main__":
    unittest.main()
