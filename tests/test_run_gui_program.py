"""Garante que o executor de programas GUI do Windows devolve status real."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from run_gui_program import run


class GuiProgramRunnerTests(unittest.TestCase):
    def test_success(self):
        code = run(sys.executable, ["-c", "print('ok')"], timeout=10)
        self.assertEqual(code, 0)

    def test_failure(self):
        code = run(sys.executable, ["-c", "import sys;sys.exit(17)"], timeout=10)
        self.assertEqual(code, 17)

    def test_timeout(self):
        code = run(sys.executable, ["-c", "import time;time.sleep(5)"], timeout=1)
        self.assertEqual(code, 124)

    def test_missing_executable(self):
        code = run("automake_nonexistent_executable_12345", [], timeout=2)
        self.assertEqual(code, 125)


if __name__ == "__main__":
    unittest.main()
