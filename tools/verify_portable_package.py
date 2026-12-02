"""Validate the final portable AutoMake ZIP without extracting or executing it."""
import argparse
import json
import re
import zipfile
from pathlib import Path, PurePosixPath

from audit_runtime_archive import digest, normalized_name, MAX_ENTRIES, MAX_TOTAL, MAX_MEMBER

PREFIX = "AutoMake-preview-Windows/"
REQUIRED = {
    "AutoMake.exe", "qt.conf", "BINARY-INVENTORY.json", "LICENSE-AUTOMAKE.txt",
    "LEIA-PRIMEIRO.txt", "TESTAR-PREVIA-WINDOWS.md", "product-health.json",
    "platforms/qwindows.dll", "platforms/qoffscreen.dll",
    "demo/automake-script.json", "demo/expected.json", "demo/media/narracao.wav",
    *{f"demo/media/scene-{n:02}.png" for n in range(1, 7)}
}


def verify(package, checksum, commit):
    package = Path(package)
    fields = Path(checksum).read_text(encoding="utf-8-sig").strip().split()
    if len(fields) != 2 or fields[1] != package.name or not re.fullmatch("[0-9a-f]{64}", fields[0]):
        raise ValueError("Invalid SHA256SUMS.txt")
    if not re.fullmatch("[0-9a-f]{40}", commit):
        raise ValueError("Invalid commit")
    with package.open("rb") as stream:
        actual = digest(stream)
        if actual != fields[0]:
            raise ValueError("ZIP checksum mismatch")
        stream.seek(0)
        with zipfile.ZipFile(stream) as z:
            members = z.infolist()
            if len(members) > MAX_ENTRIES or sum(m.file_size for m in members) > MAX_TOTAL:
                raise ValueError("ZIP limits exceeded")
            files, seen = {}, set()
            for info in members:
                name = normalized_name(info)
                if name.casefold() in seen:
                    raise ValueError("Duplicate Windows path")
                seen.add(name.casefold())
                if info.is_dir():
                    if name != PREFIX.rstrip("/") and not name.startswith(PREFIX):
                        raise ValueError("Unexpected ZIP root")
                    continue
                if not name.startswith(PREFIX):
                    raise ValueError("Unexpected ZIP root")
                if info.file_size > MAX_MEMBER or info.flag_bits & 1:
                    raise ValueError("Invalid ZIP member")
                files[name[len(PREFIX):]] = info
            missing = REQUIRED - files.keys()
            if missing:
                raise ValueError("Missing required files: " + ", ".join(sorted(missing)))
            if any(PurePosixPath(name).name.lower() == "melt.exe" for name in files):
                raise ValueError("Unexpected MLT executable in preview")
            def read_json(name):
                if files[name].file_size > 8 * 1024 * 1024:
                    raise ValueError("Metadata too large")
                return json.loads(z.read(files[name]).decode("utf-8-sig"))
            inv = read_json("BINARY-INVENTORY.json")
            if inv.get("schemaVersion") != 1 or inv.get("sourceCommit") != commit:
                raise ValueError("Inventory commit/schema mismatch")
            actual_binaries = {name for name in files if name.lower().endswith((".exe", ".dll"))}
            expected = {}
            for row in inv["binaries"]:
                name = row["path"]
                if name in expected:
                    raise ValueError("Duplicate inventory path")
                expected[name] = row
            if set(expected) != actual_binaries:
                raise ValueError("Binary set does not match inventory")
            for name, row in expected.items():
                info = files[name]
                with z.open(info) as binary:
                    if row["bytes"] != info.file_size or row["sha256"] != digest(binary):
                        raise ValueError("Binary inventory mismatch: " + name)
            demo = read_json("demo/expected.json")
            if (demo.get("clips"), demo.get("scenes"), demo.get("frames"), demo.get("fps")) != (13, 6, 180, 30):
                raise ValueError("Unexpected demo profile")
            health = read_json("product-health.json")
            if health.get("schemaVersion") != 1 or type(health.get("releaseReady")) is not bool:
                raise ValueError("Invalid product health metadata")
    return {"schemaVersion": 1, "sourceCommit": commit, "archiveSha256": actual,
            "verifiedBinaries": len(expected), "demoClips": 13,
            "releaseReady": health["releaseReady"], "packageIntegrityVerified": True,
            "distributionApproved": False}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--zip", required=True)
    p.add_argument("--checksum", required=True)
    p.add_argument("--commit", required=True)
    p.add_argument("--report", type=Path, required=True)
    a = p.parse_args()
    result = verify(a.zip, a.checksum, a.commit)
    with a.report.open("x", encoding="utf-8") as out:
        json.dump(result, out, indent=2)
        out.write("\n")
    print(f"ZIP integrity: {result['verifiedBinaries']} verified binaries; distribution NOT approved")


if __name__ == "__main__":
    main()
