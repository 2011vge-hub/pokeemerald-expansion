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

    def test_unrelated_case_allowed(self):
        self.assertEqual(validate(self.source + '\nSINGLE_BATTLE_TEST("Unrelated")'), [])


if __name__ == "__main__":
    unittest.main()
