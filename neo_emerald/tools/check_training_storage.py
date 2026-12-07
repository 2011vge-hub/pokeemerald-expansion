#!/usr/bin/env python3
"""Conservative tracked-source inventory for the proposed SaveBlock1 storage."""
from pathlib import Path
import re
import subprocess

ROOT = Path(__file__).resolve().parents[2]
cfg = (ROOT / "include/config/save.h").read_text()
assert re.search(r"^#define\s+FREE_EXTRA_SEEN_FLAGS_SAVEBLOCK1\s+FALSE\b", cfg, re.M)
header = (ROOT / "include/global.h").read_text()
assert re.search(r"u8\s+filler1\[0x34\];", header)
# All literal references to the field are inventoried, even unrelated structs.
# A new reference requires manual review; broad whole-struct writes and
# historical external writers still need separate analysis.
allowed = {"include/global.h", "src/battle_tent.c", "test/neo_null.c"}
p = subprocess.run(["git", "grep", "-n", "-w", "filler1", "--", "*.c", "*.h", "*.inc", "*.s"], cwd=ROOT, text=True, capture_output=True)
assert p.returncode == 0, p.stderr
unexpected = []
for line in p.stdout.splitlines():
    print(line)
    if line.split(":", 1)[0] not in allowed:
        unexpected.append(line)
assert not unexpected, "Review additional filler1 references before integration: " + repr(unexpected)
print("PASS tracked literal reference allowlist; not a complete historical migration audit")
