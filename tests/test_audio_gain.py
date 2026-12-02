import unittest
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from verify_audio_gain import verify_gain


class AudioGainTests(unittest.TestCase):
    def test_attenuation(self):
        self.assertAlmostEqual(verify_gain([4000, -4000], [1005, -1005], -12), -12, places=1)

    def test_unchanged_rejected(self):
        with self.assertRaises(ValueError):
            verify_gain([4000], [4000], -12)

    def test_silent_rejected(self):
        with self.assertRaises(ValueError):
            verify_gain([0], [0], -12)


if __name__ == "__main__":
    unittest.main()
