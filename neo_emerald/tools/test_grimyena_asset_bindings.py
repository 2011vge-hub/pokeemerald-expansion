"""Regression fixtures for the Grimyena asset-reference audit."""
import unittest

from check_grimyena_asset_bindings import FIELDS, unresolved


def fixture(footprint="Grimyena", overworld="Grimyena", omit=()):
    fields = "\n".join(
        f"    .{field} = GrimyenaAsset," for field in FIELDS if field not in omit
    )
    macros = "\n".join(
        f"    {macro}({value})"
        for macro, value in (("FOOTPRINT", footprint), ("OVERWORLD", overworld))
        if value is not None
    )
    return f"[SPECIES_GRIMYENA] = {{\n{fields}\n{macros}\n}},\n"


class AssetBindingTests(unittest.TestCase):
    def test_native_references(self):
        self.assertEqual(unresolved(fixture()), [])

    def test_inherited_macros(self):
        self.assertEqual(unresolved(fixture("Mightyena", "Mightyena")), ["footprint", "overworld"])

    def test_missing_macros(self):
        self.assertEqual(unresolved(fixture(None, None)), ["footprint", "overworld"])

    def test_next_species_does_not_supply_missing_assets(self):
        source = fixture(None, None) + "[SPECIES_OTHER] = {\n FOOTPRINT(Other)\n OVERWORLD(Other)\n},"
        self.assertEqual(unresolved(source), ["footprint", "overworld"])

    def test_missing_designated_field(self):
        self.assertEqual(unresolved(fixture(omit=("cryId",))), ["cryId"])

    def test_unrelated_designated_assets(self):
        for field in FIELDS:
            with self.subTest(field=field):
                source = fixture().replace(f".{field} = GrimyenaAsset", f".{field} = PoochyenaAsset")
                self.assertEqual(unresolved(source), [field])

    def test_unrelated_macro_assets(self):
        self.assertEqual(unresolved(fixture("Poochyena", "Poochyena")), ["footprint", "overworld"])

    def test_commented_designated_fields(self):
        for field in FIELDS:
            with self.subTest(field=field):
                binding = f".{field} = GrimyenaAsset,"
                for comment in (f"// {binding}", f"/* {binding} */"):
                    self.assertEqual(unresolved(fixture().replace(binding, comment)), [field])

    def test_commented_macros(self):
        source = fixture().replace("FOOTPRINT(Grimyena)", "/* FOOTPRINT(Grimyena) */")
        source = source.replace("OVERWORLD(Grimyena)", "// OVERWORLD(Grimyena)")
        self.assertEqual(unresolved(source), ["footprint", "overworld"])

    def test_native_overworld_mixed_assets(self):
        for index in (0, 5, 6):
            with self.subTest(index=index):
                args = ["Grimyena", "SIZE", "WIDTH", "HEIGHT", "FLAGS", "Grimyena", "Grimyena"]
                args[index] = "Mightyena"
                self.assertEqual(unresolved(fixture(overworld=", ".join(args))), ["overworld"])

    def test_native_overworld_all_owned(self):
        self.assertEqual(unresolved(fixture(overworld="Grimyena, SIZE, WIDTH, HEIGHT, FLAGS, Grimyena, Grimyena")), [])

    def test_invalid_overworld_arity(self):
        self.assertEqual(unresolved(fixture(overworld="Grimyena, Grimyena")), ["overworld"])

    def test_missing_species(self):
        with self.assertRaises(ValueError):
            unresolved("[SPECIES_OTHER] = {}")


if __name__ == "__main__":
    unittest.main()
