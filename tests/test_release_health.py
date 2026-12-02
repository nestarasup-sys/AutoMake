import copy
import json
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from release_health import inspect_plan, PlanError, DEFAULT


class PlanTests(unittest.TestCase):
    def setUp(self):
        self.data = json.loads(DEFAULT.read_text(encoding="utf-8"))

    def check(self, data):
        with tempfile.TemporaryDirectory() as folder:
            p = Path(folder)/"plan.json"
            p.write_text(json.dumps(data), encoding="utf-8")
            return inspect_plan(p)

    def test_first_phase_done_but_release_not_ready(self):
        report = self.check(self.data)
        self.assertTrue(report["phases"][0]["complete"])
        self.assertFalse(report["releaseReady"])
        self.assertGreater(len(report["phases"]), 3)

    def test_missing_evidence_for_completed_gate_fails(self):
        data = copy.deepcopy(self.data)
        data["phases"][0]["gates"][0]["evidence"] = None
        with self.assertRaises(PlanError):
            self.check(data)

    def test_duplicate_gate_id_fails(self):
        data = copy.deepcopy(self.data)
        data["phases"][1]["gates"][0]["id"] = data["phases"][0]["gates"][0]["id"]
        with self.assertRaises(PlanError):
            self.check(data)

    def test_report_counts_are_exact(self):
        report = self.check(self.data)
        total = sum(len(p["gates"]) for p in self.data["phases"])
        done = sum(g["done"] for p in self.data["phases"] for g in p["gates"])
        self.assertEqual(report["totals"], {"done": done, "total": total})

    def test_all_gates_satisfied_qualifies_for_review(self):
        data = copy.deepcopy(self.data)
        for p in data["phases"]:
            for gate in p["gates"]:
                gate["done"] = True
                gate["evidence"] = "https://github.com/nestarasup-sys/AutoMake/actions/runs/46840469465"
        report = self.check(data)
        self.assertTrue(report["releaseReady"])


if __name__ == "__main__":
    unittest.main()
