#!/usr/bin/env python3
"""Tests of classify_va.py: T-A's hand edits (completed by the separation row they leave) and a small method meet the
rule, bad edits and the two unsound hand forms are refused.
usage: test_classify_va.py"""
import contextlib
import io
import sys
import tempfile
import unittest
from pathlib import Path

S = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(S / "tools"))
import classify_va as va  # noqa: E402

HAND = S / "il-analyst-a/hand"
BASE = S / "base/vpr/tests/memory"
Q = "loc(member(res, 0), 0).v_ptr_int"
G = f"(!({Q} == null))"
C = "loc(GB_w__0(), 0) == res"
E = f"({G} && (!({C})))"
CLAUSE = f"((acc(loc(block_of({Q}), (-1)).tok) && loc(block_of({Q}), (-1)).tok) && acc(lvloc(block_of({Q})).lv))"
OTHER = "loc(member(loc(GB_w__0(), 0), 0), 0).v_ptr_int"

METHOD = f"""method f_w__0() returns (res: Ref)
  ensures ((!({C})) ==> (acc(loc(member(res, 0), 0).v_ptr_int))) && ((!({Q} == null)) ==> true)
{{
  assert false ==> ({Q} != null)
  assert false ==> (offset_of({Q}) == 0)
  assert ((!({OTHER} == null)) && false) ==> (lvloc(block_of({OTHER})) != lvloc(block_of({Q})))
  assert false
  assert forperm t: Ref [t.tok] :: false
}}
"""


def edit(*pairs, text=METHOD):
    for old, new in pairs:
        assert text.count(old) >= 1, old
        text = text.replace(old, new, 1)
    return text


ROWS = ((f"assert false ==> ({Q}", f"assert {E} ==> ({Q}"),
        ("assert false ==> (offset_of", f"assert {E} ==> (offset_of"),
        ("&& false) ==> (lvloc", f"&& {E}) ==> (lvloc"))
CARRIED = edit(*ROWS)
UNCARRIED_POST = ((f"((!({Q} == null)) ==> true)", f"((!({Q} == null)) ==> {CLAUSE})"),)
UNCARRIED_ROWS = ((f"assert false ==> ({Q}", f"assert {G} ==> ({Q}"),
                  ("assert false ==> (offset_of", f"assert {G} ==> (offset_of"),
                  ("&& false) ==> (lvloc", f"&& {G}) ==> (lvloc"),
                  (":: false\n", f":: {G} && ((offset_of({Q}) == 0) && (t == loc(block_of({Q}), (-1))))\n"))


def mixed_post(text, clause=CLAUSE):
    """the postcondition under `!C` and the leak row's exemption under `G && !C`"""
    return edit((f"((!({Q} == null)) ==> true)", f"((!({Q} == null)) ==> ((!({C})) ==> ({clause})))"),
                (":: false\n", f":: ({G} && (!({C}))) && ((offset_of({Q}) == 0) && (t == loc(block_of({Q}), (-1))))\n"),
                text=text)


BODILESS = f"""method f_w__0() returns (res: Ref)
  ensures ((!({C})) ==> (acc(loc(member(res, 0), 0).v_ptr_int))) && ((!({Q} == null)) ==> true)
"""
CARRIES = va.Expect("carried", C)
MIXED = va.Expect("mixed", C)
NOTHING = va.Expect("uncarried", "-")


def bodiless(post):
    return BODILESS.replace(f"((!({Q} == null)) ==> true)", f"((!({Q} == null)) ==> {post})")


class Good(unittest.TestCase):
    def test_carried_rows(self):
        lines, kinds, problems = va.compare(METHOD, CARRIED, CARRIES)
        self.assertEqual((lines, kinds, problems), (3, {"carried": 3}, []))

    def test_uncarried_new_test(self):
        new = edit(*UNCARRIED_POST, *UNCARRIED_ROWS)
        lines, kinds, problems = va.compare(METHOD, new, NOTHING, new_tests=True)
        self.assertEqual(problems, [])
        self.assertEqual((lines, kinds), (5, {"uncarried": 4, "leak": 1}))

    def test_mixed_both_nestings(self):
        for repl in (f"((!({Q} == null)) ==> ((!({C})) ==> ({CLAUSE})))",
                     f"((!({C})) ==> ((!({Q} == null)) ==> ({CLAUSE})))"):
            new = mixed_post(CARRIED).replace(f"((!({Q} == null)) ==> ((!({C})) ==> ({CLAUSE})))", repl)
            lines, kinds, problems = va.compare(METHOD, new, MIXED, new_tests=True)
            self.assertEqual(problems, [], repl)
            self.assertEqual((lines, kinds), (5, {"carried": 4, "leak": 1}))

    def test_bodiless_kinds(self):
        for post, expect in ((f"((!({C})) ==> ({CLAUSE}))", CARRIES), (f"((!({C})) ==> ({CLAUSE}))", MIXED),
                             (CLAUSE, NOTHING)):
            self.assertEqual(va.compare(BODILESS, bodiless(post), expect, new_tests=True)[2], [], post)
        self.assertNotEqual(va.compare(BODILESS, BODILESS, CARRIES, new_tests=True)[2], [])
        self.assertNotEqual(va.compare(BODILESS, bodiless(CLAUSE), CARRIES, new_tests=True)[2], [])

    def test_none(self):
        plain = METHOD.replace(f" && ((!({Q} == null)) ==> true)", "")
        self.assertEqual(va.compare(plain, plain, va.Expect("none", "-"), new_tests=True)[2], [])
        self.assertNotEqual(va.compare(METHOD, METHOD, va.Expect("none", "-"), new_tests=True)[2], [])
        self.assertNotEqual(va.compare(plain, plain, CARRIES, new_tests=True)[2], [])

    def test_table(self):
        with tempfile.TemporaryDirectory() as d:
            t = Path(d, "kinds")
            t.write_text(f"# c\n\na.c\tcarried\t{C}\nb.c\tuncarried\t-\n")
            table = va.read_kinds(t)
            self.assertEqual((table["a.c"].kind, table["b.c"].kind), ("carried", "uncarried"))
            for bad in ("a.c\tcarried\t-\n", "a.c\tuncarried\t" + C + "\n", "a.c\tfine\t-\n", "a.c carried\n",
                        "a.c\tnone\t-\na.c\tnone\t-\n"):
                t.write_text(bad)
                with self.assertRaises(ValueError, msg=bad):
                    va.read_kinds(t)

    @unittest.skipUnless(HAND.is_dir() and BASE.is_dir(), "session files")
    def test_hand_edits(self):
        base = (BASE / "owning_field_cover.c.c23.vpr").read_text()
        new = (HAND / "owning_field_cover.ii.vpr").read_text()
        miss = "&& false) ==> (lvloc"
        cov = "loc(GB_where__s__0(), 0) == res"
        expect = va.Expect("carried", "res == loc(GB_where__s__0(), 0)")
        fixed = new.replace(miss, f"&& ((!({Q} == null)) && (!({cov})))) ==> (lvloc", 1)
        self.assertNotEqual(va.compare(base, new, expect)[2], [])
        lines, kinds, problems = va.compare(base, fixed, expect)
        self.assertEqual((lines, kinds, problems), (13, {"carried": 13}, []))
        for name in ("b3", "p1", "p2", "st2"):
            problems = va.compare((HAND / f"{name}.base.vpr").read_text(), (HAND / f"{name}.N.vpr").read_text(),
                                  NOTHING, new_tests=True)[2]
            self.assertEqual(problems, [], name)

    @unittest.skipUnless(HAND.is_dir(), "session files")
    def test_unsound_hand_edits_are_refused(self):
        """Audit A's should-fix 2: p2.A is the plan's first form (`!cov ==>` for a cover that carries nothing), b1.ii the
        rows under `g && !cov` for such a cover; p2's and b1's contracts ask for `uncarried`."""
        for name, hand in (("p2", "p2.A"), ("b1", "b1.ii"), ("b1", "b1.ii")):
            base = (HAND / f"{name}.base.vpr").read_text()
            new = (HAND / f"{hand}.vpr").read_text()
            for new_tests in (True, False):
                self.assertNotEqual(va.compare(base, new, NOTHING, new_tests)[2], [], (hand, new_tests))


class Nested(unittest.TestCase):
    """rows inside an `if`, a leak row that keeps another term, a routed read, a mixed cover"""

    def test_indented_row_and_extended_leak(self):
        base = METHOD.replace("  assert false ==> (offset_of", "    assert false ==> (offset_of")
        base = base.replace(":: false\n", ":: (t == null) && (t != res)\n")
        term = f"(({G} && (!({C}))) && ((offset_of({Q}) == 0) && (t == loc(block_of({Q}), (-1)))))"
        new = CARRIED.replace(f"  assert {E} ==> (offset_of", f"    assert {E} ==> (offset_of")
        new = new.replace(f"((!({Q} == null)) ==> true)", f"((!({Q} == null)) ==> ((!({C})) ==> ({CLAUSE})))")
        new = new.replace(":: false\n", f":: ((t == null) && (t != res)) || {term}\n")
        lines, kinds, problems = va.compare(base, new, MIXED, new_tests=True)
        self.assertEqual((lines, kinds, problems), (5, {"carried": 4, "leak": 1}, []))
        self.assertNotEqual(va.compare(base, new.replace("((t == null) && (t != res)) || ", ""), MIXED,
                                       new_tests=True)[2], [])

    def test_routed_read_and_null_test(self):
        routed = f"(((p_s__0 != null) && (res == loc(member(p_s__0, 0), 0))) ? loc(member(p_s__0, 0), 0).v_ptr_int : {Q})"
        base = METHOD.replace(f"((!({Q} == null)) ==> true)", f"((!({routed} == null)) ==> true)")
        g = f"(!(p_s__0 == null))"
        new = base
        for old_, new_ in ROWS:
            new = new.replace(old_, new_.replace(C, f"({C}) || (res == null)"), 1)
        self.assertNotEqual(va.compare(base, new, CARRIES)[2], [])
        good = base
        for old_, new_ in ROWS:
            good = good.replace(old_, new_, 1)
        self.assertEqual(va.compare(base, good, CARRIES)[2], [])
        guarded = good.replace(E, f"({G} && (!({g} && ({C}))))")
        self.assertEqual(va.compare(base, guarded, CARRIES)[2], [])
        other = good.replace(E, f"({G} && (!((res == null) && ({C}))))")
        self.assertNotEqual(va.compare(base, other, CARRIES)[2], [])

    @unittest.skipUnless((S / "test-mutator-a/hand/mixed_body.N.vpr").exists(), "session files")
    def test_mixed_hand_edits(self):
        a = S / "test-mutator-a"
        mixed = va.Expect("mixed", "res == loc(member(p_s__0, 0), 0)")
        both = va.Expect("mixed", "res == loc(member(p_s__0, 0), 0) || res == loc(member(p_s__0, 1), 0)")
        for hand, name in (("mixed_body", "owning_cover_mixed_body"), ("mixed_nobody", "owning_cover_mixed_nobody")):
            base = (a / f"vpr/{name}.c23.vpr").read_text()
            new = (a / f"hand/{hand}.N.vpr").read_text()
            self.assertEqual(va.compare(base, new, mixed, new_tests=True)[2], [], hand)
            self.assertNotEqual(va.compare(base, new, both, new_tests=True)[2], [], hand)


class RoutedArgument(unittest.TestCase):
    """a routed read is `(c ? x : d)` as an operand and `c ? x : d` as a function's argument"""

    R = "((res == loc(s, 0)) ? loc(s, 0).v_ptr_int : res.v_ptr_int)"
    A = "(res == loc(s, 0)) ? loc(s, 0).v_ptr_int : res.v_ptr_int"
    C = "res == loc(s, 0)"

    def method(self, post, row, leak):
        return (f"method f_w__0() returns (res: Ref)\n"
                f"  ensures ((!({self.C})) ==> (acc(loc(s, 0).v_ptr_int))) && ({post})\n"
                "{\n"
                f"  assert {row} ==> (offset_of({self.R}) == 0)\n"
                f"  assert forperm t: Ref [t.tok] :: {leak}\n"
                "}\n")

    def pair(self, arg, amount=""):
        clause = f"((acc(loc(block_of({arg}), (-1)).tok{amount})) && acc(lvloc(block_of({arg})).lv))"
        guard = f"(!({self.R} == null))"
        under = f"({guard} && (!({self.C})))"
        base = self.method(f"{guard} ==> true", "false", "false")
        new = self.method(f"{guard} ==> ((!({self.C})) ==> {clause})", under,
                          f"{under} && ((offset_of({arg}) == 0) && (t == loc(block_of({arg}), (-1))))")
        return base, new

    def compare(self, base, new):
        return va.compare(base, new, va.Expect("mixed", self.C), new_tests=True)

    def test_argument_form(self):
        lines, kinds, problems = self.compare(*self.pair(self.A))
        self.assertEqual((lines, kinds, problems), (3, {"carried": 2, "leak": 1}, []))

    def test_a_fraction_is_refused(self):
        self.assertNotEqual(self.compare(*self.pair(self.A, ", write / 2"))[2], [])

    def test_leak_row_reads_the_site_directly(self):
        base, new = self.pair(self.A)
        direct = (f"((!({self.R} == null)) && (!({self.C}))) && ((offset_of(res.v_ptr_int) == 0) && "
                  "(t == loc(block_of(res.v_ptr_int), (-1))))")
        new = "".join(f"  assert forperm t: Ref [t.tok] :: {direct}\n" if "forperm" in line else line + "\n"
                      for line in new.splitlines())
        self.assertEqual(self.compare(base, new)[2], [])
        self.assertNotEqual(self.compare(base, new.replace("res.v_ptr_int), (-1)", "res.w_ptr_int), (-1)"))[2], [])

    def test_other_site_as_argument(self):
        self.assertNotEqual(self.compare(*self.pair("res.v_ptr_int"))[2], [])


class Bad(unittest.TestCase):
    def refused(self, new, expect=CARRIES, **kw):
        self.assertNotEqual(new, METHOD)
        self.assertNotEqual(va.compare(METHOD, new, expect, **kw)[2], [], new)

    def test_wrong_cover(self):
        for c in ("loc(GB_other__0(), 0) == res", "res == null", f"({C}) || (res == null)"):
            self.refused(edit(*[(o, n.replace(f"(!({C}))", f"(!({c}))")) for o, n in ROWS]))

    def test_the_contract_names_another_term(self):
        self.refused(CARRIED, va.Expect("carried", "res == null"))
        self.refused(CARRIED, va.Expect("carried", f"({C}) || (res == null)"))
        self.refused(CARRIED, NOTHING)
        self.refused(edit(*UNCARRIED_POST, *UNCARRIED_ROWS), CARRIES, new_tests=True)
        self.refused(edit(*UNCARRIED_POST, *UNCARRIED_ROWS), MIXED, new_tests=True)

    def test_cover_not_negated(self):
        self.refused(edit(*[(o, n.replace(f"(!({C}))", f"({C})")) for o, n in ROWS]))

    def test_wrong_guard(self):
        self.refused(edit(*[(o, n.replace(G, f"(!({OTHER} == null))", 1)) for o, n in ROWS]))

    def test_guard_dropped(self):
        self.refused(edit(*[(o, n.replace(E, f"(!({C}))")) for o, n in ROWS]))

    def test_uncarried_outside_new_tests(self):
        self.refused(edit(*UNCARRIED_ROWS))
        self.refused(edit(*UNCARRIED_POST), NOTHING)

    def test_a_row_left_false(self):
        self.refused(edit(*ROWS[:2]))

    def test_postcondition_without_clause(self):
        self.refused(edit((f"((!({Q} == null)) ==> true)", f"((!({Q} == null)) ==> (1 == 1))"), text=CARRIED),
                     MIXED, new_tests=True)

    def test_carried_body_states_true(self):
        self.refused(mixed_post(CARRIED), CARRIES, new_tests=True)

    def test_plain_assert_false(self):
        self.refused(edit(("  assert false\n", f"  assert {E}\n"), text=CARRIED))

    def test_other_difference(self):
        self.refused(edit(("(offset_of(", "(offset_of( "), text=CARRIED))

    def test_line_count(self):
        self.refused(CARRIED + "// x\n")


L0 = "res == loc(member(p_s__1, 0), 0)"
L1 = "res == loc(member(p_s__1, 1), 0)"
LEAVES = f"(({L0}) || ({L1}))"
CELL = "((!(p_p__0 == null)) && (p_p__0 == res))"
CHAIN = f"(({L0}) ? loc(member(p_s__1, 0), 0).v_int : loc(member(p_s__1, 1), 0).v_int)"
STATIC_CELL = "(loc(GB_g__0(), 0) == res)"


def read_of(cond):
    return f"(({cond}) ? {CHAIN} : res.v_int)"


def contract(cond, antecedent=None):
    """a bodiless method whose value fact reads *res through `cond`, and reads it again as a call's argument"""
    whole = f"({CELL} || (!(p_s__1 == null)) && {LEAVES})" if antecedent is None else antecedent
    r = read_of(cond)
    return f"""method f_w__0(p_p__0: Ref, p_s__1: Ref) returns (res: Ref)
  ensures ((!{whole}) ==> (acc(res.v_int))) && (({r} == 5) && (len(block_of{r}) == 1))
"""


def guarded(cell, leaves):
    return f"({cell} || ((!(p_s__1 == null)) && {leaves}))"


GUARDED_LEAVES = f"((!(p_s__1 == null)) && {LEAVES})"
ROUTE_OLD = guarded(CELL, LEAVES)
OLDC = contract(ROUTE_OLD[1:-1], ROUTE_OLD)
NEWC = contract(GUARDED_LEAVES[1:-1], ROUTE_OLD)
ROUTES = va.Expect("none", "-", "p_p__0 == res")


class Routing(unittest.TestCase):
    def run_one(self, base, new, expect=ROUTES, new_tests=True):
        return va.compare(base, new, expect, new_tests)

    def test_param_cell(self):
        lines, kinds, problems = self.run_one(OLDC, NEWC)
        self.assertEqual((lines, kinds, problems), (1, {"routing": 1}, []))

    def test_static_cell_after_the_leaves(self):
        old = contract(f"{LEAVES} || {STATIC_CELL}", f"({LEAVES} || {STATIC_CELL})")
        new = contract(LEAVES[1:-1], f"({LEAVES} || {STATIC_CELL})")
        _, kinds, problems = self.run_one(old, new, va.Expect("none", "-", "loc(GB_g__0(), 0) == res"))
        self.assertEqual((kinds, problems), ({"routing": 1}, []))

    def refused(self, new, base=OLDC, expect=ROUTES, new_tests=True):
        self.assertTrue(self.run_one(base, new, expect, new_tests)[2])

    def test_refused_outside_new_tests(self):
        self.refused(NEWC, new_tests=False)

    def test_refused_without_the_fourth_column(self):
        self.refused(NEWC, expect=va.Expect("none", "-"))

    def test_refused_when_another_cell_is_named(self):
        self.refused(NEWC, expect=va.Expect("none", "-", "p_q__2 == res"))

    def test_an_unchanged_file_is_refused(self):
        self.refused(OLDC)

    def test_a_leaf_dropped_instead_is_refused(self):
        self.refused(contract(f"(!(p_s__1 == null)) && ({L0})", ROUTE_OLD))

    def test_one_of_the_two_reads_left_is_refused(self):
        self.refused(NEWC.replace(read_of(GUARDED_LEAVES[1:-1]), read_of(ROUTE_OLD[1:-1]), 1))

    def test_the_cell_dropped_from_the_cover_is_refused(self):
        self.refused(contract(GUARDED_LEAVES[1:-1], GUARDED_LEAVES))

    def test_no_routed_read_in_the_base(self):
        self.refused(NEWC, base=NEWC)

    def test_the_real_pairs_of_the_two_builds(self):
        """il-analyst-a3: the first build against the second, the files of the routing"""
        a, b = S / "il-analyst-a3/vpr-a1new/tests/memory", S / "il-analyst-a3/vpr/tests/memory"
        if not a.exists():
            self.skipTest("il-analyst-a3's trees are gone")
        table = va.read_kinds(S / "lists/va-kinds.txt")
        seen = 0
        for f in sorted(a.rglob("*.vpr")):
            g = b / f.relative_to(a)
            key = va.program("tests/memory/" + f.relative_to(a).as_posix())
            if not table.get(key) or not table[key].route or not g.exists():
                continue
            seen += 1
            lines, kinds, problems = va.compare(f.read_text(), g.read_text(),
                                                va.Expect("none", "-", table[key].route_text), True)
            self.assertEqual(problems, [], f.name)
            self.assertGreater(lines, 0, f.name)
        self.assertEqual(seen, 22)


class Dirs(unittest.TestCase):
    def run_main(self, args):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            status = va.main(args)
        return status, out.getvalue()

    def test_list_and_table(self):
        with tempfile.TemporaryDirectory() as d:
            base, new, kinds, listed = Path(d, "base"), Path(d, "new"), Path(d, "kinds"), Path(d, "list")
            base.mkdir()
            new.mkdir()
            (base / "m.c.c23.vpr").write_text(METHOD)
            (new / "m.c.c23.vpr").write_text(CARRIED)
            args = ["--kinds", str(kinds), "--list", str(listed), "--dirs", str(base), str(new)]
            kinds.write_text(f"m.c\tcarried\t{C}\n")
            listed.write_text("m.c\nq.c\n")
            status, out = self.run_main(args)
            self.assertEqual(status, 1)
            self.assertIn("FAIL unchanged q.c", out)
            listed.write_text("m.c\n")
            self.assertEqual(self.run_main(args)[0], 0)
            kinds.write_text("other.c\tnone\t-\n")
            status, out = self.run_main(args)
            self.assertEqual(status, 1)
            self.assertIn("no entry for m.c", out)

    def test_an_identical_file_of_the_table_is_compared(self):
        with tempfile.TemporaryDirectory() as d:
            base, new, kinds = Path(d, "base"), Path(d, "new"), Path(d, "kinds")
            base.mkdir()
            new.mkdir()
            (base / "m.c.c23.vpr").write_text(METHOD)
            (new / "m.c.c23.vpr").write_text(METHOD)
            kinds.write_text(f"m.c\tcarried\t{C}\n")
            for extra in ([], ["--new-tests"]):
                status, out = self.run_main(extra + ["--kinds", str(kinds), "--dirs", str(base), str(new)])
                self.assertEqual(status, 1, out)

    def test_dirs_need_a_table(self):
        with tempfile.TemporaryDirectory() as d, contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(va.main(["--dirs", d, d]), 2)


if __name__ == "__main__":
    unittest.main()
