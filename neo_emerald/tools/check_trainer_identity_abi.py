#!/usr/bin/env python3
"""Audit the frozen Neo Emerald trainer ABI and lexical reference inventory.

No unreferenced identity is automatically reclaimable: older saves may have
its defeat bit set, and indirect/generated script references may exist.
"""
import argparse
import csv
import re
import subprocess
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
BASELINE_FNV32 = 0x6f6c7350
BASELINE_COUNT = 864
TOKEN = re.compile(r"\bTRAINER_[A-Z0-9_]+\b")


def read(path):
    return (ROOT / path).read_text(encoding="utf-8", errors="replace")


def fingerprint(ids):
    value = 2166136261
    for b in "".join(f"{i}:{name}\n" for i, name in sorted(ids.items())).encode("ascii"):
        value = ((value ^ b) * 16777619) & 0xffffffff
    return value


def parse_ids(source):
    pairs = [(int(i), name) for name, i in re.findall(
        r"^#define\s+(TRAINER_[A-Z0-9_]+)\s+(\d+)\b", source, re.M)]
    ids = dict(pairs)
    if len(pairs) != len(ids) or set(ids) != set(range(BASELINE_COUNT)):
        raise ValueError("trainer IDs are duplicated, missing or outside the frozen ABI")
    if len(set(ids.values())) != len(ids):
        raise ValueError("duplicate trainer names")
    return ids


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--csv", type=Path, help="write full inventory to this path")
    args = parser.parse_args()
    ids = parse_ids(read("include/constants/opponents.h"))
    if fingerprint(ids) != BASELINE_FNV32:
        raise SystemExit("Existing trainer ID/name mapping changed; require audited migration")
    parties = re.findall(r"^===\s+(TRAINER_[A-Z0-9_]+)\s+===", read("src/data/trainers.party"), re.M)
    if len(parties) != BASELINE_COUNT or set(parties) != set(ids.values()):
        raise SystemExit("Trainer party coverage mismatch")
    refs = defaultdict(lambda: defaultdict(set))
    paths = subprocess.check_output(["git", "ls-files", "-z"], cwd=ROOT).decode().split("\0")
    for path in paths:
        if not path.startswith(("data/", "src/", "include/", "test/")):
            continue
        if Path(path).suffix not in (".c", ".h", ".inc", ".s", ".json", ".pory", ".party"):
            continue
        if path in ("include/constants/opponents.h", "src/data/trainers.party"):
            continue
        category = ("map_script" if path.startswith("data/maps/") else
                    "rematch" if any(s in path.lower() for s in ("rematch", "vs_seeker", "match_call")) else
                    "facility" if any(s in path.lower() for s in ("frontier", "trainer_hill", "battle_tower", "battle_pyramid")) else
                    "test" if path.startswith("test/") else "other")
        for name in set(TOKEN.findall(read(path))):
            refs[name][category].add(path)
    rows = []
    for i, name in sorted(ids.items()):
        ref = refs[name]
        rows.append([i, name, f"0x{0x500+i:03X}",
                     *[";".join(sorted(ref[c])) for c in ("map_script", "rematch", "facility", "other", "test")],
                     "REVIEW_ONLY" if not any(ref[c] for c in ("map_script", "rematch", "facility", "other")) else "REFERENCED"])
    print(f"ABI: {len(ids)} IDs, {len(parties)} party definitions, flags 0x500-0x85F")
    for j, label in enumerate(("map_script", "rematch", "facility", "other", "test"), 3):
        print(f"{label}: {sum(bool(row[j]) for row in rows)} identities with lexical references")
    candidates = [row[1] for row in rows if row[-1] == "REVIEW_ONLY"]
    print(f"Review-only identities ({len(candidates)}): {', '.join(candidates)}")
    print("No identity is authorized for reuse; inspect indirect references and historical saves.")
    if args.csv:
        with args.csv.open("w", newline="", encoding="utf-8") as out:
            writer = csv.writer(out)
            writer.writerow(["id", "name", "defeat_flag", "map_scripts", "rematch", "facility", "other", "tests", "status"])
            writer.writerows(rows)


if __name__ == "__main__":
    main()
