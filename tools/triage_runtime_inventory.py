"""Group observed runtime binaries into audit candidates, not license determinations."""
import argparse
import json
from collections import defaultdict
from pathlib import Path

FAMILIES = {
    "frei0r_plugins": ("https://github.com/dyne/frei0r", "Optional effects; not needed by current writer explicitly"),
    "ladspa_plugins": ("https://www.ladspa.org/", "Optional audio plugins; individual upstreams unresolved"),
    "mlt_modules": ("https://github.com/mltframework/mlt", "Review each module and transitive dependencies"),
    "qt_modules": ("https://code.qt.io/", "Determine actual Qt build and per-module license"),
    "ffmpeg": ("https://ffmpeg.org/legal.html", "Determine actual configuration and linked codecs"),
    "mlt_core": ("https://github.com/mltframework/mlt", "Core plus melt CLI; review separately"),
    "shotcut_tools": ("https://github.com/mltframework/shotcut", "Reference distribution apps; not required as AutoMake UI"),
    "speech_ai_candidates": ("https://github.com/ggml-org/whisper.cpp", "Name-based candidate; model and library origins unresolved"),
    "other_dependencies": (None, "Map individually to exact sources, versions, build flags and notices"),
}


def classify(path):
    p = path.lower()
    n = p.rsplit("/", 1)[-1]
    if "/lib/frei0r-1/" in p:
        return "frei0r_plugins"
    if "/lib/ladspa/" in p:
        return "ladspa_plugins"
    if "/lib/mlt/" in p:
        return "mlt_modules"
    if "/lib/qt6/" in p or "/lib/qml/" in p or n.startswith("qt6"):
        return "qt_modules"
    if n.startswith(("avcodec-", "avdevice-", "avfilter-", "avformat-", "avutil-", "swresample-", "swscale-")) or n in ("ffmpeg.exe", "ffplay.exe", "ffprobe.exe"):
        return "ffmpeg"
    if n in ("melt.exe", "libmlt-7.dll", "libmlt++-7.dll"):
        return "mlt_core"
    if n in ("shotcut.exe", "gopro2gpx.exe"):
        return "shotcut_tools"
    if n.startswith(("ggml", "libwhisper", "libparakeet")) or n == "whisper-cli.exe":
        return "speech_ai_candidates"
    return "other_dependencies"


def triage(inventory):
    if inventory.get("schemaVersion") != 1 or inventory.get("distributionApproved") is not False:
        raise ValueError("Unrecognized inventory or inconsistent approval")
    groups = defaultdict(list)
    seen = set()
    for entry in inventory["entries"]:
        if entry["category"] != "binary":
            continue
        path = entry["path"]
        if path.casefold() in seen:
            raise ValueError("Duplicate binary path")
        seen.add(path.casefold())
        if type(entry["bytes"]) is not int or entry["bytes"] < 0:
            raise ValueError("Invalid binary size")
        groups[classify(path)].append(entry)
    if len(seen) != inventory["binaryCount"]:
        raise ValueError("Binary count mismatch")
    result = []
    for name, (source, note) in FAMILIES.items():
        entries = sorted(groups[name], key=lambda e: e["path"].casefold())
        result.append({"family": name, "count": len(entries), "bytes": sum(e["bytes"] for e in entries),
                       "candidateSource": source, "note": note, "reviewState": "unreviewed",
                       "paths": [e["path"] for e in entries]})
    return {"schemaVersion": 1, "archiveSha256": inventory["archiveSha256"],
            "runtimeId": inventory["runtimeId"], "binaryCount": len(seen),
            "distributionApproved": False, "groups": result,
            "limitations": "Filename-based audit triage only; no exact source mapping, dependency closure or license approval."}


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--inventory", type=Path, required=True)
    p.add_argument("--report", type=Path, required=True)
    args = p.parse_args()
    report = triage(json.loads(args.inventory.read_text(encoding="utf-8")))
    with args.report.open("x", encoding="utf-8") as out:
        json.dump(report, out, indent=2, ensure_ascii=False)
        out.write("\n")
    for group in report["groups"]:
        print(f"{group['family']}: {group['count']} files / {group['bytes']} bytes / unreviewed")


if __name__ == "__main__":
    main()
