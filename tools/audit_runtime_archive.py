"""Inventory of a pinned Windows runtime ZIP. No extraction, execution or redistribution."""
import argparse
import hashlib
import json
import re
import stat
from pathlib import Path, PurePosixPath
import zipfile

MAX_ENTRIES = 20000
MAX_TOTAL = 4 * 1024**3
MAX_MEMBER = 512 * 1024**2


def digest(stream):
    h = hashlib.sha256()
    for block in iter(lambda: stream.read(1024 * 1024), b""):
        h.update(block)
    return h.hexdigest()


def normalized_name(info):
    # ZipInfo.filename normalizes Windows separators and truncates NULs.
    name = info.orig_filename
    parts = name.rstrip("/").split("/")
    if (not name or "\\" in name or "\x00" in name or name.startswith("/")
            or any(part in ("", ".", "..") or ":" in part for part in parts)):
        raise ValueError(f"Unsafe ZIP path: {name!r}")
    if stat.S_ISLNK(info.external_attr >> 16):
        raise ValueError(f"ZIP symlink rejected: {name!r}")
    return "/".join(parts)


def category(name):
    file = PurePosixPath(name).name.lower()
    if file.endswith((".exe", ".dll", ".pyd", ".ocx")):
        return "binary"
    if (file.startswith(("license", "licence", "copying", "notice", "credits", "copyright", "readme"))
            or any(p.lower() in ("licenses", "licences") for p in PurePosixPath(name).parts[:-1])):
        return "license_candidate"
    return "other"


def inventory(archive, lock):
    expected = lock["sha256"].lower()
    if not re.fullmatch(r"[a-f0-9]{64}", expected):
        raise ValueError("Invalid expected SHA-256")
    # Keep the same file handle for verification and ZIP parsing.
    with Path(archive).open("rb") as stream:
        actual = digest(stream)
        if actual != expected:
            raise ValueError("Archive SHA-256 mismatch")
        stream.seek(0)
        with zipfile.ZipFile(stream) as z:
            members = z.infolist()
            if len(members) > MAX_ENTRIES or sum(m.file_size for m in members) > MAX_TOTAL:
                raise ValueError("Archive limits exceeded")
            entries, seen = [], set()
            for info in sorted(members, key=lambda m: m.filename.casefold()):
                name = normalized_name(info)
                key = name.casefold()
                if key in seen:
                    raise ValueError(f"Duplicate Windows path: {name!r}")
                seen.add(key)
                if info.is_dir():
                    continue
                if info.file_size > MAX_MEMBER or info.flag_bits & 1:
                    raise ValueError(f"Member limit/encryption: {name!r}")
                kind = category(name)
                if kind == "other":
                    continue
                with z.open(info) as item:
                    entries.append({"path": name, "bytes": info.file_size,
                                    "sha256": digest(item), "category": kind})
    binaries = [e for e in entries if e["category"] == "binary"]
    candidates = [e for e in entries if e["category"] == "license_candidate"]
    required = {}
    for name in ("melt.exe", "ffprobe.exe"):
        matches = [e["path"] for e in binaries if PurePosixPath(e["path"]).name.lower() == name]
        if len(matches) != 1:
            raise ValueError(f"Expected exactly one {name}; got {len(matches)}")
        required[name] = matches[0]
    return {"schemaVersion": 1, "runtimeId": lock["id"], "version": lock["version"],
            "sourceRelease": lock["sourceRelease"], "archiveSha256": actual,
            "binaryCount": len(binaries), "licenseCandidateCount": len(candidates),
            "requiredExecutables": required, "distributionApproved": False,
            "limitations": "Names and hashes only; not a license determination or complete SBOM.",
            "entries": entries}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--archive", type=Path, required=True)
    p.add_argument("--lock", type=Path, required=True)
    p.add_argument("--report", type=Path, required=True)
    args = p.parse_args()
    lock = json.loads(args.lock.read_text(encoding="utf-8"))
    report = inventory(args.archive, lock)
    with args.report.open("x", encoding="utf-8") as out:
        json.dump(report, out, ensure_ascii=False, indent=2)
        out.write("\n")
    print(f"{report['binaryCount']} binaries, {report['licenseCandidateCount']} license candidates; distribution NOT approved.")


if __name__ == "__main__":
    main()
