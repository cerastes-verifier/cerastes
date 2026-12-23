#!/usr/bin/env python3
"""Tests of recvtest_pairs.py: T-B's hand edit meets the rule, bad edits are refused.
usage: test_recvtest_pairs.py"""
import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

S = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(S / "tools"))
import recvtest_pairs as rp  # noqa: E402

PROBE = S / "il-analyst-b/p1"

METHOD = """method m(p_o__0: Ref)
{
  var t__0: Ref
  t__0 := loc(member(v_s__1, 0), 0)
  while (true)
    invariant ((v_x__2 != null) && (v_x__2 != loc(member(p_o__0, 0), 0))) ==> acc(v_x__2.v_int, k)
    invariant (loc(GB_g__0(), 0) != loc(member(p_o__0, 1), 0)) ==> acc(loc(GB_g__0(), 0).v_int, k)
    invariant ((v_q__3 != null) && (v_q__3 != p_a__4)) ==> acc(v_q__3.v_int, k)
    invariant ((v_q__3 != null) && (v_q__3 != t__0)) ==> acc(v_q__3.d_int, k)
    invariant ((v_q__3 != null) && (v_q__3 != loc(member(loc(member(p_o__0, 1), 0), 0), 0))) ==> acc(v_q__3.d_int, k)
    invariant ((v_q__3 != null) && (v_q__3 != loc(GB_g__0(), 0))) ==> acc(v_q__3.d_int, k)
    invariant ((v_q__3 != null) && ((p_a__4 != null) ==> (v_q__3 != p_a__4))) ==> acc(v_q__3.d_int, k)
  {
  }
  assert (p_a__4 != v_x__2) ==> (perm(v_x__2.v_int) < k)
}
"""


def one(old, new, count=1):
    assert METHOD.count(old) == count, old
    return METHOD.replace(old, new, 1)


class Good(unittest.TestCase):
    def test_tb_hand_edit(self):
        base = PROBE / "g1_global_beside_null_param.vpr"
        lines, changed, problems, kinds = rp.compare(base.read_text(), (PROBE / "g1_new.vpr").read_text())
        self.assertEqual(problems, [])
        self.assertEqual(lines, 5)
        self.assertEqual(sorted({o for _, _, o in changed}), ["p_o__0"])
        self.assertIn("assert", kinds)

    def test_chain_and_whole_antecedent(self):
        new = one("(v_x__2 != loc(member(p_o__0, 0), 0))",
                  "((p_o__0 != null) ==> (v_x__2 != loc(member(p_o__0, 0), 0)))")
        new = new.replace("invariant (loc(GB_g__0(), 0) != loc(member(p_o__0, 1), 0))",
                          "invariant ((p_o__0 != null) ==> (loc(GB_g__0(), 0) != loc(member(p_o__0, 1), 0)))", 1)
        lines, changed, problems, _ = rp.compare(METHOD, new)
        self.assertEqual((lines, len(changed), problems), (2, 2, []))

    def test_plain_temp_nested(self):
        new = one("(v_q__3 != p_a__4)) ==> acc(v_q__3.v_int", "((p_a__4 != null) ==> (v_q__3 != p_a__4))) ==> acc(v_q__3.v_int")
        new = new.replace("(v_q__3 != t__0)", "((v_s__1 != null) ==> (v_q__3 != t__0))", 1)
        new = new.replace("(v_q__3 != loc(member(loc(member(p_o__0, 1), 0), 0), 0))",
                          "((p_o__0 != null) ==> (v_q__3 != loc(member(loc(member(p_o__0, 1), 0), 0), 0)))", 1)
        lines, changed, problems, _ = rp.compare(METHOD, new)
        self.assertEqual((lines, len(changed), problems), (3, 3, []))


class Bad(unittest.TestCase):
    def refused(self, new):
        self.assertNotEqual(new, METHOD)
        self.assertNotEqual(rp.compare(METHOD, new)[2], [])

    def wrap(self, c, o):
        return f"(({o} != null) ==> {c})"

    def test_own_root(self):
        c = "(v_x__2 != loc(member(p_o__0, 0), 0))"
        self.refused(one(c, self.wrap(c, "v_x__2")))

    def test_other_variable(self):
        c = "(v_x__2 != loc(member(p_o__0, 0), 0))"
        self.refused(one(c, self.wrap(c, "p_a__4")))

    def test_member_named_as_root(self):
        c = "(v_q__3 != loc(member(loc(member(p_o__0, 1), 0), 0), 0))"
        self.refused(one(c, self.wrap(c, "loc(member(p_o__0, 1), 0)")))

    def test_global_other(self):
        c = "(v_q__3 != loc(GB_g__0(), 0))"
        self.refused(one(c, self.wrap(c, "GB_g__0()")))

    def test_already_tested(self):
        c = "((p_a__4 != null) ==> (v_q__3 != p_a__4))"
        self.refused(one(c, self.wrap(c, "p_a__4")))

    def test_consequent(self):
        self.refused(one("(perm(v_x__2.v_int) < k)", self.wrap("(perm(v_x__2.v_int) < k)", "p_a__4")))

    def test_not_a_receiver_comparison(self):
        self.refused(one("(v_x__2 != null)", self.wrap("(v_x__2 != null)", "v_x__2")))

    def test_other_difference(self):
        c = "(v_x__2 != loc(member(p_o__0, 0), 0))"
        self.refused(one(c, self.wrap(c, "p_o__0") + " && true"))

    def test_line_count(self):
        self.refused(METHOD + "// x\n")

    def test_map(self):
        with tempfile.TemporaryDirectory() as d:
            base, new = Path(d, "base"), Path(d, "new")
            base.mkdir()
            new.mkdir()
            c = "(v_x__2 != loc(member(p_o__0, 0), 0))"
            (base / "m.c.c23.vpr").write_text(METHOD)
            (new / "m.c.c23.vpr").write_text(one(c, self.wrap(c, "p_o__0")))
            (base / "m.c.c23.vpr.map").write_text("1\ta\n")
            (new / "m.c.c23.vpr.map").write_text("1\tb\n")
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(rp.main(["--dirs", str(base), str(new)]), 1)
            self.assertIn("the .map differs", out.getvalue())


class Dirs(unittest.TestCase):
    def test_list_and_new(self):
        with tempfile.TemporaryDirectory() as d:
            base, new = Path(d, "base"), Path(d, "new")
            base.mkdir()
            new.mkdir()
            c = "(v_x__2 != loc(member(p_o__0, 0), 0))"
            (base / "m.c.c23.vpr").write_text(METHOD)
            (new / "m.c.c23.vpr").write_text(one(c, f"((p_o__0 != null) ==> {c})"))
            (new / "n.c.c23.vpr").write_text(METHOD)
            (Path(d) / "list").write_text("q.c\n")
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                self.assertEqual(rp.main(["--list", str(Path(d) / "list"), "--dirs", str(base), str(new)]), 0)
            for text in ("new  n.c.c23.vpr", "outside m.c", "unchanged q.c"):
                self.assertIn(text, out.getvalue())


if __name__ == "__main__":
    unittest.main()
