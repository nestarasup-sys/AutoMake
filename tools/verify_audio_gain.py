"""Compare decoded RMS levels on a stable middle section of synthetic test audio."""
import argparse
import array
import math
import subprocess
import sys


def rms(samples):
    if not samples:
        raise ValueError("Empty audio")
    return math.sqrt(sum(x*x for x in samples) / len(samples))


def decode(ffmpeg, path):
    raw = subprocess.run([ffmpeg, "-v", "error", "-nostdin", "-ss", "0.5", "-i", path,
                          "-t", "2", "-map", "0:a:0", "-ac", "1", "-ar", "16000",
                          "-f", "s16le", "pipe:1"], check=True, capture_output=True, timeout=60).stdout
    samples = array.array("h")
    samples.frombytes(raw)
    if sys.byteorder != "little":
        samples.byteswap()
    if len(samples) < 16000:
        raise ValueError("Insufficient decoded audio")
    return samples


def verify_gain(original, edited, expected_db):
    a, b = rms(original), rms(edited)
    if a < 100 or b <= 0:
        raise ValueError("Missing or silent reference/test audio")
    db = 20 * math.log10(b/a)
    if abs(db - expected_db) > 1.5:
        raise ValueError(f"Unexpected gain: {db:.2f} dB, expected {expected_db} dB")
    return db


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--ffmpeg", required=True)
    p.add_argument("--original", required=True)
    p.add_argument("--edited", required=True)
    p.add_argument("--expected-db", type=float, required=True)
    a = p.parse_args()
    print(f"Measured gain: {verify_gain(decode(a.ffmpeg, a.original), decode(a.ffmpeg, a.edited), a.expected_db):.2f} dB")


if __name__ == "__main__":
    main()
