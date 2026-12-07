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
BATTLE_ONLY = {866: "TRAINER_NEO_VESTA_MT_PYRE", 867: "TRAINER_NEO_CASPIAN_MT_PYRE"}
TOKEN = re.compile(r"\bTRAINER_[A-Z0-9_]+\b")


def read(path):
    return (ROOT / path).read_text(encoding="utf-8", errors="replace")


def fingerprint(ids):
    value = 2166136261
    for b in "".join(f"{i}:{name}\n" for i, name in sorted(ids.items())).encode("ascii"):
        value = ((value ^ b) * 16777619) & 0xffffffff
    return value


def parse_ids(source, has_battle_only):
    pairs = [(int(i), name) for name, i in re.findall(
        r"^#define\s+(TRAINER_[A-Z0-9_]+)\s+(\d+)\b", source, re.M)]
    ids = dict(pairs)
    expected = set(range(BASELINE_COUNT)) | (set(BATTLE_ONLY) if has_battle_only else set())
    if len(pairs) != len(ids) or set(ids) != expected:
        raise ValueError("trainer IDs are duplicated, missing or outside the frozen ABI")
    if len(set(ids.values())) != len(ids):
        raise ValueError("duplicate trainer names")
    return ids



def capacity_inventory(paths, destination):
    """Report candidate flags and namespace dependencies, not permission to allocate.

    Numeric mentions may be unrelated tile/species values; absence of lexical
    references does not establish historical or runtime safety.
    """
    flag_header = read("include/constants/flags.h")
    candidates = {i: f"FLAG_UNUSED_0x{i:03X}" for i in range(0x28A, 0x2A0)}
    names = {name: i for i, name in candidates.items()}
    symbol_refs = defaultdict(set)
    number_refs = defaultdict(set)
    dependencies = []
    dependency_pattern = re.compile(r"\b(?:TRAINERS_COUNT(?:_EMERALD|_FRLG)?|MAX_TRAINERS_COUNT(?:_EMERALD|_FRLG)?|TRAINER_PARTNER|TRAINER_FLAGS_START|TRAINER_FLAGS_END|SYSTEM_FLAGS|SanitizeTrainerId|IsPartnerTrainerId|TrainerIdToDefeatFlag)\b")
    flag_pattern = re.compile(r"\bFLAG_UNUSED_0x[0-9A-Fa-f]+\b")
    hex_pattern = re.compile(r"\b0[xX]([0-9A-Fa-f]+)\b")
    for path in paths:
        if not path.startswith(("data/", "src/", "include/", "asm/", "tools/", "test/")):
            continue
        if Path(path).suffix not in (".c", ".h", ".inc", ".s", ".json", ".pory", ".party", ".cpp", ".py"):
            continue
        for line_no, line in enumerate(read(path).splitlines(), 1):
            if dependency_pattern.search(line):
                dependencies.append((path, line_no, line.strip()))
            if path == "include/constants/flags.h":
                continue
            for name in set(flag_pattern.findall(line)):
                if name in names:
                    symbol_refs[names[name]].add(f"{path}:{line_no}")
            for number in set(hex_pattern.findall(line)):
                value = int(number, 16)
                if value in candidates:
                    number_refs[value].add(f"{path}:{line_no}")

    rows = []
    for address, name in candidates.items():
        declared = bool(re.search(rf"^#define\s+{name}\s+0x{address:03X}\b", flag_header, re.M))
        rows.append([f"0x{address:03X}", name, declared,
                     ";".join(sorted(symbol_refs[address])),
                     ";".join(sorted(number_refs[address])),
                     "REVIEW_ONLY"])
    print(f"Capacity candidate flags: {sum(row[2] for row in rows)}/{len(rows)} still named unused")
    print(f"Namespace dependency lines: {len(dependencies)}; no flag allocation authorized")
    if destination:
        with destination.with_name("TRAINER-CAPACITY-CANDIDATES.csv").open("w", newline="", encoding="utf-8") as out:
            writer = csv.writer(out)
            writer.writerow(["flag", "symbol", "declared_unused", "symbol_mentions", "hex_literal_mentions", "status"])
            writer.writerows(rows)
        with destination.with_name("TRAINER-CAPACITY-DEPENDENCIES.csv").open("w", newline="", encoding="utf-8") as out:
            writer = csv.writer(out)
            writer.writerow(["path", "line", "source"])
            writer.writerows(dependencies)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--csv", type=Path, help="write full inventory to this path")
    args = parser.parse_args()
    flags = read("include/constants/flags.h")
    extended = read("include/constants/opponents.h")
    has_battle_only = "#define TRAINERS_COUNT_EMERALD     868" in extended
    ids = parse_ids(extended, has_battle_only)
    if has_battle_only:
        if "#define MAX_TRAINERS_COUNT_EMERALD 864" not in extended or "SYSTEM_FLAGS != 0x860" not in flags:
            raise SystemExit("C17 must leave all saved trainer/system boundaries fixed")
        mapper = read("src/battle_setup.c").split("static u16 TrainerIdToDefeatFlag(u16 trainerId)", 1)[1].split("static u16 GetTrainerAFlag", 1)[0]
        if not re.search(r"if \(trainerId >= MAX_TRAINERS_COUNT\)\s*return 0;", mapper):
            raise SystemExit("C17 battle-only IDs must not look up or write a persistent defeat flag")
    if fingerprint({i: name for i, name in ids.items() if i < BASELINE_COUNT}) != BASELINE_FNV32:
        raise SystemExit("Existing trainer ID/name mapping changed; require audited migration")
    parties = re.findall(r"^===\s+(TRAINER_[A-Z0-9_]+)\s+===", read("src/data/trainers.party"), re.M)
    if len(parties) != len(ids) or set(parties) != set(ids.values()):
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
    capacity_inventory(paths, args.csv)
    rows = []
    for i, name in sorted(ids.items()):
        ref = refs[name]
        rows.append([i, name, f"0x{0x500+i:03X}" if i < BASELINE_COUNT else "BATTLE_ONLY",
                     *[";".join(sorted(ref[c])) for c in ("map_script", "rematch", "facility", "other", "test")],
                     "REVIEW_ONLY" if not any(ref[c] for c in ("map_script", "rematch", "facility", "other")) else "REFERENCED"])
    print(f"ABI: {BASELINE_COUNT} persistent identities, {len(parties)} party definitions, flags 0x500-0x85F")
    if has_battle_only:
        print("C17: 866/867 are battle-only; 864/865 remain reserved for partner indexing")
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
