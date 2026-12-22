#!/usr/bin/env python3
"""Tests of nulltest_pairs.py: the hand edits of spike 4 and of T-B's probes meet the rule, bad edits are refused.
usage: test_nulltest_pairs.py"""
import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

S = Path(__file__).resolve().parent.parent
W = S.parents[2]
sys.path.insert(0, str(S / "tools"))
import nulltest_pairs as np  # noqa: E402

SPIKE = W / "internal/pending/s11/planning/spike4/out"
PROBE = S / "il-analyst-b/p28"
GOOD = [(SPIKE / f"{n}.vpr", SPIKE / f"{n}.new.vpr") for n in
        ("r1_param_beside_null_param", "r2_local_beside_null_param", "r2b_local_beside_null_local")]
GOOD += [(PROBE / "a_param_null.vpr", PROBE / "a_new.vpr"), (PROBE / "b_local_null.vpr", PROBE / "b_new.vpr")]

# a part's slot and a root in one method, with a conjunct already null-tested
METHOD = """method m(p: Ref)
{
  var t__0: Ref
  t__0 := loc(member(v_s, 0), 0)
  while (true)
    invariant ((v_x != null) && (block_of(v_x) != block_of(t__0))) ==> acc(v_x.v_int, k)
    invariant ((v_q != null) && (block_of(v_q) != block_of(v_o))) ==> acc(loc(block_of(v_q), (-1)).tok, kt)
    invariant ((v_q != null) && ((v_o != null) ==> (block_of(v_q) != block_of(v_o)))) ==> acc(v_q.v_int, k)
    invariant ((v_q != null) && (v_o != null)) ==> (block_of(v_q) != block_of(v_o))
  {
  }
}
"""


def one(old, new, count=1):
    assert METHOD.count(old) == count, old
    return METHOD.replace(old, new, 1)


class Good(unittest.TestCase):
    def test_hand_edits(self):
        for base, new in GOOD:
            lines, changed, problems = np.compare(base.read_text(), new.read_text())
            self.assertEqual(problems, [], base.name)
            self.assertGreater(lines, 0, base.name)

    def test_part_and_root(self):
        new = one("(block_of(v_x) != block_of(t__0))", "((v_s != null) ==> (block_of(v_x) != block_of(t__0)))")
        new = new.replace("&& (block_of(v_q) != block_of(v_o))) ==> acc(loc",
                          "&& ((v_o != null) ==> (block_of(v_q) != block_of(v_o)))) ==> acc(loc")
        lines, changed, problems = np.compare(METHOD, new)
        self.assertEqual((lines, len(changed), problems), (2, 2, []))


class Bad(unittest.TestCase):
    def refused(self, new):
        self.assertNotEqual(new, METHOD)
        self.assertNotEqual(np.compare(METHOD, new)[2], [])

    def test_wrong_o(self):
        self.refused(one("(block_of(v_x) != block_of(t__0))", "((v_o != null) ==> (block_of(v_x) != block_of(t__0)))"))

    def test_the_slot_itself_as_o(self):
        self.refused(one("(block_of(v_x) != block_of(t__0))", "((t__0 != null) ==> (block_of(v_x) != block_of(t__0)))"))

    def test_own_root(self):
        self.refused(one("&& (block_of(v_q) != block_of(v_o))) ==> acc(loc",
                         "&& ((v_q != null) ==> (block_of(v_q) != block_of(v_o)))) ==> acc(loc"))

    def test_dropped_conjunct(self):
        self.refused(one(" && (block_of(v_x) != block_of(t__0)))", ")"))

    def test_changed_operator(self):
        self.refused(one("block_of(v_x) != block_of(t__0)", "block_of(v_x) == block_of(t__0)"))

    def test_second_edit_on_the_line(self):
        new = one("(block_of(v_x) != block_of(t__0))", "((v_s != null) ==> (block_of(v_x) != block_of(t__0)))")
        self.refused(new.replace("acc(v_x.v_int, k)", "acc(v_x.v_int, write)"))

    def test_tested_twice(self):
        self.refused(one("((v_o != null) ==> (block_of(v_q) != block_of(v_o))))",
                         "((v_o != null) ==> ((v_o != null) ==> (block_of(v_q) != block_of(v_o)))))"))

    def test_the_right_side_of_an_implication(self):
        self.refused(one("==> (block_of(v_q) != block_of(v_o))\n", "==> ((v_o != null) ==> (block_of(v_q) != block_of(v_o)))\n"))

    def test_other_direction_of_null(self):
        self.refused(one("(block_of(v_x) != block_of(t__0))", "((v_s == null) ==> (block_of(v_x) != block_of(t__0)))"))

    def test_line_added(self):
        self.refused(one("  {\n  }\n", "  {\n    assert true\n  }\n"))

    def test_line_removed(self):
        self.refused(one("  var t__0: Ref\n", ""))

    def test_a_temporary_with_two_definitions(self):
        base = METHOD.replace("  while (true)\n", "  t__0 := loc(member(v_o, 0), 0)\n  while (true)\n")
        new = base.replace("(block_of(v_x) != block_of(t__0))", "((v_s != null) ==> (block_of(v_x) != block_of(t__0)))")
        self.assertNotEqual(np.compare(base, new)[2], [])


class Dirs(unittest.TestCase):
    """--dirs: a base-only file fails and is listed, a new-only one is listed"""

    def run_dirs(self, base_files, new_files):
        with tempfile.TemporaryDirectory() as tmp:
            for side, names in (("base", base_files), ("new", new_files)):
                (Path(tmp) / side).mkdir()
                for name in names:
                    (Path(tmp) / side / name).write_text(METHOD)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                code = np.main(["--dirs", f"{tmp}/base", f"{tmp}/new"])
            return code, out.getvalue()

    def test_base_only(self):
        code, out = self.run_dirs(["a.vpr", "b.vpr"], ["a.vpr"])
        self.assertEqual(code, 1, out)
        self.assertIn("FAIL b.vpr: only in the base", out)

    def test_new_only(self):
        code, out = self.run_dirs(["a.vpr"], ["a.vpr", "c.vpr"])
        self.assertEqual(code, 0, out)
        self.assertIn("new  c.vpr", out)
        self.assertIn("1 only new", out)


if __name__ == "__main__":
    unittest.main()
