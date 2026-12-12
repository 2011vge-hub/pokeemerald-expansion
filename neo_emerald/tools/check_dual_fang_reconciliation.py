"""Source-only reconciliation guard; does not substitute for native battle tests."""
import re
from pathlib import Path
import sys

REQUIRED = (
    "Dual Fang repeats eligible biting moves half the time",
    "Dual Fang does not repeat non-biting moves",
    "Dual Fang repeats Fire Fang half the time",
    "Dual Fang does not repeat non-biting Fire moves",
    "Dual Fang repeats Thunder Fang half the time",
    "Dual Fang repeats Ice Fang half the time",
    "Dual Fang does not repeat an inherently multi-strike move",
    "Dual Fang does not repeat a biting move against an immune target",
    "Dual Fang cannot bypass Protect",
    "Dual Fang does not repeat non-biting Dark moves",
    "Dual Fang does not repeat status moves",
)

def validate(source):
    source = re.sub(r'//[^\n]*|/\*[\s\S]*?\*/', '', source)
    names = re.findall(r'\bSINGLE_BATTLE_TEST\s*\(\s*"([^"]+)"\s*\)', source)
    return [name for name in REQUIRED if names.count(name) != 1]

if __name__ == "__main__":
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).resolve().parents[2] / "test/battle/ability/dual_fang.c"
    failures = validate(path.read_text(encoding="utf-8"))
    if failures:
        sys.exit("Missing or duplicated regression cases: " + "; ".join(failures))
    print("All 11 required Dual Fang regression names present exactly once (source only).")
