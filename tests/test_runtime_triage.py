import sys
import unittest
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from triage_runtime_inventory import triage, classify


class RuntimeTriageTests(unittest.TestCase):
    def fixture(self):
        names = ["Shotcut/melt.exe", "Shotcut/lib/mlt/libmltqt6.dll", "Shotcut/lib/frei0r-1/blur.dll",
                 "Shotcut/Qt6Core.dll", "Shotcut/lib/qml/QtQuick/plugin.dll", "Shotcut/avcodec-63.dll",
                 "Shotcut/lib/ladspa/a.dll", "Shotcut/shotcut.exe", "Shotcut/libwhisper.dll", "Shotcut/unknown.dll"]
        return {"schemaVersion": 1, "distributionApproved": False, "archiveSha256": "a"*64,
                "runtimeId": "fixture", "binaryCount": len(names),
                "entries": [{"path": n, "bytes": 10, "category": "binary"} for n in names]}

    def test_complete_partition(self):
        report = triage(self.fixture())
        self.assertEqual(sum(g["count"] for g in report["groups"]), 10)
        self.assertEqual(sum(g["bytes"] for g in report["groups"]), 100)
        self.assertEqual(len(report["groups"]), 9)
        self.assertFalse(report["distributionApproved"])
        self.assertTrue(all(g["reviewState"] == "unreviewed" for g in report["groups"]))

    def test_unknown_not_approved(self):
        self.assertEqual(classify("Shotcut/unknown.dll"), "other_dependencies")

    def test_count_mismatch(self):
        data = self.fixture()
        data["binaryCount"] += 1
        with self.assertRaisesRegex(ValueError, "count mismatch"):
            triage(data)

    def test_duplicate_case(self):
        data = self.fixture()
        data["entries"].append({"path": "SHOTCUT/MELT.EXE", "bytes": 10, "category": "binary"})
        with self.assertRaisesRegex(ValueError, "Duplicate"):
            triage(data)

    def test_approval_rejected(self):
        data = self.fixture()
        data["distributionApproved"] = True
        with self.assertRaises(ValueError):
            triage(data)


if __name__ == "__main__":
    unittest.main()
