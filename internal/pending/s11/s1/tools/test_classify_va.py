#!/usr/bin/env python3
"""Tests of classify_va.py: the good pairs classify, every hand-made bad edit of them is refused.
usage: test_classify_va.py   (reads the planning's spike files and S/base/st, S/a1/st)"""
import contextlib
import io
import re
import sys
import tempfile
import unittest
from pathlib import Path

S = Path(__file__).resolve().parent.parent
W = S.parents[2]
sys.path.insert(0, str(S / "tools"))
import classify_va as cv  # noqa: E402

PLAN = W / "internal/pending/s11/planning"
SPIKE = ["s01_member_local_unit", "s02_callee_result_unit", "s08_member_param_unit", "s14_two_level_unit",
         "s16_array_member_unit", "s18_array_and_member", "s19_either"]


def pair(base, new):
    return base.read_text(), new.read_text()


def spike(name):
    return pair(PLAN / "spike1/out" / f"{name}.vpr", PLAN / "spike2" / f"{name}.new.vpr")


def st(name):
    return pair(S / "base/st" / f"{name}.vpr", S / "a1/st" / f"{name}.vpr")


def st_maps(name):
    return pair(S / "base/st" / f"{name}.vpr.map", S / "a1/st" / f"{name}.vpr.map")


def nth_line(text, pred):
    lines = text.splitlines()
    for k, l in enumerate(lines):
        if pred(l):
            return lines, k
    raise AssertionError("no line for the edit")


def edit(text, pred, fn):
    """replace the first line matching pred by the lines fn gives"""
    lines, k = nth_line(text, pred)
    lines[k:k + 1] = fn(lines[k])
    return "\n".join(lines) + "\n"


class Good(unittest.TestCase):
    def test_spikes(self):
        for n in SPIKE:
            counts, problems = cv.classify(*spike(n))
            self.assertEqual(problems, [], n)
            self.assertGreater(counts[1], 0, n)
            self.assertEqual((counts[2], counts[3], counts[4], counts[5]), (0, 0, 0, 0), n)

    def test_vacuity_twins_of_the_spikes_are_refused(self):
        for n in ("s01_member_local_unit", "s18_array_and_member", "s19_either"):
            base = (PLAN / "spike1/out" / f"{n}.vpr").read_text()
            new = (PLAN / "spike2" / f"{n}.vac.vpr").read_text()
            self.assertNotEqual(cv.classify(base, new)[1], [], n)

    def test_selftest_cases_with_splits_and_arms(self):
        for n, kinds in (("h1c_fill_read_vacuity", (1, 4)), ("h1c_invariant_reads_past", (1, 4)),
                         ("h1c_copy_from_range_param", (1, 3))):
            base, new = st(n)
            counts, problems = cv.classify(base, new, *st_maps(n))
            self.assertEqual(problems, [], n)
            for k in kinds:
                self.assertGreater(counts[k], 0, (n, k))


class Bad(unittest.TestCase):
    """each edit of a good new file must be refused (the unedited pair is in Good)"""

    def refused(self, base, new, base_map=None, new_map=None):
        self.assertNotEqual(cv.classify(base, new, base_map, new_map)[1], [])

    def setUp(self):
        self.base, self.new = spike("s18_array_and_member")
        self.assertEqual(cv.classify(self.base, self.new)[1], [])

    def bad(self, pred, fn):
        out = edit(self.new, pred, fn)
        self.assertNotEqual(out, self.new)
        self.refused(self.base, out)

    def is_cell_invariant(self, l):
        return l.strip().startswith("invariant ") and "(!tk_h1__0)" in l and "acc(v_p__1.v_int, kv_h1__0)" in l

    def test_base_line_dropped(self):
        self.bad(lambda l: l.strip().startswith("invariant ") and "forall" in l, lambda l: [])

    def test_two_lines_swapped(self):
        lines, k = nth_line(self.new, lambda l: l.strip().startswith("invariant ") and "forall" in l)
        lines[k], lines[k + 1] = lines[k + 1], lines[k]
        self.refused(self.base, "\n".join(lines) + "\n")

    def test_tk_missing_in_the_guard(self):
        self.bad(self.is_cell_invariant, lambda l: [l.replace("((v_p__1 != null) && (!tk_h1__0))", "(v_p__1 != null)")])

    def test_tk_positive_in_the_guard(self):
        self.bad(self.is_cell_invariant, lambda l: [l.replace("(!tk_h1__0)", "tk_h1__0")])

    def test_other_tags_tk(self):
        self.bad(self.is_cell_invariant, lambda l: [l.replace("(!tk_h1__0)", "(!tk_h2__0)")])

    def test_extra_conjunct_on_a_non_place_line(self):
        self.bad(lambda l: re.match(r"\s*invariant \(\(-2147483648\) <= v_i__\d+\)", l),
                 lambda l: [l.replace("invariant ", "invariant (v_p__1 != v_r__2) && ")])

    def test_token_bound_changed(self):
        self.bad(lambda l: "< kt_h1__0)" in l, lambda l: [l.replace("< kt_h1__0)", "<= kt_h1__0)")])

    def test_inhale(self):
        self.bad(self.is_cell_invariant, lambda l: ["    inhale acc(v_p__1.v_int)", l])

    def test_changed_constant(self):
        self.bad(lambda l: "v_p__1.v_int) && (v_p__1.v_int <= 2147483647)" in l,
                 lambda l: [l.replace("v_p__1.v_int <= 2147483647", "v_p__1.v_int <= 2147483646")])

    def test_split_naming_no_b(self):
        self.bad(self.is_cell_invariant, lambda l: ["    if (v_n__0 == v_i__3) { }", l])

    def test_invariant_without_the_guard(self):
        self.bad(self.is_cell_invariant, lambda l: [l, "    invariant acc(v_p__1.v_int, kv_h1__0)"])

    def test_acc_at_write(self):
        self.bad(self.is_cell_invariant, lambda l: [l.replace("kv_h1__0", "write")])

    def test_wrong_field(self):
        self.bad(lambda l: l.strip() == "kv_h1__0 := perm(v_p__1.v_int)",
                 lambda l: [l.replace(".v_int", ".v_schar")])

    def test_wrong_variable(self):
        self.bad(lambda l: l.strip() == "kd_h1__0 := perm(v_p__1.d_int)",
                 lambda l: [l.replace("v_p__1", "v_r__2")])

    def test_ghost_of_a_tag_without_tk(self):
        self.bad(lambda l: l.strip() == "var kv_h1__0: Perm", lambda l: [l, "  var kv_h9__0: Perm"])

    def test_back_edge_without_assert_false(self):
        lines, k = nth_line(self.new, lambda l: "if (!(((v_p__1 != null) && (!tk_h1__0)) ==>" in l)
        lines[k + 1] = lines[k + 1].replace("assert false", "assert true")
        self.refused(self.base, "\n".join(lines) + "\n")

    def test_base_line_changed_elsewhere(self):
        self.bad(lambda l: "v_i__4 := v_i__4 + 1" in l, lambda l: [l.replace("+ 1", "+ 2")])

    def test_method_added(self):
        self.refused(self.base, self.new + "method extra()\n{\n}\n")


class BadArms(unittest.TestCase):
    """kinds 3 and 4, on self-test cases"""

    def setUp(self):
        self.base, self.new = st("h1c_fill_read_vacuity")
        self.assertEqual(cv.classify(self.base, self.new)[1], [])

    def refused(self, out):
        self.assertNotEqual(out, self.new)
        self.assertNotEqual(cv.classify(self.base, out)[1], [])

    def arm(self, l):
        return "((!tk_h1__0) && ((loc(block_of(v_p__1), q0) == v_p__1)" in l

    def test_tk_missing_in_an_arm(self):
        self.refused(edit(self.new, self.arm, lambda l: [l.replace("(!tk_h1__0) && ((loc(", "true && ((loc(", 1)]))

    def test_other_tags_tk_in_an_arm(self):
        self.refused(edit(self.new, self.arm, lambda l: [l.replace("(!tk_h1__0) && ((loc(", "(!tk_h1__1) && ((loc(", 1)]))

    def test_arm_reading_another_receiver(self):
        self.refused(edit(self.new, lambda l: "? loc(block_of(v_p__1), q0).v_int" in l and self.arm(l),
                          lambda l: [l.replace("? loc(block_of(v_p__1), q0).v_int", "? v_p__1.v_int", 1)]))

    def test_arm_without_the_amount(self):
        self.refused(edit(self.new, self.arm, lambda l: [l.replace("(kv_h1__0 > none)", "(kv_h1__0 >= none)", 1)]))

    def test_expected_line_moved_wrongly(self):
        self.refused(edit(self.new, lambda l: l.startswith("// expect:"),
                          lambda l: [re.sub(r"L(\d+)$", lambda m: f"L{int(m.group(1)) + 1}", l)]))

    def test_split_naming_another_block(self):
        base, new = st("h1c_copy_from_range_param")
        out = edit(new, lambda l: l.strip() == "if (v_q__3 == v_p__2) { }" and l not in base,
                   lambda l: [l, "  if (v_x__9 == v_y__9) { }"])
        self.assertNotEqual(cv.classify(base, out)[1], [])

    def test_map_row_changed(self):
        bm, nm = st_maps("h1c_fill_read_vacuity")
        out = nm.replace("permission", "lifetime", 1)
        self.assertNotEqual(cv.classify(self.base, self.new, bm, out)[1], [])


class Dirs(unittest.TestCase):
    """--dirs: a base-only file fails unless a rename pairs it"""

    OLD = "tests/memory/negative/pin.c"
    NEW = "tests/memory/pin.c"

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.base, self.new = Path(self.tmp.name) / "base", Path(self.tmp.name) / "new"
        base, new = st("h1c_copy_from_range_param")
        bm, nm = st_maps("h1c_copy_from_range_param")
        # the self-test's maps name `t.c`: here the base's names the test's old path, the new one its new path
        self.files = {self.base / f"{self.OLD}.c23.vpr": base, self.base / f"{self.OLD}.c23.vpr.map":
                      bm.replace("t.c", self.OLD), self.new / f"{self.NEW}.c23.vpr": new,
                      self.new / f"{self.NEW}.c23.vpr.map": nm.replace("t.c", self.NEW)}
        for f, text in self.files.items():
            f.parent.mkdir(parents=True, exist_ok=True)
            f.write_text(text)

    def tearDown(self):
        self.tmp.cleanup()

    def run_dirs(self, *extra):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            code = cv.main([*extra, "--dirs", str(self.base), str(self.new)])
        return code, out.getvalue()

    def test_base_only_file_fails(self):
        code, out = self.run_dirs()
        self.assertEqual(code, 1, out)
        self.assertIn("only in the base", out)
        self.assertIn(f"new  {self.NEW}.c23.vpr", out)

    def test_rename_classifies_the_pair(self):
        code, out = self.run_dirs("--rename", f"{self.OLD}={self.NEW}")
        self.assertEqual(code, 0, out)
        self.assertIn("1 file(s) of 1 program(s) compared, 0 failing, 0 only new", out)

    def test_rename_does_not_excuse_a_changed_source_line(self):
        f = self.new / f"{self.NEW}.c23.vpr.map"
        rows = f.read_text().split("\n")
        cells = rows[0].split("\t")
        cells[4] = str(int(cells[4]) + 1)
        rows[0] = "\t".join(cells)
        f.write_text("\n".join(rows))
        code, out = self.run_dirs("--rename", f"{self.OLD}={self.NEW}")
        self.assertEqual(code, 1, out)

    def test_rename_to_a_missing_file_fails(self):
        code, out = self.run_dirs("--rename", f"{self.OLD}=tests/memory/other.c")
        self.assertEqual(code, 1, out)

    def test_rename_of_nothing_fails(self):
        code, out = self.run_dirs("--rename", f"{self.OLD}={self.NEW}", "--rename", "tests/x.c=tests/y.c")
        self.assertEqual(code, 1, out)


if __name__ == "__main__":
    unittest.main()
