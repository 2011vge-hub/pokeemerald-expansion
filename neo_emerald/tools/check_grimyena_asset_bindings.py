"""Report unresolved Grimyena asset bindings without allocating persistent IDs."""
import re
from pathlib import Path
import sys

FIELDS = ("frontPic", "backPic", "palette", "shinyPalette", "iconSprite", "cryId", "natDexNum")

def unresolved(source):
    # Ignore C comments, retaining newlines so species boundaries stay intact.
    source = re.sub(r"/\*[\s\S]*?\*/|//[^\n]*", lambda m: " " + "\n" * m.group(0).count("\n"), source)
    match = re.search(r"(?m)^\s*\[SPECIES_GRIMYENA\]\s*=", source)
    if not match:
        raise ValueError("Grimyena species definition missing")
    block = re.split(r"(?m)^\s*\[SPECIES_[A-Z0-9_]+\]\s*=", source[match.end():], maxsplit=1)[0]
    issues = []
    for field in FIELDS:
        value = re.search(r"\." + field + r"\s*=\s*([A-Za-z0-9_]+)", block)
        if not value or "grimyena" not in value.group(1).lower():
            issues.append(field)
    # Macro-based assets are not covered by the designated initializer checks.
    for macro, label in (("FOOTPRINT", "footprint"), ("OVERWORLD", "overworld")):
        binding = re.search(r"\b" + macro + r"\s*\(([^)]*)\)", block)
        if not binding or not re.search(r"\bGrimyena\b", binding.group(1), re.IGNORECASE):
            issues.append(label)
    return issues

if __name__ == "__main__":
    root = Path(sys.argv[1] if len(sys.argv) > 1 else ".")
    issues = unresolved((root / "src/data/pokemon/species_info.h").read_text())
    for field in issues:
        print("Unresolved:", field)
    sys.exit(bool(issues))
