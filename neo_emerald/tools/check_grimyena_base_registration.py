"""Source-only guard for approved Grimyena base evolution; no Mega readiness claim."""
import re
from pathlib import Path
import sys

def validate(root):
    root = Path(root)
    species = (root / "include/constants/species.h").read_text()
    info = (root / "src/data/pokemon/species_info.h").read_text()
    family = (root / "src/data/pokemon/species_info/gen_3_families.h").read_text()
    errors = []
    if len(re.findall(r"(?m)^\s*SPECIES_GRIMYENA\s*(?:=\s*[^,]+)?\s*,", species)) != 1:
        errors.append("Grimyena species declaration must be unique")
    match = re.search(r"(?m)^\s*\[SPECIES_GRIMYENA\]\s*=", info)
    if not match:
        errors.append("Missing Grimyena species info")
    else:
        block = re.split(r"(?m)^\s*\[SPECIES_[A-Z0-9_]+\]\s*=", info[match.end():], maxsplit=1)[0]
        if not re.search(r"\.types\s*=\s*MON_TYPES\(\s*TYPE_DARK\s*,\s*TYPE_FIRE\s*\)", block):
            errors.append("Grimyena must be Dark/Fire")
    mightyena = re.search(r"(?m)^\s*\[SPECIES_MIGHTYENA\]\s*=", family)
    if not mightyena:
        errors.append("Missing Mightyena species info")
    else:
        block = re.split(r"(?m)^\s*\[SPECIES_[A-Z0-9_]+\]\s*=", family[mightyena.end():], maxsplit=1)[0]
        if not re.search(r"\{\s*EVO_LEVEL\s*,\s*38\s*,\s*SPECIES_GRIMYENA\s*\}", block):
            errors.append("Missing Mightyena level 38 evolution")
    return errors

if __name__ == "__main__":
    errors = validate(sys.argv[1] if len(sys.argv) > 1 else ".")
    for error in errors:
        print(error)
    sys.exit(bool(errors))
