"""Unit tests for the source-only Dual Fang reconciliation guard."""
import unittest
from check_dual_fang_reconciliation import REQUIRED, validate


class ReconciliationGuardTests(unittest.TestCase):
    def setUp(self):
        self.source = "\n".join(
            f'SINGLE_BATTLE_TEST("{name}")' for name in REQUIRED
        )

    def test_complete_suite(self):
        self.assertEqual(validate(self.source), [])

    def test_missing_case(self):
        self.assertEqual(validate(self.source.split("\n", 1)[1]), [REQUIRED[0]])

    def test_duplicate_case(self):
        self.assertEqual(validate(self.source + "\n" + self.source.splitlines()[0]), [REQUIRED[0]])

    def test_commented_case_not_counted(self):
        first, rest = self.source.split("\n", 1)
        for comment in ("// " + first, "/* " + first + " */"):
            with self.subTest(comment=comment):
                self.assertEqual(validate(comment + "\n" + rest), [REQUIRED[0]])

    def test_whitespace_allowed(self):
        self.assertEqual(validate(self.source.replace('TEST("', 'TEST (\n "')), [])

    def test_every_required_case_is_independently_required(self):
        for name in REQUIRED:
            with self.subTest(name=name):
                declaration = f'SINGLE_BATTLE_TEST("{name}")'
                self.assertEqual(validate(self.source.replace(declaration, "")), [name])

    def test_every_required_case_rejects_duplicates(self):
        for name in REQUIRED:
            with self.subTest(name=name):
                self.assertEqual(
                    validate(self.source + f'\nSINGLE_BATTLE_TEST("{name}")'),
                    [name],
                )

    def test_multiple_missing_cases(self):
        missing = (REQUIRED[0], REQUIRED[-1])
        source = "\n".join(
            line for line in self.source.splitlines()
            if not any(f'"{name}"' in line for name in missing)
        )
        self.assertEqual(validate(source), list(missing))

    def test_empty_source_reports_all_required_cases(self):
        self.assertEqual(validate(""), list(REQUIRED))

    def test_unrelated_case_allowed(self):
        self.assertEqual(validate(self.source + '\nSINGLE_BATTLE_TEST("Unrelated")'), [])


if __name__ == "__main__":
    unittest.main()
