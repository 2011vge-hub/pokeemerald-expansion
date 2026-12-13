"""Regression fixtures for the Grimyena source guard (no ROM claims)."""
import tempfile
import unittest
from pathlib import Path
from check_grimyena_base_registration import validate


class GrimyenaRegistrationTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.species = "include/constants/species.h"
        self.info = "src/data/pokemon/species_info.h"
        self.family = "src/data/pokemon/species_info/gen_3_families.h"
        self.write(self.species, "enum {\n SPECIES_GRIMYENA,\n};\n")
        self.write(self.info, "[SPECIES_GRIMYENA] = { .types = MON_TYPES(TYPE_DARK, TYPE_FIRE), },\n")
        self.write(self.family, "[SPECIES_MIGHTYENA] = { .evolutions = EVOLUTION({EVO_LEVEL, 38, SPECIES_GRIMYENA}), },\n")

    def write(self, path, content):
        target = self.root / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(content)

    def test_valid(self):
        self.assertEqual(validate(self.root), [])

    def test_duplicate_species(self):
        self.write(self.species, "SPECIES_GRIMYENA,\nSPECIES_GRIMYENA,\n")
        self.assertIn("Grimyena species declaration must be unique", validate(self.root))

    def test_wrong_typing(self):
        self.write(self.info, "[SPECIES_GRIMYENA] = { .types = MON_TYPES(TYPE_DARK), },\n")
        self.assertIn("Grimyena must be Dark/Fire", validate(self.root))

    def test_wrong_level(self):
        self.write(self.family, "[SPECIES_MIGHTYENA] = { .evolutions = EVOLUTION({EVO_LEVEL, 37, SPECIES_GRIMYENA}), },\n")
        self.assertIn("Missing Mightyena level 38 evolution", validate(self.root))

    def test_neighbor_cannot_satisfy_evolution(self):
        self.write(self.family, "[SPECIES_MIGHTYENA] = {},\n[SPECIES_OTHER] = { .evolutions = EVOLUTION({EVO_LEVEL, 38, SPECIES_GRIMYENA}), },\n")
        self.assertIn("Missing Mightyena level 38 evolution", validate(self.root))


if __name__ == "__main__":
    unittest.main()
