#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for scripts/lint_mutate.py: stub lints stand in for the real one, so that the battery fails here if
a class stops generating its mutants, if a mutant is not what its class says, if the map is not kept consistent,
or if the verdicts (a clean mutant, a regression against the previous lint, a clean mutant of an expected class)
are not reported and do not change the exit status.  The three stubs are the controls the method asks for: one
accepts everything (every mutant is clean), one accepts only the unmutated text (no mutant is clean), one judges
everything but the witness comment (every witness mutant is clean: a lint that ignores the witness)."""

import contextlib
import io
import re
import collections
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import lint_mutate as lm  # noqa: E402
import lint_viper  # noqa: E402

TEXT = """// prelude
method alloc_struct_0_Q() returns (r: Ref)
  ensures len(member(r, 1)) == 2
  ensures forall j: Int :: { loc(member(r, 1), j) } ((0 <= j) && (j < 2)) ==> acc(loc(member(r, 1), j).v_int)
  decreases _

method alloc_struct_1_R() returns (r: Ref)
  ensures len(member(r, 1)) == 5
  ensures forall j: Int :: { loc(member(r, 1), j) } ((0 <= j) && (j < 5)) ==> acc(loc(member(r, 1), j).v_int)
  decreases _

method program_start() // cerastes:struct-types GB_gq__0=struct_0_Q GB_gr__1=struct_1_R
  ensures ((len(GB_gq__0()) == 2) && (len(GB_gr__1()) == 1)) && (lvloc(GB_gq__0()) == loc(GB_gq__0(), (-2)))
  ensures forall k: Int :: { loc(GB_gq__0(), k) } ((0 <= k) && (k < 2)) ==> (len(member(loc(GB_gq__0(), k), 1)) == 2)
  ensures forall k: Int :: { loc(GB_gr__1(), k) } ((0 <= k) && (k < 1)) ==> ((len(member(loc(GB_gr__1(), k), 1)) == 5) && (len(member(loc(GB_gr__1(), k), 0)) == 1))
  decreases _

method f_main__0(p: Ref) returns (res: Int) // cerastes:struct-types p=struct_0_Q
  requires p != null
  ensures res == 0
{
  res := 0
}
"""
# the map names the line numbers of the rows (the lint reads it to know which lines are checks)
MAP = "".join(f"{n}\tnot.wellformed\tinternal\tx.c\t1\t1\tm{n}\n" for n in (3, 4, 8, 9, 13, 14, 15, 19, 20))


def stub(body: str) -> str:
    return "def lint_vpr(text, map_text, name, map_name):\n" + "".join(f"    {line}\n" for line in body.split("\n"))


ACCEPT = stub("return []")
# refuses every text but the original (a single line says whether the text is the original: the stub embeds it)
STRICT = stub("return [] if text == ORIGINAL else [f'{name}:1: changed']")
# judges like STRICT but never reads a `cerastes:struct-types` comment: the witness mutants differ only there
IGNORES_WITNESS = '''
import re


def _strip(t):
    return re.sub(r"[ \\t]*(//[ \\t]*)?cerastes:struct-types[^\\n]*", "", t)


def lint_vpr(text, map_text, name, map_name):
    return [] if _strip(text) == _strip(ORIGINAL) else [f"{name}:1: changed"]
'''


def write_lint(root: Path, name: str, source: str) -> Path:
    d = root / name
    d.mkdir()
    (d / "lint_viper.py").write_text(f"ORIGINAL = {TEXT!r}\n" + source)
    return d


class Base(unittest.TestCase):
    def setUp(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.root = Path(self._tmp.name)
        self.addCleanup(self._tmp.cleanup)
        self.corpus = self.root / "corpus"
        self.corpus.mkdir()
        (self.corpus / "t.vpr").write_text(TEXT)
        (self.corpus / "t.vpr.map").write_text(MAP)
        self.accept = write_lint(self.root, "accept", ACCEPT)
        self.strict = write_lint(self.root, "strict", STRICT)
        self.blind = write_lint(self.root, "blind", IGNORES_WITNESS)
        self.lines = TEXT.split("\n")

    def tool(self, *argv):
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            rc = lm.run([*argv])
        return rc, out.getvalue()

    def counts(self, classes, scope="trusted"):
        muts = lm.generate(self.lines, frozenset(classes), scope)
        return {c: sum(1 for m in muts if m.cls == c) for c in classes}


class GenerationTests(Base):
    def test_the_methods_are_found_with_their_rows_and_bodies(self):
        meths = {m.name: m for m in lm.methods_of(self.lines)}
        self.assertEqual(list(meths), ["alloc_struct_0_Q", "alloc_struct_1_R", "program_start", "f_main__0"])
        self.assertEqual(meths["program_start"].rows, [13, 14, 15])
        self.assertEqual(len(meths["program_start"].rows), 3)
        self.assertFalse(meths["program_start"].has_body)
        self.assertTrue(meths["f_main__0"].has_body)
        self.assertEqual(lm.struct_types(self.lines), ["struct_0_Q", "struct_1_R"])

    def test_a_tag_line_between_the_head_and_the_clauses_hides_no_row(self):
        # program_start of an owning global: `// cerastes:owning-global ...` stands right after the head
        lines = ["method program_start() // cerastes:struct-types GB_g__0=struct_0_Q", "  // cerastes:owning-global GB_g__0", "  ensures a", "  ensures b", "  decreases _", ""]
        meths = lm.methods_of(lines)
        self.assertEqual([(m.name, m.rows) for m in meths], [("program_start", [3, 4])])
        self.assertEqual(lm.row_coverage(lines), (2, 2))
        self.assertEqual(lm.row_coverage(["method x()", "  requires a", "garbage", "  ensures b"]), (2, 1))

    def test_the_run_reports_rows_present_against_rows_attributed(self):
        rc, out = self.tool("--new", str(self.accept), "--classes", "row-dropped", str(self.corpus))
        self.assertIn("rows present 9, attributed to a method 9", out)
        (self.corpus / "t.vpr").write_text(TEXT.replace("method f_main__0", "xmethod f_main__0"))
        rc, out = self.tool("--new", str(self.accept), "--classes", "row-dropped", str(self.corpus))
        self.assertIn("ROWS NOT READ", out)

    def test_the_row_classes_cover_exactly_the_rows_in_scope(self):
        c = self.counts(["ensures-false", "row-dropped", "row-doubled"])
        # trusted: 2 + 2 + 3 rows (all `ensures`); the verified method's two rows are out of scope
        self.assertEqual(c, {"ensures-false": 7, "row-dropped": 7, "row-doubled": 7})
        c = self.counts(["ensures-false", "row-dropped", "row-doubled"], "contracts")
        self.assertEqual(c, {"ensures-false": 8, "row-dropped": 9, "row-doubled": 9})

    def test_ensures_false_replaces_the_row_and_nothing_else(self):
        for m in lm.generate(self.lines, frozenset({"ensures-false"}), "trusted"):
            text, _ = lm.apply(self.lines, MAP, m)
            changed = [i for i, (a, b) in enumerate(zip(self.lines, text.split("\n")), start=1) if a != b]
            self.assertEqual(changed, [m.line])
            self.assertEqual(text.split("\n")[m.line - 1], "  ensures false")

    def test_a_dropped_row_keeps_the_numbering_and_loses_its_map_entries(self):
        m = next(x for x in lm.generate(self.lines, frozenset({"row-dropped"}), "trusted") if x.line == 14)
        text, mp = lm.apply(self.lines, MAP, m)
        self.assertEqual(len(text.split("\n")), len(self.lines))
        self.assertEqual(text.split("\n")[13], lm.DROPPED)
        self.assertNotIn("\n14\t", "\n" + mp)
        self.assertIn("\n15\t", "\n" + mp)

    def test_a_doubled_row_shifts_the_later_lines_and_the_map_and_gives_the_copy_the_entries(self):
        m = next(x for x in lm.generate(self.lines, frozenset({"row-doubled"}), "trusted") if x.line == 14)
        text, mp = lm.apply(self.lines, MAP, m)
        new = text.split("\n")
        self.assertEqual(len(new), len(self.lines) + 1)
        self.assertEqual(new[13], new[14])
        self.assertEqual(new[15], self.lines[14])
        entries = {int(e.split("\t")[0]) for e in mp.split("\n") if e.strip()}
        self.assertEqual(entries, {3, 4, 8, 9, 13, 14, 15, 16, 20, 21})
        self.assertEqual(mp.count("m14"), 2)

    def test_count_restated_changes_every_count_of_one_receivers_rows_to_another_declared_count(self):
        muts = lm.generate(self.lines, frozenset({"count-restated"}), "trusted")
        # the allocations are not mutated; program_start has two receivers (the two globals) and the rest has none
        self.assertTrue(muts)
        self.assertTrue(all(m.desc.startswith("program_start") for m in muts))
        gq = [m for m in muts if "[GB_gq__0]" in m.desc and "counts 2 restated as 5" in m.desc]
        self.assertEqual(len(gq), 1)
        text, _ = lm.apply(self.lines, MAP, gq[0])
        new = text.split("\n")
        self.assertIn("(k < 5)", new[13])
        self.assertIn("== 5)", new[13])
        self.assertIn("len(GB_gq__0()) == 5", new[12])
        # the other global's rows are untouched
        self.assertEqual(new[14], self.lines[14])

    def test_a_length_is_the_equality_of_its_own_parenthesis_not_a_later_one(self):
        # `len(` ... `offset_of(p) == 0`: the lazy span of an earlier regex read the offset's 0 as the length's count (78 loaded-restated mutants of the first battery were offsets)
        row = "(len(member(loc(member(p, 0), 0).v_ptr_struct_0_SA, 1)) != 4) && (offset_of(loc(member(p, 0), 0).v_ptr_struct_0_SA) == 0) && (len(member(q, 1)) == 3)"
        self.assertEqual([v for _s, _e, v in lm.count_positions(row)], [3])
        self.assertEqual([v for _s, _e, v in lm.count_positions("len(member(a, 1)) == 12 && len(x) == 7")], [12, 7])
        self.assertEqual([v for _s, _e, v in lm.count_positions("xlen(a) == 5 && offset_of(a) == 4")], [])

    def test_count_positions_read_bounds_and_lengths_only(self):
        spans = lm.count_positions("ensures ((0 <= k) && (k < 7)) ==> (len(member(r, 1)) == 3) && (x == 9)")
        self.assertEqual([v for _s, _e, v in spans], [7, 3])

    def test_the_regroupings_are_the_three_the_audit_used(self):
        row = "forall k: Int :: { loc(B, k) } ((0 <= k) && (k < 2)) ==> ((P) && (Q))"
        out = dict(lm.regroupings(row))
        self.assertEqual(out["R1"], "forall k: Int :: { loc(B, k) } (0 <= k) && ((k < 2) ==> ((P) && (Q)))")
        self.assertEqual(out["R3"], "forall k: Int :: { loc(B, k) } (((0 <= k) && (k < 2)) ==> (P)) && (Q)")
        self.assertEqual(dict(lm.regroupings("((A) && (B)) && (C)"))["R4"], "(A) && ((B) && (C))")
        self.assertEqual(lm.regroupings("A"), [])

    def test_regrouping_mutants_are_generated_and_the_equivalent_one_is_a_control(self):
        c = self.counts(["clause-regrouped", "clause-regrouped-equiv"])
        self.assertGreaterEqual(c["clause-regrouped"], 4)
        self.assertIn("clause-regrouped-equiv", lm.CONTROLS)


class WitnessClassTests(Base):
    def test_the_witness_comment_is_read_and_rebuilt(self):
        before, entries, after = lm.witness_of(self.lines[11])
        self.assertEqual(entries, ["GB_gq__0=struct_0_Q", "GB_gr__1=struct_1_R"])
        self.assertEqual(lm.rebuild(before, entries, after), self.lines[11])
        self.assertEqual(lm.rebuild(before, [], after), "method program_start()")
        self.assertIsNone(lm.witness_of("method alloc_struct_0_Q() returns (r: Ref)"))

    def test_each_witness_class_changes_only_the_head_line_as_it_says(self):
        classes = ["witness-entry-renamed", "witness-type-bogus", "witness-ref-bogus", "witness-entry-dropped", "witness-entry-doubled", "witness-comment-dropped"]
        muts = lm.generate(self.lines, frozenset(classes), "trusted")
        by = {c: [m for m in muts if m.cls == c] for c in classes}
        # program_start holds two entries, f_main__0 one (its mutants: a one-entry comment is dropped whole, never entry by entry)
        self.assertEqual({c: len(v) for c, v in by.items()},
                         {"witness-entry-renamed": 3, "witness-type-bogus": 3, "witness-ref-bogus": 3, "witness-entry-dropped": 2,
                          "witness-entry-doubled": 3, "witness-comment-dropped": 2})
        for m in muts:
            text, mp = lm.apply(self.lines, MAP, m)
            self.assertEqual(mp, MAP)
            changed = [i for i, (a, b) in enumerate(zip(self.lines, text.split("\n")), start=1) if a != b]
            self.assertEqual(len(changed), 1)
            self.assertIn(changed[0], (12, 18))
        renamed = [m for m in by["witness-entry-renamed"] if "`p` renamed" in m.desc][0]
        self.assertEqual(lm.apply(self.lines, MAP, renamed)[0].split("\n")[17], "method f_main__0(p: Ref) returns (res: Int) // cerastes:struct-types p=struct_1_R")
        dropped = [m for m in by["witness-entry-dropped"] if "GB_gq__0" in m.desc][0]
        self.assertEqual(lm.apply(self.lines, MAP, dropped)[0].split("\n")[11], "method program_start() // cerastes:struct-types GB_gr__1=struct_1_R")
        whole = [m for m in by["witness-comment-dropped"] if m.line == 18][0]
        self.assertEqual(lm.apply(self.lines, MAP, whole)[0].split("\n")[17], "method f_main__0(p: Ref) returns (res: Int)")

    def test_a_file_without_a_witness_has_no_witness_mutants(self):
        lines = [x.split(" // cerastes:struct-types")[0] for x in self.lines]
        self.assertEqual(sum(self.counts_for(lines, ["witness-comment-dropped", "witness-entry-renamed"]).values()), 0)

    def counts_for(self, lines, classes):
        muts = lm.generate(lines, frozenset(classes), "trusted")
        return {c: sum(1 for m in muts if m.cls == c) for c in classes}


class VerdictTests(Base):
    def test_an_accept_all_lint_leaves_every_mutant_clean(self):
        rc, out = self.tool("--new", str(self.accept), "--expect-refused", "ensures-false", str(self.corpus))
        self.assertEqual(rc, 1, out)
        row = [x for x in out.splitlines() if x.startswith("ensures-false")][0].split()
        self.assertEqual(row[1], row[2])  # mutants == clean(new)
        self.assertIn("CLEAN mutant of an expected class", out)

    def test_a_lint_that_accepts_only_the_original_leaves_no_mutant_clean(self):
        rc, out = self.tool("--new", str(self.strict), "--expect-refused", ",".join(lm.CLASSES), str(self.corpus))
        self.assertEqual(rc, 0, out)
        for line in out.splitlines():
            parts = line.split()
            if parts and parts[0] in lm.CLASSES:
                self.assertEqual(parts[2], "0", line)
        self.assertIn("regressions 0, clean mutants of expected classes 0", out)

    def test_a_regression_against_the_previous_lint_fails_the_run(self):
        rc, out = self.tool("--new", str(self.accept), "--base", str(self.strict), str(self.corpus))
        self.assertEqual(rc, 1, out)
        self.assertIn("REGRESSION (clean under NEW, refused under BASE)", out)
        total = [x for x in out.splitlines() if x.startswith("lint_mutate: regressions")][0]
        self.assertNotIn("regressions 0", total)

    def test_the_same_lint_twice_is_no_regression(self):
        rc, out = self.tool("--new", str(self.strict), "--base", str(self.strict), str(self.corpus))
        self.assertEqual(rc, 0, out)

    def test_the_control_class_is_never_a_regression_or_an_expected_failure(self):
        rc, out = self.tool("--new", str(self.accept), "--base", str(self.strict), "--classes", "clause-regrouped-equiv",
                            "--expect-refused", "clause-regrouped-equiv", str(self.corpus))
        self.assertEqual(rc, 0, out)
        self.assertIn("(control)", out)

    def test_a_regression_is_not_counted_on_a_file_the_base_lint_refuses_unmutated(self):
        # the NEW lint accepts a file the BASE lint refuses (the newly clean file of a rule): its mutants are not regressions, but an expected class must still be refused
        other = self.root / "other"
        other.mkdir()
        (other / "t.vpr").write_text(TEXT + "// changed\n")
        (other / "t.vpr.map").write_text(MAP)
        rc, out = self.tool("--new", str(self.accept), "--base", str(self.strict), str(other))
        self.assertEqual(rc, 0, out)
        rc, out = self.tool("--new", str(self.accept), "--base", str(self.strict), "--expect-refused", "row-dropped", str(other))
        self.assertEqual(rc, 1, out)

    def test_a_lint_that_ignores_the_witness_fails_the_witness_classes_and_only_those(self):
        witness = ["witness-entry-renamed", "witness-type-bogus", "witness-ref-bogus", "witness-entry-dropped", "witness-entry-doubled", "witness-comment-dropped"]
        rc, out = self.tool("--new", str(self.blind), "--expect-refused", ",".join(witness), str(self.corpus))
        self.assertEqual(rc, 1, out)
        for cls in witness:
            row = [x for x in out.splitlines() if x.startswith(cls + " ")][0].split()
            self.assertEqual(row[1], row[2], cls)  # every mutant of the class is clean
        rc, out = self.tool("--new", str(self.blind), "--expect-refused", "row-dropped,ensures-false,row-doubled,count-restated", str(self.corpus))
        self.assertEqual(rc, 0, out)

    def test_an_unclean_file_is_not_mutated(self):
        other = self.root / "unclean"
        other.mkdir()
        (other / "t.vpr").write_text(TEXT + "// changed\n")
        rc, out = self.tool("--new", str(self.strict), str(other))
        self.assertEqual(rc, 0, out)
        self.assertIn("0 clean under the NEW lint", out)

    def test_the_cap_samples_deterministically_and_the_jobs_change_nothing_else(self):
        # two files, so that --jobs 2 really runs a pool
        (self.corpus / "u.vpr").write_text(TEXT)
        (self.corpus / "u.vpr.map").write_text(MAP)
        rc1, out1 = self.tool("--new", str(self.accept), "--max-per-class", "2", "--seed", "7", "--jobs", "1", str(self.corpus))
        rc2, out2 = self.tool("--new", str(self.accept), "--max-per-class", "2", "--seed", "7", "--jobs", "2", str(self.corpus))
        self.assertEqual((rc1, out1), (rc2, out2))
        for line in out1.splitlines():
            parts = line.split()
            if parts and parts[0] in lm.CLASSES:
                self.assertLessEqual(int(parts[1]), 4, line)  # two files, at most 2 mutants per class in each

    def test_a_class_asked_for_by_name_that_ran_no_mutant_fails_the_run(self):
        # `row-dropped` has mutants in this text and `cm-row-temp` none: the count of each is printed and the second is a failure, not an empty table
        rc, out = self.tool("--new", str(self.strict), "--classes", "row-dropped,cm-row-temp", str(self.corpus))
        self.assertEqual(rc, 1, out)
        self.assertIn("cm-row-temp=0", out)
        self.assertRegex(out, r"row-dropped=[1-9]")
        self.assertIn("NO MUTANT RAN of cm-row-temp", out)
        rc, out = self.tool("--new", str(self.strict), "--classes", "row-dropped", str(self.corpus))
        self.assertEqual(rc, 0, out)
        self.assertNotIn("NO MUTANT RAN", out)

    def test_an_empty_list_and_an_expected_class_that_is_not_asked_for_are_refused(self):
        err = io.StringIO()
        for argv in (["--classes", ""], ["--classes", ","], ["--classes", "row-dropped", "--expect-refused", "ensures-false"]):
            with self.subTest(argv), contextlib.redirect_stderr(err):
                self.assertEqual(lm.run(["--new", str(self.strict), *argv, str(self.corpus)]), 2)
        self.assertIn("names no class", err.getvalue())
        self.assertIn("ensures-false", err.getvalue())

    def test_by_kind_prints_a_row_per_class_and_method_kind(self):
        rc, out = self.tool("--new", str(self.accept), "--classes", "row-dropped", "--by-kind", str(self.corpus))
        rows = {tuple(x.split()[:2]): x.split()[2:] for x in out.splitlines() if x.startswith("row-dropped") and len(x.split()) == 4}
        self.assertEqual(rows[("row-dropped", "program_start")], ["3", "3"])
        self.assertEqual(rows[("row-dropped", "alloc_struct_")], ["4", "4"])
        self.assertEqual(lm.kind_of("alloc_arr_struct_0_Q"), "alloc_arr_struct")
        self.assertEqual(lm.kind_of("copy_arr_int"), "copy_arr_")
        self.assertEqual(lm.kind_of("zzz"), "other")

    def test_out_lists_the_clean_mutants(self):
        out_file = self.root / "clean.tsv"
        self.tool("--new", str(self.accept), "--classes", "ensures-false", "--out", str(out_file), str(self.corpus))
        rows = out_file.read_text().splitlines()
        self.assertEqual(len(rows), 7)
        self.assertTrue(all(r.startswith("CLEAN\tensures-false\t") for r in rows))

    def test_unknown_classes_and_missing_lints_are_usage_errors(self):
        err = io.StringIO()
        with contextlib.redirect_stderr(err):
            self.assertEqual(lm.run(["--new", str(self.accept), "--classes", "nonsense", str(self.corpus)]), 2)
            self.assertEqual(lm.run(["--new", str(self.root / "nope"), str(self.corpus)]), 2)



# the corpus of the question-433 classes: a method with a row that loads a pointer, a row that names a ghost `hv_` formal, a row of the same method that does neither, a permission row whose
# cell argument names the pointer field (not a load), and heads without a witness (a declaration over `Ref` formals; a trusted allocation, which should carry none)
LOADED_TEXT = """method alloc_struct_0_Q() returns (r: Ref)
  ensures len(member(r, 1)) == 2
  decreases _

method alloc_struct_1_R() returns (r: Ref)
  ensures len(member(r, 1)) == 5
  decreases _

method f_load__0(p: Ref, q: Ref) // cerastes:struct-types p=struct_0_Q
  requires len(member(loc(member(p, 0), 0).v_ptr_struct_1_R, 1)) == 2
  requires (hv_a != null) ==> (len(member(hv_a, 1)) == 2)
  requires len(member(p, 1)) == 2
  requires acc(loc(member(loc(member(p, 0), 0).v_ptr_struct_1_R, 1), 0).v_int) && ((0 <= 0) && (0 < 2))
  decreases _
"""
LOADED_MAP = "".join(f"{n}\tnot.wellformed\tinternal\tx.c\t1\t1\tm{n}\n" for n in (2, 6, 10, 11, 12, 13))


class QuestionFourThirtyThreeTests(unittest.TestCase):
    """The classes of Part W's lint round: `loaded-restated` (question 433) restates ONE row that loads a pointer or names an `hv_` formal at another declared count, and the two witness-head classes add a
    witness to a head that should have none (an allocation) or to a formal the lowering writes no entry for."""

    def setUp(self):
        self.lines = LOADED_TEXT.split("\n")

    def muts(self, cls):
        return [m for m in lm.generate(self.lines, frozenset({cls}), "contracts") if m.cls == cls]

    def test_loaded_restated_takes_the_rows_that_load_a_pointer_or_name_an_hv_formal_one_row_at_a_time(self):
        muts = self.muts("loaded-restated")
        # rows 10 and 11, counts 2 -> 5 (the unit's counts are 2 and 5); the plain row (12) and the `acc(...)` row (13, whose pointer field is a cell argument) are not loads
        self.assertEqual(sorted((m.line, tuple(m.edits)) for m in muts), [(10, (10,)), (11, (11,))])
        for m in muts:
            text, mp = lm.apply(self.lines, LOADED_MAP, m)
            self.assertEqual(mp, LOADED_MAP)
            changed = [i for i, (a, b) in enumerate(zip(self.lines, text.split("\n")), start=1) if a != b]
            self.assertEqual(changed, [m.line])
            self.assertIn("== 5", text.split("\n")[m.line - 1])
            self.assertNotIn("== 2", text.split("\n")[m.line - 1])

    def test_loads_pointer_reads_the_field_outside_a_permission_and_the_ghost_formal(self):
        self.assertTrue(lm.loads_pointer("requires len(member(loc(member(p, 0), 0).v_ptr_struct_1_R, 1)) == 2"))
        self.assertTrue(lm.loads_pointer("requires hv_a != null"))
        self.assertFalse(lm.loads_pointer("requires acc(loc(member(p, 0), 0).v_ptr_struct_1_R)"))
        self.assertFalse(lm.loads_pointer("requires acc(loc(member(p, 0), 0).v_ptr_struct_1_R) && len(member(p, 1)) == 2"))
        self.assertTrue(lm.loads_pointer("requires acc(loc(member(p, 0), 0).v_ptr_struct_1_R) && len(member(loc(member(p, 0), 0).v_ptr_struct_1_R, 1)) == 2"))
        self.assertFalse(lm.loads_pointer("requires len(member(p, 1)) == 2 // hv_a in a comment"))
        self.assertFalse(lm.loads_pointer("requires len(member(xhv_a, 1)) == 2"))

    def test_the_head_class_adds_an_entry_to_a_head_that_should_have_none(self):
        muts = self.muts("witness-added-head")
        # the two allocations' result `r`, each given both types
        self.assertEqual(sorted((m.line, m.desc.split("given ")[1]) for m in muts), [(1, "struct_0_Q"), (1, "struct_1_R"), (5, "struct_0_Q"), (5, "struct_1_R")])
        text, _ = lm.apply(self.lines, LOADED_MAP, muts[0])
        self.assertEqual(text.split("\n")[muts[0].line - 1], f"method alloc_struct_{'0_Q' if muts[0].line == 1 else '1_R'}() returns (r: Ref) // cerastes:struct-types r={muts[0].desc.split('given ')[1]}")

    def test_the_formal_class_adds_an_entry_for_a_formal_that_has_none_on_a_c_built_head(self):
        muts = self.muts("witness-added-formal")
        # `q` has no entry (`p` has one): both types
        self.assertEqual(sorted((m.line, m.desc.split("given ")[1]) for m in muts), [(9, "struct_0_Q"), (9, "struct_1_R")])
        text, _ = lm.apply(self.lines, LOADED_MAP, muts[0])
        self.assertTrue(text.split("\n")[8].endswith("// cerastes:struct-types p=struct_0_Q q=" + muts[0].desc.split("given ")[1]), text.split("\n")[8])

    def test_program_starts_globals_are_the_roots_of_the_formal_class(self):
        lines = ["method alloc_struct_0_Q() returns (r: Ref)", "  decreases _", "", "  unique function GB_gq__0(): Block", "  unique function GB_gi__1(): Block", "",
                 "method program_start()", "  ensures true"]
        muts = [m for m in lm.generate(lines, frozenset({"witness-added-formal"}), "trusted")]
        self.assertEqual(sorted(m.desc.split("the head ")[1] for m in muts), ["has no entry for `GB_gi__1`, given struct_0_Q", "has no entry for `GB_gq__0`, given struct_0_Q"])
        self.assertTrue(all(m.edits[7] == "method program_start() // cerastes:struct-types " + ("GB_gq__0" if "gq" in m.desc else "GB_gi__1") + "=struct_0_Q" for m in muts))

    def test_a_lint_that_ignores_the_witness_fails_the_head_class_and_a_strict_one_passes(self):
        root = Path(tempfile.mkdtemp())
        self.addCleanup(lambda: __import__("shutil").rmtree(root, ignore_errors=True))
        corpus = root / "c"
        corpus.mkdir()
        (corpus / "t.vpr").write_text(LOADED_TEXT)
        (corpus / "t.vpr.map").write_text(LOADED_MAP)
        accept, strict, blind = (write_text_lint(root, n, LOADED_TEXT, src) for n, src in (("accept", ACCEPT), ("strict", STRICT), ("blind", IGNORES_WITNESS)))
        out = io.StringIO()
        with contextlib.redirect_stdout(out):
            self.assertEqual(lm.run(["--new", str(blind), "--scope", "contracts", "--classes", "witness-added-head", "--expect-refused", "witness-added-head", str(corpus)]), 1)
            self.assertEqual(lm.run(["--new", str(strict), "--scope", "contracts", "--classes", "witness-added-head,loaded-restated", "--expect-refused", "witness-added-head,loaded-restated", str(corpus)]), 0)
            self.assertEqual(lm.run(["--new", str(accept), "--base", str(strict), "--scope", "contracts", "--classes", "loaded-restated", str(corpus)]), 1)
        self.assertIn("REGRESSION", out.getvalue())


class FqClassTests(unittest.TestCase):
    """Record 0082 item 11's classes (M4.5e3): a user quantifier's reads, triggers, ghosts and literals, mutated in REAL emitted text (scripts/testdata/part_c, part_q and fq).  Each class generates
    mutants and the real lint refuses every one (weaken a rule of the lint and the second test fails)."""

    DATA = Path(__file__).resolve().parent / "testdata"
    FILES = ("part_c/fq_two_bases.vpr", "part_c/fq_neighbours.vpr", "part_q/neg_same_helper.vpr", "fq/forall_max_index.vpr", "fq/forall_invariant_unframed_read.vpr",
             "fq/leaf_cell.vpr", "fq/leaf_cross.vpr", "fq/leaf_call.vpr", "fq/leaf_alias.vpr", "fq/leaf_tie.vpr", "fq/leaf_pointer.vpr", "fq/leaf_keep.vpr", "fq/leaf_sites.vpr", "fq/leaf_offset.vpr",
             # Part F1b: the rows of loops and `check`s
             "fq/leaf_loop_fill.vpr", "fq/leaf_loop_local.vpr", "fq/leaf_loop_global.vpr", "fq/leaf_loop_arrow.vpr", "fq/leaf_loop_places.vpr", "fq/leaf_loop_types.vpr", "fq/leaf_loop_pairs.vpr",
             "fq/leaf_loop_nested.vpr", "fq/leaf_loop_guard.vpr", "fq/leaf_loop_unheld.vpr", "fq/leaf_loop_noatom.vpr", "fq/leaf_loop_noatom_guard.vpr", "fq/leaf_loop_cell.vpr", "fq/leaf_loop_sites.vpr", "fq/leaf_check_writes.vpr", "fq/leaf_check_alias.vpr", "fq/leaf_check_heap.vpr", "fq/leaf_check_global.vpr",
             "fq/leaf_check_two_reads.vpr", "fq/leaf_loop_two_clauses.vpr", "fq/leaf_loop_two_places.vpr", "fq/leaf_loop_held_sibling.vpr", "fq/leaf_loop_two_arrays.vpr", "fq/leaf_loop_one_cell.vpr", "fq/leaf_loop_unheld_clauses.vpr",
             # Part A2: the reads under `old` in a loop invariant
             "fq/leaf_old_keep.vpr", "fq/leaf_old_bool.vpr", "fq/leaf_old_offset.vpr", "fq/leaf_old_types.vpr", "fq/leaf_old_guard.vpr", "fq/leaf_old_only.vpr", "fq/leaf_old_two.vpr", "fq/leaf_old_mixed.vpr",
             # Part F3: a global array as the argument
             "fq/block_contract.vpr", "fq/block_two.vpr", "fq/block_struct.vpr", "fq/block_formal.vpr", "fq/block_app.vpr", "fq/block_keep.vpr", "fq/block_struct_two.vpr", "fq/block_app_quantified.vpr",
             # Part F2: a member array as the argument
             "fq/member_two.vpr", "fq/member_keep.vpr", "fq/member_loop.vpr", "fq/member_check.vpr", "fq/member_app_quantified.vpr", "fq/member_global.vpr", "fq/member_nested.vpr")
    # record 0086 item 8 (S19): claims under guards and arms, for the classes of a quantifier's position (`fq-pos-*`)
    POSITION_FILES = ("quant_positions/inv_arms.vpr", "quant_positions/inv_and_under_or.vpr", "quant_positions/inv_member_arm.vpr", "quant_positions/inv_heap_guard.vpr",
                      "quant_positions/check_arms.vpr", "quant_positions/check_member_or.vpr", "quant_positions/check_heap_guard.vpr", "quant_positions/check_pure_guard.vpr")
    # record 0082 items 8 and 11 (Part A1): a count read from memory.  Its classes (`fq-arg-*`) are asked of these files alone: a member count's row that another row of the run repeats, and a
    # leaf table that a binder-free read of a `check` does not need, are no fault that the older classes can ask of them
    ARG_FILES = ("fq/arg_global.vpr", "fq/arg_check.vpr", "fq/arg_check_global.vpr", "fq/arg_loop.vpr", "fq/arg_guard.vpr",
                 # Audit CL's holes: an assignment before a check's rows, two checks around one and a call, a count read by a loop's first clause, chains of a pointer's and a global's count
                 "fq/arg_stale.vpr", "fq/arg_two_checks.vpr", "fq/arg_call.vpr", "fq/arg_loop_first.vpr", "fq/arg_loop_first_local.vpr", "fq/arg_loop_arm.vpr", "fq/arg_loop_global.vpr",
                 "fq/arg_loop_own_member.vpr")

    def read(self, name):
        path = self.DATA / name
        map_path = Path(str(path) + ".map")
        return path.read_text(), map_path.read_text() if map_path.exists() else None

    def fresh(self, name, classes):
        """(mutant, the problems the lint gives the mutant and not the file) for each mutant of `classes` of the file."""
        text, map_text = self.read(name)
        lines = text.split("\n")

        def problems(t, m):
            return collections.Counter(lint_viper.lint_vpr(t, m, "t.vpr", None if m is None else "t.vpr.map"))

        base = problems(text, map_text)
        out = []
        for mut in lm.generate(lines, frozenset(classes), "contracts", map_text):
            new, new_map = lm.apply(lines, map_text, mut)
            out.append((mut, problems(new, new_map) - base))
        return out

    def test_the_classes_are_the_sixty_five_of_record_0082_and_seven_of_record_0086(self):
        self.assertEqual(sorted(lm.FQ_CLASSES), sorted(["fq-read-root", "fq-read-slot", "fq-read-member-index", "fq-read-leaf", "fq-read-crossed", "fq-read-field", "fq-free-receiver",
                                                        "fq-wf-slot-root", "fq-ghost-suffix", "fq-ghost-root", "fq-trigger-root", "fq-false-guard", "fq-false-prior", "fq-true-consequent",
                                                        "fq-false-consequent", "fq-false-condition", "fq-cover-moved", "fq-leaf-read", "fq-leaf-trigger", "fq-leaf-binder-member",
                                                        "fq-leaf-field", "fq-leaf-set-dropped", "fq-leaf-set-merged", "fq-leaf-set-crossed", "fq-leaf-table", "fq-leaf-table-dropped",
                                                        "fq-leaf-ghost", "fq-leaf-tie", "fq-leaf-fact-c", "fq-leaf-fact-d",
                                                        "fq-leaf-frame-test", "fq-leaf-frame-site", "fq-leaf-frame-order", "fq-leaf-wf-witness",
                                                        "fq-leaf-loop-test", "fq-leaf-loop-row", "fq-leaf-loop-flag", "fq-leaf-loop-bound", "fq-leaf-check-flag", "fq-leaf-check-reach", "fq-leaf-cover", "fq-leaf-old",
                                                        "fq-block-read", "fq-block-trigger", "fq-block-count", "fq-block-index", "fq-block-tie", "fq-block-keep", "fq-block-frame", "fq-block-ghost", "fq-block-fact-c",
                                                        "fq-arg-local-src", "fq-arg-local-never", "fq-arg-local-twice", "fq-arg-local-late", "fq-arg-local-early", "fq-arg-local-stale",
                                                        "fq-arg-fact-heap", "fq-arg-perm-row", "fq-arg-flag-row", "fq-arg-loop-flag", "fq-arg-loop-framing", "fq-arg-receiver", "fq-arg-arm", "fq-arg-dummy",
                                                        "fq-pos-not", "fq-pos-implies", "fq-pos-condition", "fq-pos-eq", "fq-pos-ne", "fq-pos-iff", "fq-pos-sibling"]))
        self.assertEqual(len(lm.FQ_CLASSES), 72)
        self.assertTrue(lm.FQ_CLASSES <= set(lm.CLASSES))

    def test_every_class_has_a_mutant_and_the_lint_refuses_every_one(self):
        older = {c for c in lm.FQ_CLASSES if not c.startswith(("fq-arg-", "fq-pos-"))}
        seen = set()
        for name in self.FILES:
            for mut, fresh in self.fresh(name, older):
                seen.add(mut.cls)
                with self.subTest(file=name, cls=mut.cls, line=mut.line):
                    self.assertTrue(fresh, mut.desc)
        self.assertEqual(seen, older)

    def test_every_class_of_a_count_read_from_memory_has_a_mutant_and_the_lint_refuses_every_one(self):
        classes = {c for c in lm.FQ_CLASSES if c.startswith("fq-arg-")}
        seen = set()
        for name in self.ARG_FILES:
            for mut, fresh in self.fresh(name, classes):
                seen.add(mut.cls)
                with self.subTest(file=name, cls=mut.cls, line=mut.line):
                    self.assertTrue(fresh, mut.desc)
        self.assertEqual(seen, classes)

    def test_every_class_of_a_position_has_a_mutant_and_the_lint_refuses_every_one(self):
        classes = {c for c in lm.FQ_CLASSES if c.startswith("fq-pos-")}
        seen = set()
        for name in self.POSITION_FILES:
            for mut, fresh in self.fresh(name, classes):
                seen.add(mut.cls)
                with self.subTest(file=name, cls=mut.cls, line=mut.line):
                    self.assertTrue(fresh, mut.desc)
        self.assertEqual(seen, classes)

    def test_a_mutant_of_an_old_changes_every_copy_of_its_clause(self):
        """A clause stands again as the prior of later lines: a mutant of one copy alone is refused by the older rule that a prior names an earlier clause, which would hide whether the rule for
        `old` refuses it (`_fq_old_mutants`)."""
        two = 0
        for name in (n for n in self.FILES if "leaf_old" in n):
            text, map_text = self.read(name)
            lines = text.split("\n")
            for mut in lm.generate(lines, frozenset({"fq-leaf-old"}), "contracts", map_text):
                if not mut.edits:
                    continue
                first = lines[mut.line - 1]
                cut = first.rfind("forall q")
                end = lm._fq_close(first, cut - 1) if first[cut - 1:cut] == "(" else len(first)
                clause = first[cut:end]
                with self.subTest(file=name, line=mut.line, desc=mut.desc):
                    for n, t in enumerate(lines, start=1):
                        if clause in t:
                            self.assertIn(n, mut.edits)
                two += len(mut.edits) > 1
        self.assertGreater(two, 0)

    def test_a_fact_between_two_blocks_is_refused_by_the_rule_of_facts_between_two_roots(self):
        """(the mutant declares the second block's ghost too: only the fact itself is left to refuse)"""
        got = [fresh for name in ("fq/block_two.vpr", "fq/block_struct_two.vpr") for _mut, fresh in self.fresh(name, {"fq-block-fact-c"})]
        self.assertEqual(len(got), 2)
        for fresh in got:
            self.assertTrue(any("related to no other ghost" in p for p in fresh), list(fresh))

    def test_the_false_of_an_unframed_read_without_a_prior_turned_into_true_is_refused(self):
        """fq/leaf_bare's framing rows have no `P ==>` before their quantifier (Audit TL2): a mutation of each is a mutant of the class and the lint refuses it."""
        got = self.fresh("fq/leaf_bare.vpr", {"fq-leaf-frame-test"})
        self.assertEqual(len(got), 4)  # two rows, two spellings of true
        for mut, fresh in got:
            with self.subTest(line=mut.line, desc=mut.desc):
                self.assertTrue(fresh, mut.desc)

    def test_the_covered_false_guard_of_an_unframed_loop_is_no_mutant_and_a_missing_run_is_refused(self):
        name = "fq/forall_invariant_unframed_read.vpr"
        text, map_text = self.read(name)
        lines = text.split("\n")
        self.assertEqual(lint_viper.lint_vpr(text, map_text, "t.vpr", "t.vpr.map"), [])
        # no `invariant` line of a file with an unframed row is a mutant of `fq-false-guard`
        self.assertEqual([m for m in lm.generate(lines, frozenset({"fq-false-guard"}), "contracts") if lines[m.line - 1].lstrip().startswith("invariant ")], [])
        runs = [n for n, t in enumerate(lines, start=1) if t.lstrip().startswith("assert ") and t.endswith("==> false)")]
        self.assertEqual(len(runs), 2)  # the entry run's row and the row at the end of the body
        for n in runs:
            with self.subTest(dropped=n):
                new, new_map = lm.apply(lines, map_text, lm.Mutant("row-dropped", n, "a framing row dropped", drops={n}))
                self.assertTrue(any("a literal `false`" in p for p in lint_viper.lint_vpr(new, new_map, "t.vpr", "t.vpr.map")))

    def test_the_three_places_an_entry_row_of_an_unframed_read_is_taken_to(self):
        name = "fq/forall_invariant_unframed_read.vpr"
        got = [(m.desc, fresh) for m, fresh in self.fresh(name, {"fq-cover-moved"})]
        self.assertEqual(len(got), 3)
        for desc, fresh in got:
            with self.subTest(desc):
                self.assertTrue(any("a literal `false`" in p for p in fresh), desc)

    def test_listed_admission_two_classes_of_one_root_read_at_each_others_binder(self):
        """`a[i] <= a[i + 1]`: both trigger terms are over one root, so a read at the other class's binder is a trigger term of the quantifier too.  No rule reads which class a read of the user's is:
        the mutant class is generated only over two roots, and this pins what passes."""
        text, map_text = self.read("part_c/fq_neighbours.vpr")
        lines = text.split("\n")
        n = next(i for i, t in enumerate(lines) if t.lstrip().startswith("requires forall q0: Int, q1: Int"))
        crossed = lines[n].replace("loc(block_of(p_a__0), q0).v_int", "loc(block_of(p_a__0), q1).v_int")
        self.assertNotEqual(crossed, lines[n])
        self.assertEqual(lint_viper.lint_vpr("\n".join(lines[:n] + [crossed] + lines[n + 1:]), map_text, "t.vpr", "t.vpr.map"), [])


class OffsetClassTests(unittest.TestCase):
    """Part C's offset classes (record 0065 item 8; scripts/testdata/part_c holds REAL emitted text of a callee with `owns_range(p + k, n)`): each class generates the mutants it says on the
    rows at an offset and on nothing else, and the real lint refuses every one (a twin of the lint's rules P1 to P3: weaken a rule and the last test fails)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_c"
    CLASSES = sorted(lm.OFFSET_CLASSES)

    def setUp(self):
        self.lines = (self.DATA / "e2c3b1_owns_rw_ok.vpr").read_text().split("\n")

    def muts(self, cls):
        return [m for m in lm.generate(self.lines, frozenset({cls}), "contracts") if m.cls == cls]

    def test_the_classes_are_the_eleven_of_part_c(self):
        self.assertEqual(len(self.CLASSES), 11)
        self.assertTrue(lm.OFFSET_CLASSES <= set(lm.CLASSES))

    def test_each_class_generates_its_mutants_on_the_rows_at_an_offset_only(self):
        want = {"offset-dropped-hi": 8, "offset-dropped-lo": 8, "offsets-differing": 8, "offset-count-dropped": 8, "shape-line-dropped": 6, "shape-bound-lt": 2,
                "shape-k-swapped": 4, "partner-offset-changed": 1, "partner-count-changed": 1, "partner-amount-changed": 2, "row-offset-moved": 4}
        for cls, n in want.items():
            with self.subTest(cls=cls):
                self.assertEqual(len(self.muts(cls)), n)
        zero = [l for l in self.lines if "offset_of(p_p__0) + p_k__1" not in l]
        self.assertEqual(lm.generate(zero, lm.OFFSET_CLASSES, "contracts"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        hi = self.muts("offset-dropped-hi")[0]
        (n, text), = hi.edits.items()
        self.assertEqual(text, self.lines[n - 1].replace("((offset_of(p_p__0) + p_k__1) + p_n__2)", "(offset_of(p_p__0) + p_n__2)", 1))
        lt = self.muts("shape-bound-lt")[0]
        (n, text), = lt.edits.items()
        self.assertEqual(text, self.lines[n - 1].replace(" <= len(", " < len(", 1))
        drop = self.muts("shape-line-dropped")
        self.assertTrue(all(len(m.drops) == 1 and not m.edits for m in drop))
        ens = self.muts("partner-count-changed")[0]
        self.assertTrue(all(self.lines[n - 1].lstrip().startswith("ensures ") for n in ens.edits))
        self.assertEqual(self.muts("partner-amount-changed")[0].edits.popitem()[1].count("amt_0"), 1)
        one = self.muts("row-offset-moved")
        self.assertTrue(all(len(m.edits) == 1 for m in one))
        self.assertTrue(all(self.lines[n - 1].lstrip().startswith("ensures ") for m in one for n in m.edits))

    def test_a_shape_line_the_text_states_twice_has_no_mutant(self):
        """Real text (probe49k) states `0 <= p_i__1` twice where the user wrote `requires(0 <= i)`, and `0 <= 1` twice at K = N = 1: dropping or swapping one copy is an equivalent mutant."""
        first = next(i for i, l in enumerate(self.lines) if l.strip() == "requires 0 <= p_k__1")
        before = len(self.muts("shape-line-dropped")), len(self.muts("shape-k-swapped"))
        doubled = self.lines[:first + 1] + [self.lines[first]] + self.lines[first + 1:]
        muts = [m for m in lm.generate(doubled, frozenset({"shape-line-dropped", "shape-k-swapped"}), "contracts")]
        self.assertEqual(len([m for m in muts if m.cls == "shape-line-dropped"]), before[0] - 1)
        self.assertEqual(len([m for m in muts if m.cls == "shape-k-swapped"]), before[1] - 1)

    def test_the_amount_class_reaches_a_leaf_row_of_a_range_over_structures(self):
        lines = (self.DATA / "e2c3b1_struct_rw_ok.vpr").read_text().split("\n")
        muts = [m for m in lm.generate(lines, frozenset({"partner-amount-changed"}), "contracts")]
        leaf = [m for m in muts if any("loc(member(loc(block_of(" in lines[n - 1] for n in m.edits)]
        self.assertTrue(leaf, "no mutant on a leaf row")

    def test_the_real_lint_refuses_every_offset_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for suffix in ("", ".map"):
                (corpus / f"e2c3b1_owns_rw_ok.vpr{suffix}").write_text((self.DATA / f"e2c3b1_owns_rw_ok.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


class GuardRowClassTests(unittest.TestCase):
    """The classes of a `check`'s framing row under a condition (record 0074 item 17; scripts/testdata/ghost_guard holds REAL emitted text): each class generates mutants on the rows under a condition
    only, and the real lint refuses every one and a blind one does not."""

    DATA = Path(__file__).resolve().parent / "testdata" / "ghost_guard"
    CLASSES = sorted(lm.GUARD_ROW_CLASSES)

    def test_the_classes_generate_on_the_rows_under_a_condition_only(self):
        self.assertEqual(self.CLASSES, ["guard-row-condition", "guard-row-dropped"])
        lines = (self.DATA / "shapes.vpr").read_text().split("\n")
        muts = lm.generate(lines, lm.GUARD_ROW_CLASSES, "contracts")
        self.assertGreaterEqual(len([m for m in muts if m.cls == "guard-row-dropped"]), 14)
        for m in muts:
            n = m.line
            self.assertIsNotNone(lm._GUARD_ROW.match(lines[n - 1]), lines[n - 1])
        self.assertEqual(lm.generate(lines, lm.GUARD_ROW_CLASSES, "trusted"), [])
        loop = (self.DATA.parent / "q76_refloops" / "pred_addr_loop_build.vpr").read_text().split("\n")
        self.assertEqual(lm.generate(loop, lm.GUARD_ROW_CLASSES, "contracts"), [])

    def test_the_real_lint_refuses_every_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for suffix in ("", ".map"):
                (corpus / f"shapes.vpr{suffix}").write_text((self.DATA / f"shapes.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


class RefClassTests(unittest.TestCase):
    """Record 0076 item 23's classes (a predicate loop with an instance over a memory cell; scripts/testdata/q76_refloops holds REAL emitted text of the VIR self-test's `ref_*` cases and of
    C programs): each class generates mutants, on the loop and its rows only, and the real lint refuses every one and a blind one does not."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q76_refloops"
    CLASSES = sorted(lm.REF_CLASSES)

    def muts(self, name, cls):
        lines = (self.DATA / f"{name}.vpr").read_text().split("\n")
        return lines, [m for m in lm.generate(lines, frozenset({cls}), "contracts", (self.DATA / f"{name}.vpr.map").read_text()) if m.cls == cls]

    ATOM_CLASSES = ("ref-atom-amount", "ref-atom-dropped", "ref-atom-moved", "ref-atom-other", "ref-atom-weak")

    def test_the_classes_are_the_fifteen_of_item_23(self):
        self.assertEqual(len(self.CLASSES), 15)
        self.assertTrue(set(self.ATOM_CLASSES) <= lm.REF_CLASSES)
        self.assertTrue(lm.REF_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.REF_CLASSES & (lm.PAIR_CLASSES | lm.PLACE_CLASSES | lm.WINDOW_CLASSES))

    def test_each_class_generates_on_a_loop_over_a_cell_and_on_no_other_file(self):
        # one local, one instance, one loop: two blocks (before the loop, at the back edge) of the framing, separation, held and liveness rows; two leak rows with two stale names each
        want = {"ref-row-dropped": 8, "ref-sep-form": 6, "ref-row-other-cell": 8, "ref-frame-moved": 2, "ref-exempt-stale": 4, "ref-unit-early": 1, "ref-second-cell": 1, "ref-row-category": 8}
        for cls, n in want.items():
            with self.subTest(cls=cls):
                self.assertEqual(len(self.muts("ref_local_push_loop", cls)[1]), n)
        for cls in ("ref-carry", "ref-getter-other"):
            with self.subTest(cls=cls):
                self.assertTrue(self.muts("ref_local_push_loop", cls)[1])
        for name, data in (("pair22_same_pointer", "q76_pairs"),):
            lines = (self.DATA.parent / data / f"{name}.vpr").read_text().split("\n")
            self.assertEqual(lm.generate(lines, lm.REF_CLASSES, "contracts"), [])
        lines = (self.DATA / "ref_local_push_loop.vpr").read_text().split("\n")
        self.assertEqual(lm.generate(lines, lm.REF_CLASSES, "trusted"), [])

    def test_the_classes_of_the_written_atom_are_a_formal_s_pointee_s(self):
        # two blocks of ten rows; each dropped, made `true` and (ten of the twenty) its amount weakened; three amounts
        want = {"ref-atom-dropped": 20, "ref-atom-amount": 3}
        for cls, n in want.items():
            with self.subTest(cls=cls):
                self.assertEqual(len(self.muts("ref_place_push_loop", cls)[1]), n)
        for cls in self.ATOM_CLASSES:
            with self.subTest(cls=cls):
                self.assertTrue(self.muts("ref_place_push_loop", cls)[1])
                self.assertEqual(self.muts("ref_local_push_loop", cls)[1], [])
        # the rows of the instances of a formal's pointee are the eight of a local's: the framing row, then from the separation row on
        lines, rows = self.muts("ref_place_push_loop", "ref-row-dropped")
        self.assertEqual(len(rows), 8)
        self.assertFalse({min(m.drops) for m in rows} & {min(m.drops) for m in self.muts("ref_place_push_loop", "ref-atom-dropped")[1]})

    def test_the_old_value_over_the_copy_is_a_mutant(self):
        lines, getters = self.muts("ref_place_push_loop", "ref-getter-other")
        self.assertTrue(any("over the copy" in m.desc for m in getters))
        self.assertTrue(any("another amount" in m.desc for m in getters))

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines, drops = self.muts("ref_local_push_loop", "ref-row-dropped")
        self.assertTrue(all(len(m.drops) == 1 and not m.edits and lines[min(m.drops) - 1].strip().startswith("assert ") for m in drops))
        lines, others = self.muts("ref_local_push_loop", "ref-row-other-cell")
        for m in others:
            (n, text), = m.edits.items()
            self.assertIn("v_head__1.v_ptr_struct_0_node", lines[n - 1])
            self.assertNotIn("v_head__1.v_ptr_struct_0_node", text)
        lines, getters = self.muts("ref_local_push_loop", "ref-getter-other")
        for m in getters:
            (n, _text), = m.edits.items()
            self.assertIn("pg_", lines[n - 1])
            self.assertTrue(lines[n - 1].strip().startswith("invariant "), lines[n - 1])
        lines, early = self.muts("ref_local_push_loop", "ref-unit-early")
        (m,) = early
        (a, x), (b, y) = sorted(m.edits.items())
        self.assertEqual((x, y), (lines[b - 1], lines[a - 1]))

    def test_the_real_lint_refuses_every_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in ("ref_local_push_loop", "ref_local_push_loop_beside_holder", "pred_addr_loop_build", "pred_addr_loop_filter", "ref_place_push_loop", "ref_place_push_loop_beside_holder"):
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


class CallClassTests(unittest.TestCase):
    """Part C's call classes (record 0065 item 8, the CALLERS' text; scripts/testdata/part_c holds REAL emitted text of a call of `f(p, k, n)` with `owns_range(p + k, n)`,
    `e2c3b2_call_owns_ok`, and of two ranges with a separation row, `e2c3b2_sep_ranges_two_offsets_ok`): each class generates the mutants it says on the call's group and on
    nothing else, and the real lint refuses every one (a twin of `lint_offset_calls`: weaken the rule and the last test fails)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_c"
    CLASSES = sorted(lm.CALL_CLASSES)

    def setUp(self):
        self.lines = (self.DATA / "e2c3b2_call_owns_ok.vpr").read_text().split("\n")

    def muts(self, cls, lines=None):
        return [m for m in lm.generate(lines or self.lines, frozenset({cls}), "contracts") if m.cls == cls]

    def test_the_classes_are_the_twelve_of_the_callers(self):
        self.assertEqual(len(self.CLASSES), 12)
        self.assertTrue(lm.CALL_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.CALL_CLASSES & lm.OFFSET_CLASSES)

    def test_each_class_generates_its_mutants_on_the_group_of_a_call_only(self):
        want = {"call-row-offset-dropped-lo": 4, "call-row-offset-dropped-hi": 4, "call-row-count-dropped": 4, "call-row-bounds-differing": 4, "call-row-zero-form": 4,
                "call-shape-dropped": 1, "call-shape-offset-dropped": 1, "call-binding-dropped": 1, "call-binding-doubled": 1, "call-binding-wrong": 1}
        for cls, n in want.items():
            with self.subTest(cls=cls):
                self.assertEqual(len(self.muts(cls)), n)
        sep = (self.DATA / "e2c3b2_sep_ranges_two_offsets_ok.vpr").read_text().split("\n")
        self.assertEqual(len(self.muts("call-separation-end", sep)), 2)
        sums = (self.DATA / "e2c3b2_reads_two_ranges_ok.vpr").read_text().split("\n")
        self.assertEqual(len(self.muts("call-sum-interval", sums)), 8)
        zero = [l for l in self.lines if "offset_of(t__6) + t__8" not in l]
        self.assertEqual(lm.generate(zero, lm.CALL_CLASSES, "contracts"), [])
        self.assertEqual(lm.generate(self.lines, lm.CALL_CLASSES, "trusted"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        hi = self.muts("call-row-offset-dropped-hi")[0]
        (n, text), = hi.edits.items()
        self.assertEqual(text, self.lines[n - 1].replace("((offset_of(t__6) + t__8) + t__7)", "(offset_of(t__6) + t__7)", 1))
        cnt = self.muts("call-row-count-dropped")[0]
        (n, text), = cnt.edits.items()
        self.assertEqual(text, self.lines[n - 1].replace("((offset_of(t__6) + t__8) + t__7)", "(offset_of(t__6) + t__8)", 1))
        wrong = self.muts("call-binding-wrong")[0]
        (n, text), = wrong.edits.items()
        self.assertEqual(text, "  t__8 := (2) + 1")
        self.assertTrue(all(len(m.drops) == 1 and not m.edits for m in self.muts("call-shape-dropped")))
        self.assertEqual([m.double_after for m in self.muts("call-binding-doubled")], [next(i + 1 for i, l in enumerate(self.lines) if l == "  t__8 := 2")])

    def test_the_real_lint_refuses_every_call_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in ("e2c3b2_call_owns_ok", "e2c3b2_sep_ranges_two_offsets_ok", "e2c3b2_struct_sep_ranges_ok", "e2c3b2_reads_two_ranges_ok"):
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


class LoopClassTests(unittest.TestCase):
    """Part C's loop classes (record 0065 items 8 and 25, the BODY of a function whose `requires` holds a range atom at an offset; scripts/testdata/part_c holds REAL emitted text:
    `e2c3b3_loop_fill_ok` a loop over `owns_range(p + k, n)`, `e2c3b3_loop_two_reads_offsets_ok` two read ranges with their sum forms, `e2c3b3_loop_search_ok` the interval frame
    of a read, `e2c3b3_loop_cell_beside_owns_ok` the cell place's guard): each class generates the mutants it says on the body's rows and on nothing else, and the real lint
    refuses every one (a twin of `lint_offset_loops`: weaken the rule and the last test fails)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_c"
    CLASSES = sorted(lm.LOOP_CLASSES)
    FILES = ("e2c3b3_loop_fill_ok", "e2c3b3_loop_two_reads_offsets_ok", "e2c3b3_loop_search_ok", "e2c3b3_loop_cell_beside_owns_ok")

    def lines(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n")

    def muts(self, cls, name="e2c3b3_loop_fill_ok"):
        return [m for m in lm.generate(self.lines(name), frozenset({cls}), "contracts") if m.cls == cls]

    def test_the_classes_are_the_nine_of_the_loops(self):
        self.assertEqual(len(self.CLASSES), 9)
        self.assertTrue(lm.LOOP_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.LOOP_CLASSES & (lm.OFFSET_CLASSES | lm.CALL_CLASSES))

    def test_each_class_generates_its_mutants_on_the_body_only(self):
        lines = self.lines("e2c3b3_loop_fill_ok")
        start = next(i for i, l in enumerate(lines) if l.startswith("{") and i > 30)
        for cls in ("loop-row-offset-dropped-lo", "loop-row-offset-dropped-hi", "loop-row-count-dropped", "loop-assert-bounds-differing", "loop-invariant-bounds-differing"):
            ms = self.muts(cls)
            with self.subTest(cls=cls):
                self.assertGreaterEqual(len(ms), 4)
                self.assertTrue(all(n > start for m in ms for n in m.edits), cls)
        self.assertEqual(len(self.muts("loop-shape-offset-dropped")), 1)
        self.assertTrue(self.muts("loop-frame-offset-dropped", "e2c3b3_loop_search_ok"))
        self.assertTrue(self.muts("loop-frame-count-dropped", "e2c3b3_loop_cell_beside_owns_ok"))
        self.assertTrue(self.muts("loop-sum-offset-dropped", "e2c3b3_loop_two_reads_offsets_ok"))
        self.assertEqual(lm.generate(lines, lm.LOOP_CLASSES, "trusted"), [])
        zero = (self.DATA / "e2c1l_inv_order_only_ok.vpr").read_text().split("\n")
        self.assertEqual(lm.generate(zero, lm.LOOP_CLASSES, "contracts"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        hi = self.muts("loop-row-offset-dropped-hi")[0]
        (n, text), = hi.edits.items()
        self.assertEqual(text, self.lines("e2c3b3_loop_fill_ok")[n - 1].replace("((offset_of(p_p__0) + p_k__1) + p_n__2)", "(offset_of(p_p__0) + p_n__2)", 1))
        lo = self.muts("loop-row-offset-dropped-lo")[0]
        (n, text), = lo.edits.items()
        self.assertEqual(text, self.lines("e2c3b3_loop_fill_ok")[n - 1].replace("((offset_of(p_p__0) + p_k__1) <= k)", "(offset_of(p_p__0) <= k)", 1))

    def test_the_real_lint_refuses_every_loop_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


class RdtrigClassTests(unittest.TestCase):
    """Record 0085's values-kept row whose trigger is the read of its cell (scripts/testdata/read_trigger holds REAL emitted text): each class generates its mutant on that line and nowhere else, and the real lint refuses
    every one (a twin of `read_trigger_row`, of its use in `lint_quantified_rows` and of the rules that read such a row through `slot_form`: without the latter the last test fails)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "read_trigger"
    CLASSES = sorted(lm.RDTRIG_CLASSES)
    FILES = ("member_array", "member_matrix", "guarded_range", "pointer_range", "offset_range", "fn_member", "copy_source")
    # the classes with one mutant on every read-trigger row, and no other
    PER_ROW = ("rdtrig-on-old", "rdtrig-other-field", "rdtrig-other-slot", "rdtrig-slot-added", "rdtrig-label-other", "rdtrig-bound-dropped", "rdtrig-flag-antecedent", "rdtrig-other-value")
    # the others: the lines of each file's mutants, a line twice where it has two
    AT = {"rdtrig-count": {"member_matrix": [127, 127], "pointer_range": [102, 102], "copy_source": [210, 210]},
          "rdtrig-offset": {"offset_range": [93]}, "rdtrig-offset-count": {"offset_range": [93]}, "rdtrig-member": {"pointer_range": [102]}, "rdtrig-copy-root": {"copy_source": [216]},
          "rdtrig-on-acc": {"member_array": [98, 99], "member_matrix": [123, 124], "guarded_range": [93, 94, 95, 96], "pointer_range": [96, 97, 98, 99], "offset_range": [87, 88, 89, 90],
                            "fn_member": [134, 135, 136, 137], "copy_source": [202, 203, 204, 205, 206, 207]},
          "rdtrig-on-flags": {"member_array": [100], "member_matrix": [125], "guarded_range": [97, 99], "pointer_range": [100, 103], "offset_range": [91, 94], "fn_member": [138, 140],
                              "copy_source": [208, 211, 214]},
          "rdtrig-on-range": {"member_array": [101], "member_matrix": [126], "guarded_range": [98, 100], "pointer_range": [101, 104], "offset_range": [92, 95], "fn_member": [141],
                              "copy_source": [209, 212, 215]}}

    def lines(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n")

    def test_the_classes_are_the_sixteen_of_the_read_trigger(self):
        self.assertEqual(len(self.CLASSES), 16)
        self.assertEqual(set(self.CLASSES), set(self.PER_ROW) | set(self.AT))
        self.assertTrue(lm.RDTRIG_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.RDTRIG_CLASSES & (lm.LEND_CLASSES | lm.LOOP_CLASSES))

    def test_each_class_generates_one_mutant_per_read_trigger_line(self):
        for name in self.FILES:
            lines = self.lines(name)
            read = re.compile(r"forall k: Int[^{}]*:: \{ [^{}]*\.v_[\w$']+ \} (?!\{)")
            reads = [i for i, l in enumerate(lines, start=1) if l.lstrip().startswith("invariant") and read.search(l)]
            self.assertTrue(reads, name)
            ms = lm.generate(lines, lm.RDTRIG_CLASSES, "contracts")
            for cls in self.CLASSES:
                with self.subTest(name=name, cls=cls):
                    got = [m for m in ms if m.cls == cls]
                    self.assertEqual(sorted(n for m in got for n in m.edits), reads if cls in self.PER_ROW else self.AT[cls].get(name, []))
                    self.assertTrue(all(lines[n - 1] != t for m in got for n, t in m.edits.items()))
            self.assertEqual(lm.generate(lines, lm.RDTRIG_CLASSES, "trusted"), [])

    def test_the_real_lint_refuses_every_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


class BelowClassTests(unittest.TestCase):
    """Rule D's lines, record 0085 item 6 (scripts/testdata/below holds REAL emitted text): each class generates its mutants on the ghost's lines, and the real lint refuses every one (a twin of
    `below_ghost_problems` and of the bound in `read_trigger_row`: weaken either and the last test fails)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "below"
    CLASSES = sorted(lm.BELOW_CLASSES)
    FILES = ("nested_loops", "two_indexes", "held_guarded", "whole_element", "strlit_in_loop")
    # per file: ghosts (assignments), rows bounded by a ghost, rows in a method with a second ghost
    COUNTS = {"nested_loops": (1, 1, 0), "two_indexes": (3, 3, 3), "held_guarded": (1, 1, 0), "whole_element": (1, 2, 0), "strlit_in_loop": (1, 1, 0)}

    def lines(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n")

    def test_the_classes_are_the_seven_of_the_rule(self):
        self.assertEqual(len(self.CLASSES), 7)
        self.assertTrue(lm.BELOW_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.BELOW_CLASSES & (lm.LEND_CLASSES | lm.RDTRIG_CLASSES | lm.LOOP_CLASSES))

    def test_each_class_generates_its_mutants(self):
        for name in self.FILES:
            ghosts, rows, crossed = self.COUNTS[name]
            ms = lm.generate(self.lines(name), lm.BELOW_CLASSES, "contracts")
            got = {cls: sum(1 for m in ms if m.cls == cls) for cls in self.CLASSES}
            with self.subTest(name=name):
                self.assertEqual(got, {"below-assigned-twice": ghosts, "below-assigned-other": ghosts, "below-moved-after-label": ghosts, "below-le-dropped": ghosts,
                                       "below-bound-le": rows, "below-bound-widened": rows, "below-other-ghost": crossed})
            self.assertEqual(lm.generate(self.lines(name), lm.BELOW_CLASSES, "trusted"), [])

    def test_the_real_lint_refuses_every_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                judged = out.getvalue()
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        # a text the lint refuses is not mutated, and its mutants would count as refused: the real lint takes every file first (read before the blind run, which takes every file)
        self.assertIn(f"{len(self.FILES)} files, {len(self.FILES)} clean under the NEW lint", judged)
        self.assertEqual(blind, 1, out.getvalue())


class TieClassTests(unittest.TestCase):
    """Part C's tie classes (record 0065 items 10 and 25, P5; scripts/testdata/part_c holds REAL emitted text of refs/tmp/e2-il72: `e2c4_two_args_p1_p2` two classes over one root at
    offsets 1 and 2, `e2c4_two_args_p_p1`, `fq_two_bases` the zero form with two roots): each class generates the mutants it says on the clauses with a tie and on nothing else, and
    the real lint refuses every one (a twin of `quantifier_tie_problem`: weaken the rule and the last test fails; the unchanged lint of refs/tmp/e2-lint44 left every one clean)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_c"
    CLASSES = sorted(lm.TIE_CLASSES)
    FILES = ("e2c4_two_args_p1_p2", "e2c4_two_args_p_p1", "e2c4_two_args_p1_p", "fq_two_bases")

    def lines(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n")

    def muts(self, cls, name):
        return [m for m in lm.generate(self.lines(name), frozenset({cls}), "contracts") if m.cls == cls]

    def test_the_classes_are_four_and_apart_from_the_loop_classes(self):
        self.assertEqual(len(self.CLASSES), 4)
        self.assertTrue(lm.TIE_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.TIE_CLASSES & (lm.OFFSET_CLASSES | lm.CALL_CLASSES | lm.LOOP_CLASSES))
        self.assertEqual(len(lm.LOOP_CLASSES), 9)

    def test_each_class_generates_its_mutants(self):
        self.assertTrue(self.muts("tie-true", "e2c4_two_args_p1_p2"))
        self.assertTrue(self.muts("tie-root-swapped", "fq_two_bases"))
        self.assertEqual(len(self.muts("tie-first-offset-dropped", "e2c4_two_args_p1_p2")), 1)
        self.assertEqual(len(self.muts("tie-index-constant-dropped", "e2c4_two_args_p1_p2")), 1)
        # a clause whose first class has no constant has no such mutant; a file with no tie, none at all
        self.assertEqual(self.muts("tie-first-offset-dropped", "e2c4_two_args_p_p1"), [])
        self.assertEqual(self.muts("tie-true", "e2c3b3_loop_fill_ok"), [])
        self.assertEqual(lm.generate(self.lines("e2c4_two_args_p1_p2"), lm.TIE_CLASSES, "trusted"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        m = self.muts("tie-true", "e2c4_two_args_p1_p2")[0]
        (n, text), = m.edits.items()
        tie = "(q1 == ((offset_of(p_p__0) + ((q0 - offset_of(p_p__0)) - 1)) + 2))"
        self.assertEqual(text, self.lines("e2c4_two_args_p1_p2")[n - 1].replace(tie, "true", 1))
        m = self.muts("tie-first-offset-dropped", "e2c4_two_args_p1_p2")[0]
        (n, text), = m.edits.items()
        self.assertEqual(text, self.lines("e2c4_two_args_p1_p2")[n - 1].replace(tie, "(q1 == ((offset_of(p_p__0) + (q0 - offset_of(p_p__0))) + 2))", 1))

    def test_the_real_lint_refuses_every_tie_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


class KClassTests(unittest.TestCase):
    """Question 540 item 1's classes (an offset K that is a compound expression: `scripts/testdata/part_c/k_*` are the REAL kept Viper of `ptr_spec_range_offset_bool.c` (K `(p_b__1 ? 1 : 0)`) and
    `ptr_spec_range_offset_folded.c` (K `(2 - 1)`) and their must-fail twins): `k-binding-subterm` changes one sub-term of the call's binding of K, `k-bound-subterm` one sub-term of ONE
    occurrence of K in a row, a shape line or a `0 <= K` line of a clause.  The older callee-side offset classes generate nothing on these files (their patterns read K as one name)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_c"
    CLASSES = sorted(lm.K_CLASSES)
    FILES = ("k_bool_ok", "k_folded_ok", "k_bool_short_wrong", "k_folded_wrong")

    def lines(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n")

    def muts(self, cls, name):
        return [m for m in lm.generate(self.lines(name), frozenset({cls}), "contracts") if m.cls == cls]

    def test_the_classes_are_two_and_apart_from_the_others(self):
        self.assertEqual(self.CLASSES, ["k-binding-subterm", "k-bound-subterm"])
        self.assertFalse(lm.K_CLASSES & (lm.OFFSET_CLASSES | lm.CALL_CLASSES | lm.LOOP_CLASSES | lm.TIE_CLASSES))
        self.assertEqual(len(lm.TIE_CLASSES), 4)

    def test_each_class_generates_its_mutants_and_the_callee_side_classes_none(self):
        for name in self.FILES:
            self.assertTrue(self.muts("k-binding-subterm", name), name)
            self.assertGreaterEqual(len(self.muts("k-bound-subterm", name)), 100, name)
            self.assertEqual(lm.generate(self.lines(name), lm.OFFSET_CLASSES, "contracts"), [], name)  # the callee-side classes read K as one name
        # a file whose K is a name or a literal has none; the trusted scope has none
        self.assertEqual(self.muts("k-binding-subterm", "e2c3b2_call_owns_ok"), [])
        self.assertEqual(lm.generate(self.lines("k_bool_ok"), lm.K_CLASSES, "trusted"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines = self.lines("k_bool_ok")
        bind = {m.desc: m for m in self.muts("k-binding-subterm", "k_bool_ok")}
        m, = [x for d, x in bind.items() if d.endswith("`false ? 1 : 0`") and "`true ? 1 : 0`" in d]
        (n, text), = m.edits.items()
        self.assertEqual(text, lines[n - 1].replace(" := true ? 1 : 0", " := false ? 1 : 0", 1))
        m, = [x for x in self.muts("k-bound-subterm", "k_folded_ok") if x.desc.endswith("`(2 - 0)`") and x.line == 47]
        (n, text), = m.edits.items()
        self.assertEqual(text, lines_of(self.DATA, "k_folded_ok")[46].replace("((offset_of(p_p__0) + (2 - 1)) + p_n__1)", "((offset_of(p_p__0) + (2 - 0)) + p_n__1)", 1))

    def test_the_real_lint_refuses_every_k_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


def lines_of(data: Path, name: str) -> list[str]:
    return (data / f"{name}.vpr").read_text().split("\n")


def write_text_lint(root: Path, name: str, text: str, source: str) -> Path:
    d = root / name
    d.mkdir()
    (d / "lint_viper.py").write_text(f"ORIGINAL = {text!r}\n" + source)
    return d


class ScalarTieClassTests(unittest.TestCase):
    """Record 0065 item 7 (B5 of session 3): the scalar tie of an `f__wf` method written `hvq_p_st(offset_of(p) - e)` (the slot below the pointer) or `+ e`.  The four classes change the
    tie's slot one way each (another pointer, `*`, a tail that is no formal, a heap read); `scripts/testdata/part_c` holds REAL emitted text of refs/tmp/e2-il75
    (`e2c4b_r3_below_overflow_fail`, `e2c4b_r3_above_ok`) and the kept Viper of `ptr_spec_wf_ties_wrong.c` (c23).  The real lint refuses every mutant at the tie's line; a lint that
    reads no tie does not (a twin of the rule in `wf_fact_verdict`)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_c"
    CLASSES = sorted(lm.SCALAR_TIE_CLASSES)
    FILES = ("e2c4b_r3_below_overflow_fail", "e2c4b_r3_above_ok", "b5_wf_ties_wrong_c23")

    def lines(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n")

    def test_the_classes_are_four_and_apart_from_the_others(self):
        self.assertEqual(len(self.CLASSES), 4)
        self.assertTrue(lm.SCALAR_TIE_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.SCALAR_TIE_CLASSES & (lm.OFFSET_CLASSES | lm.CALL_CLASSES | lm.LOOP_CLASSES | lm.TIE_CLASSES | lm.K_CLASSES))
        self.assertEqual(sorted(lm.K_CLASSES), ["k-binding-subterm", "k-bound-subterm"])

    def test_each_class_generates_its_mutants_on_the_tie_and_nothing_else(self):
        for name in self.FILES:
            ms = lm.generate(self.lines(name), lm.SCALAR_TIE_CLASSES, "contracts")
            self.assertEqual({m.cls for m in ms}, lm.SCALAR_TIE_CLASSES, name)
            self.assertTrue(all("hvq_" in self.lines(name)[m.line - 1] and "== hv_" in self.lines(name)[m.line - 1] for m in ms))
            self.assertEqual(lm.generate(self.lines(name), lm.SCALAR_TIE_CLASSES, "trusted"), [])
        self.assertEqual(lm.generate(self.lines("e2c4_two_args_p1_p2"), lm.SCALAR_TIE_CLASSES, "contracts"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines = self.lines("e2c4b_r3_below_overflow_fail")
        tie = "hvq_f_f__0__p_p__0_pre(offset_of(p_p__0) - 1) == hv_e0_pre"
        want = {"scalar-tie-operator": "hvq_f_f__0__p_p__0_pre(offset_of(p_p__0) * 1) == hv_e0_pre",
                "scalar-tie-tail-nonformal": "hvq_f_f__0__p_p__0_pre(offset_of(p_p__0) - zz__9) == hv_e0_pre",
                "scalar-tie-tail-heap": "hvq_f_f__0__p_p__0_pre(offset_of(p_p__0) - p_p__0.v_int) == hv_e0_pre"}
        for m in lm.generate(lines, lm.SCALAR_TIE_CLASSES, "contracts"):
            (n, text), = m.edits.items()
            self.assertIn(tie, lines[n - 1])
            if m.cls in want:
                self.assertEqual(text, lines[n - 1].replace(tie, want[m.cls]))
            else:
                self.assertNotEqual(text, lines[n - 1])
                self.assertIn(") - 1) == hv_e0_pre", text)
                self.assertNotIn("offset_of(p_p__0) - 1", text)

    def test_the_real_lint_refuses_every_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())



class StringClassTests(unittest.TestCase):
    """Part B's string classes (record 0075 items 3, 5 and 18; scripts/testdata/part_s holds the emitter's own text (Part B's regeneration, c23) of the read atom, the owned atom and the calls of item 6): each class generates the mutants it says on the rows of a string atom and on nothing else, and the real lint refuses every one (a twin of the lint's rules B5 and B6: weaken a rule and the last
    test fails)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_s"
    CLASSES = sorted(lm.STRING_CLASSES)

    def lines(self, name="str_offset.vpr"):
        return (self.DATA / name).read_text().split("\n")

    def muts(self, cls, name="str_offset.vpr"):
        return [m for m in lm.generate(self.lines(name), frozenset({cls}), "contracts") if m.cls == cls]

    def test_the_classes_are_the_eleven_of_part_b(self):
        self.assertEqual(len(self.CLASSES), 11)
        self.assertTrue(lm.STRING_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.STRING_CLASSES & (lm.OFFSET_CLASSES | lm.CALL_CLASSES | lm.LOOP_CLASSES | lm.TIE_CLASSES | lm.K_CLASSES | lm.SCALAR_TIE_CLASSES))

    def test_each_class_generates_its_mutants_on_the_rows_of_a_string_atom_only(self):
        # str_offset.vpr: my_strlen, pass, tail, skip1, tail_addr take a string (five methods) and each definition check (`__wf`) holds the ghost formal and the bound row; str_array.vpr and str_range.vpr: one string method (two bound rows
        # with its `__wf`); str_owned.vpr: upcase and my_strlen (the owned atom restates both rows)
        read = {"string-bound-dropped": 10, "string-bound-lt": 10, "string-bound-max": 10, "string-term-dropped": 5, "string-term-moved": 5, "string-term-ne": 5, "string-nonzero-dropped": 5,
                "string-nonzero-reach": 5, "string-nonzero-eq": 5, "string-count-short": 5, "string-formal-dropped": 10}
        one = {"string-bound-dropped": 2, "string-bound-lt": 2, "string-bound-max": 2, "string-term-dropped": 1, "string-term-moved": 1, "string-term-ne": 1, "string-nonzero-dropped": 1,
               "string-nonzero-reach": 1, "string-nonzero-eq": 1, "string-count-short": 1, "string-formal-dropped": 2}
        want = {"str_offset.vpr": read, "str_array.vpr": one, "str_range.vpr": one,
                "str_owned.vpr": {"string-bound-dropped": 4, "string-bound-lt": 4, "string-bound-max": 4, "string-term-dropped": 3, "string-term-moved": 3, "string-term-ne": 3, "string-nonzero-dropped": 3,
                                  "string-nonzero-reach": 3, "string-nonzero-eq": 3, "string-count-short": 2, "string-formal-dropped": 4}}
        for name, per in want.items():
            for cls, n in per.items():
                with self.subTest(file=name, cls=cls):
                    self.assertEqual(len(self.muts(cls, name)), n)
        plain = [l for l in self.lines() if "sl_" not in l]
        self.assertEqual(lm.generate(plain, lm.STRING_CLASSES, "contracts"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines = self.lines()
        (n, text), = self.muts("string-bound-lt")[0].edits.items()
        self.assertEqual(text, lines[n - 1].replace(") <= 18446744073709551615)", ") < 18446744073709551615)", 1))
        (n, text), = self.muts("string-term-moved")[0].edits.items()
        self.assertEqual(text, lines[n - 1].replace("+ sl_s__0)", "+ (sl_s__0 + 1))", 1))
        (n, text), = self.muts("string-nonzero-eq")[0].edits.items()
        self.assertEqual(text, lines[n - 1].replace(" != 0)", " == 0)"))
        (n, text), = self.muts("string-count-short")[0].edits.items()
        self.assertEqual(text, lines[n - 1].replace("(offset_of(p_s__0) + (sl_s__0 + 1))", "(offset_of(p_s__0) + sl_s__0)", 1))
        head, = [m for m in self.muts("string-formal-dropped") if m.line == 29]
        (n, text), = head.edits.items()
        self.assertEqual(text, "method f_my_strlen__0(p_s__0: Ref, amt_0: Perm) returns (res: Int)")
        drop = self.muts("string-nonzero-dropped")
        self.assertTrue(all(len(m.drops) == 1 and not m.edits for m in drop))
        # the terminator and nonzero rows of an owned atom's `ensures` are mutated as the `requires` ones are
        owned = self.muts("string-term-dropped", "str_owned.vpr")
        self.assertEqual(sorted(self.lines("str_owned.vpr")[next(iter(m.drops)) - 1].split()[0] for m in owned), ["ensures", "requires", "requires"])

    def test_the_real_lint_refuses_every_string_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in ("str_offset.vpr", "str_array.vpr", "str_range.vpr", "str_owned.vpr"):
                for suffix in ("", ".map"):
                    (corpus / f"{name}{suffix}").write_text((self.DATA / f"{name}{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, "--jobs", "1", str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, "--jobs", "1", str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())

    def test_every_regrouped_row_of_the_string_fixtures_is_refused(self):
        # audit BL item 1/5: `clause-regrouped` (`Q :: {T} (X && Y) ==> C` as `Q :: {T} X && (Y ==> C)`) over the emitter's own string programs, every contract row: 0 clean mutants (the string rows
        # were the six clean ones of the audit's run); the control `clause-regrouped-equiv` is never counted
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in ("str_offset.vpr", "str_array.vpr", "str_range.vpr", "str_owned.vpr"):
                for suffix in ("", ".map"):
                    (corpus / f"{name}{suffix}").write_text((self.DATA / f"{name}{suffix}").read_text())
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", "clause-regrouped", "--expect-refused", "clause-regrouped", "--jobs", "1", str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", "clause-regrouped", "--expect-refused", "clause-regrouped", "--jobs", "1", str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())
        self.assertTrue(any(len(m.edits) == 1 for m in lm.generate(self.lines("str_owned.vpr"), frozenset({"clause-regrouped"}), "contracts")))


class LitClassTests(unittest.TestCase):
    """Part C1's literal classes (record 0075 items 8 to 10 and 18; frozen/c1b's lowering): each class generates the mutants it says on the rows of a literal block and on nothing else, and the real lint refuses every one of them (a blind lint
    does not).  `scripts/testdata/part_c1/lit_base.vpr` is the hand-written base program of the lint's literal rules (three literals, holders, a loop, a call of g) written with frozen/c1b's rows (the cap, the return rows);
    `emitted_equal3_macro.vpr` and `emitted_ptr_local_strlen.vpr` are the emitter's own output (the regeneration of tests/memory/lit_equal3_macro.c and lit_ptr_local_strlen.c, c23: the guarded liveness rows, three holders, the search
    over a literal's cells)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_c1"
    CLASSES = sorted(lm.LIT_CLASSES)
    FILES = ("lit_base.vpr", "lit_globals.vpr", "emitted_equal3_macro.vpr", "emitted_ptr_local_strlen.vpr", "emitted_shared_callers.vpr", "emitted_recursion.vpr", "emitted_keeping_holder.vpr")

    def lines(self, name="lit_base.vpr"):
        return (self.DATA / name).read_text().split("\n")

    def muts(self, cls, name="lit_base.vpr", scope="contracts"):
        return [m for m in lm.generate(self.lines(name), frozenset({cls}), scope) if m.cls == cls]

    def test_the_classes_are_the_twenty_seven_of_part_c1_and_apart_from_the_others(self):
        self.assertEqual(len(self.CLASSES), 27)
        self.assertTrue(lm.LIT_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.LIT_CLASSES & (lm.OFFSET_CLASSES | lm.CALL_CLASSES | lm.LOOP_CLASSES | lm.TIE_CLASSES | lm.K_CLASSES | lm.SCALAR_TIE_CLASSES | lm.STRING_CLASSES))
        self.assertEqual(len(lm.STRING_CLASSES), 11)

    def test_each_class_generates_its_mutants_on_the_rows_of_a_literal_block_only(self):
        # lit_base.vpr: three literals of 4, 3 and 4 cells; the holders g (LIT_3), h (LIT_3 by its call), f (all three: two string calls, a loop, a call of g), the entry main (a loop of its own)
        contracts = {"lit-cap-share": 2, "lit-cap-swapped": 2, "lit-count-less": 57, "lit-count-more": 57, "lit-facts-bound-lt": 8, "lit-facts-count": 8, "lit-facts-dropped": 8, "lit-facts-liveness": 8,
                     "lit-field-swapped": 38, "lit-ghost-length": 2, "lit-group-row-doubled": 147, "lit-group-row-dropped": 147, "lit-guard-literal": 0, "lit-literal-swapped": 155, "lit-return-row-doubled": 15,
                     "lit-return-row-dropped": 15, "lit-return-share": 15, "lit-return-whole": 5, "lit-search-end": 4, "lit-return-run-dropped": 3, "lit-return-only-held": 2, "lit-value-offset-literal": 71, "lit-share-larger": 57, "lit-share-smaller": 57, "lit-share-whole": 57,
                     "lit-value-changed": 71, "lit-value-moved": 71}
        trusted = {"lit-cap-share": 0, "lit-cap-swapped": 0, "lit-count-less": 9, "lit-count-more": 9, "lit-facts-bound-lt": 3, "lit-facts-count": 3, "lit-facts-dropped": 3, "lit-facts-liveness": 3,
                   "lit-field-swapped": 6, "lit-ghost-length": 0, "lit-group-row-doubled": 23, "lit-group-row-dropped": 23, "lit-guard-literal": 0, "lit-literal-swapped": 26, "lit-return-row-doubled": 0,
                   "lit-return-row-dropped": 0, "lit-return-share": 0, "lit-return-whole": 0, "lit-search-end": 0, "lit-return-run-dropped": 0, "lit-return-only-held": 0, "lit-value-offset-literal": 11, "lit-share-larger": 9, "lit-share-smaller": 9, "lit-share-whole": 9,
                   "lit-value-changed": 11, "lit-value-moved": 11}
        self.assertEqual(sorted(contracts), self.CLASSES)
        for scope, want in (("contracts", contracts), ("trusted", trusted)):
            muts = lm.generate(self.lines(), lm.LIT_CLASSES, scope)
            for cls, n in want.items():
                with self.subTest(scope=scope, cls=cls):
                    self.assertEqual(sum(1 for m in muts if m.cls == cls), n)
        # the trusted scope reaches `program_start` only
        lines = self.lines()
        first = next(i for i, l in enumerate(lines, start=1) if l.startswith("method program_start("))
        last = next(i for i in range(first, len(lines)) if lines[i].startswith("// C/C++"))
        for m in lm.generate(lines, lm.LIT_CLASSES, "trusted"):
            self.assertTrue(first <= m.line <= last, m.desc)
        # the guarded liveness row is the emitter's (frozen/c1b: lit_equal3_macro): three of them
        self.assertEqual(len(self.muts("lit-guard-literal", "emitted_equal3_macro.vpr")), 3)
        # a program with no literal block, and a text of the older strings, have no literal mutant
        plain = [l for l in self.lines() if "LIT_" not in l]
        self.assertEqual(lm.generate(plain, lm.LIT_CLASSES, "contracts"), [])
        self.assertEqual(lm.generate((Path(__file__).resolve().parent / "testdata" / "part_s" / "str_offset.vpr").read_text().split("\n"), lm.LIT_CLASSES, "contracts"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines = self.lines()

        def change(cls, name="lit_base.vpr", k=0, scope="contracts"):
            m = self.muts(cls, name, scope)[k]
            (n, text), = m.edits.items()
            return lines[n - 1] if name == "lit_base.vpr" else self.lines(name)[n - 1], text

        old, new = change("lit-share-larger", k=3)
        self.assertEqual(new, old.replace("write / 4)", "write / 3)", 1))
        old, new = change("lit-share-smaller")
        self.assertEqual(new, old.replace("write / 4)", "write / 5)", 1))
        old, new = change("lit-share-whole")
        self.assertEqual(new, old.replace(", write / 4)", ")", 1))
        old, new = change("lit-count-more")
        self.assertEqual(new.replace("+ 5))", "+ 4))"), old)
        old, new = change("lit-field-swapped")
        self.assertTrue((".v_schar, write" in old and new == old.replace(".v_schar, write", ".d_schar, write", 1)) or (".d_schar, write" in old and new == old.replace(".d_schar, write", ".v_schar, write", 1)), (old, new))
        old, new = change("lit-return-whole")
        self.assertEqual(new, old.replace(">= (write / 4)", ">= write"))
        old, new = change("lit-facts-liveness")
        self.assertEqual(new, old.replace("(-2)", "(-1)"))
        old, new = change("lit-cap-swapped")
        self.assertIn("? (write / 4) : perm(", new)
        old, new = change("lit-cap-share")
        self.assertEqual(new, old.replace("write / 4)", "write / 5)"))
        ghost = [m.edits for m in self.muts("lit-ghost-length")]
        (n, text), = ghost[0].items()
        self.assertEqual(lines[n - 1], "  t__1 := 2")
        self.assertEqual([next(iter(g.values())).strip() for g in ghost], ["t__1 := 3", "t__1 := 1"])
        ends = [next(iter(m.edits.values())) for m in self.muts("lit-search-end")]
        self.assertTrue(all("offset_of(LIT_2()) + " in e for e in ends))
        drops = self.muts("lit-return-row-dropped")
        self.assertTrue(all(len(m.drops) == 1 and not m.edits for m in drops))
        doubled = self.muts("lit-group-row-doubled")
        self.assertTrue(all(m.double_after and not m.edits for m in doubled))
        # a byte of 127 goes down, the others up; a negative byte is written `(-c)`
        changed = [next(iter(m.edits.values())) for m in self.muts("lit-value-changed", "lit_base.vpr", "contracts")]
        self.assertTrue(any(c.endswith("== 1") for c in changed))  # the terminator `== 0` as `== 1`
        # `program_start`'s bytes are the encoder's own: changed only where another method states the literal
        head = self.lines()[:next(i for i, l in enumerate(self.lines()) if l.startswith("// C/C++ function `my_strlen`"))]
        self.assertEqual(lm.generate(head, frozenset({"lit-value-changed"}), "trusted"), [])
        self.assertEqual(len(self.muts("lit-value-changed", scope="trusted")), 11)

    def test_the_audit_cl_classes_change_what_they_say(self):
        # a whole run of return rows (every row of one `return`, or of the end of a body) goes; the offset of a value row, one occurrence, is another literal's; the inserting class keeps the map consistent
        lines = self.lines()
        runs = self.muts("lit-return-run-dropped")
        self.assertEqual(len(runs), 3)
        self.assertTrue(all(len(m.drops) % 3 == 0 and not m.edits for m in runs))
        self.assertEqual(sorted(len(m.drops) for m in self.muts("lit-return-run-dropped", "emitted_recursion.vpr")), [3, 3])
        (n, text), = self.muts("lit-value-offset-literal")[0].edits.items()
        self.assertEqual(text.count("LIT_"), 2)
        self.assertNotEqual(text, lines[n - 1])
        self.assertRegex(text, r"loc\(block_of\(LIT_([0-9]+)\(\)\), offset_of\(LIT_(?!\1\()[0-9]+\(\)\) \+ [0-9]+\)")
        text0, map0 = (self.DATA / "lit_base.vpr").read_text(), (self.DATA / "lit_base.vpr.map").read_text()
        for m in self.muts("lit-return-only-held"):
            self.assertTrue(m.inserts and not m.edits and not m.drops)
            mt, mm = lm.apply(lines, map0, m)
            self.assertEqual(len(mt.split("\n")), len(lines) + len(m.inserts))
            mapped = {int(e.split("\t")[0]) for e in mm.split("\n") if e.strip()}
            checks = {i for i, l in enumerate(mt.split("\n"), start=1) if re.match(r"^\s*(requires|ensures|invariant|assert) ", l)}
            checks0 = {i for i, l in enumerate(lines, start=1) if re.match(r"^\s*(requires|ensures|invariant|assert) ", l)}
            mapped0 = {int(e.split("\t")[0]) for e in map0.split("\n") if e.strip()}
            self.assertEqual(len(checks - mapped), len(checks0 - mapped0), m.desc)  # the prelude's rows have no entry, every inserted row has one
            self.assertGreaterEqual(sum(1 for e in mm.split("\n") if e.strip()), sum(1 for e in map0.split("\n") if e.strip()) + len(m.inserts))  # each inserted row takes the entries of its template
        # the three classes would have caught the three holes of Audit CL: a text that this lint refuses and a lint that reads return rows as uses, or a whole run as optional, or a value row's offset loosely, accepts them
        # (the lint's own twin, `LiteralBlockTests`, holds the cases; here the generators are checked to produce them on the emitter's files)
        self.assertTrue(self.muts("lit-return-run-dropped", "emitted_shared_callers.vpr"))
        self.assertTrue(self.muts("lit-return-only-held", "emitted_equal3_macro.vpr"))

    def test_the_real_lint_refuses_every_literal_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}{suffix}").write_text((self.DATA / f"{name}{suffix}").read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, "--max-per-class", "3", "--seed", "7", "--jobs", "1", str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, "--max-per-class", "3", "--seed", "7", "--jobs", "1", str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())
        for cls in self.CLASSES:
            self.assertIn(cls, out.getvalue())


class RoClassTests(unittest.TestCase):
    """Part C2's read-only classes (record 0075 items 9, 11 and 18; the lint's "Read-only blocks" rules RO1 to RO6): each class generates the mutants it says on the rows of a tagged block and on nothing else, and the real lint refuses
    every one of them (a blind lint does not).  `scripts/testdata/part_c2/emitted_*.vpr` are the emitter's own output (frozen/c2's VIR self-test: `ro_two_blocks`, two blocks and one holder; `ro_table`, three holders and calls in a loop;
    `ro_zero_rest`, `ro_char_high`, `ro_lit_mix2`, `ro_mix_mutable`, `ro_chain`, `ro_strlen_array`, `ro_lend_conflict`, `ro_contract_read`; and the regeneration's `const_array_shared_callers`)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_c2"
    CLASSES = sorted(lm.RO_CLASSES)

    def lines(self, name="emitted_ro_two_blocks.vpr"):
        return (self.DATA / name).read_text().split("\n")

    def muts(self, cls, name="emitted_ro_two_blocks.vpr", scope="contracts"):
        return [m for m in lm.generate(self.lines(name), frozenset({cls}), scope) if m.cls == cls]

    def test_the_classes_are_the_twenty_six_of_part_c2_and_apart_from_the_others(self):
        self.assertEqual(len(self.CLASSES), 26)
        self.assertTrue(lm.RO_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.RO_CLASSES & (lm.OFFSET_CLASSES | lm.CALL_CLASSES | lm.LOOP_CLASSES | lm.TIE_CLASSES | lm.K_CLASSES | lm.SCALAR_TIE_CLASSES | lm.STRING_CLASSES | lm.LIT_CLASSES))
        self.assertEqual(len(lm.LIT_CLASSES), 27)

    def test_each_class_generates_its_mutants_on_the_rows_of_a_tagged_block_only(self):
        # emitted_ro_two_blocks.vpr: two blocks of 4 cells, the holder sum2 (a loop), the entry main (a loop, a call of sum2)
        contracts = {"ro-rest-bound": 0, "ro-block-swapped": 36, "ro-count-less": 18, "ro-count-more": 18, "ro-field-swapped": 12, "ro-group-dropped": 6, "ro-group-row-doubled": 36, "ro-group-row-dropped": 36, "ro-return-row-dropped": 12,
                     "ro-return-run-dropped": 2, "ro-return-share": 12, "ro-return-whole": 4, "ro-share-larger": 18, "ro-share-smaller": 18, "ro-share-whole": 18, "ro-store-added": 4, "ro-tag-doubled": 2, "ro-tag-dropped": 2,
                     "ro-value-changed": 12, "ro-value-moved": 12, "ro-store-expression": 4, "ro-label-renamed": 1, "ro-label-removed": 1, "ro-facts-moved": 1, "ro-group-moved": 2, "ro-clause-value-added": 4}
        trusted = {"ro-rest-bound": 0, "ro-block-swapped": 12, "ro-count-less": 6, "ro-count-more": 6, "ro-field-swapped": 4, "ro-group-dropped": 2, "ro-group-row-doubled": 12, "ro-group-row-dropped": 12, "ro-return-row-dropped": 0,
                   "ro-return-run-dropped": 0, "ro-return-share": 0, "ro-return-whole": 0, "ro-share-larger": 6, "ro-share-smaller": 6, "ro-share-whole": 6, "ro-store-added": 0, "ro-tag-doubled": 2, "ro-tag-dropped": 2,
                   "ro-value-changed": 4, "ro-value-moved": 4, "ro-store-expression": 0, "ro-label-renamed": 0, "ro-label-removed": 0, "ro-facts-moved": 0, "ro-group-moved": 2, "ro-clause-value-added": 0}
        self.assertEqual(sorted(contracts), self.CLASSES)
        for scope, want in (("contracts", contracts), ("trusted", trusted)):
            muts = lm.generate(self.lines(), lm.RO_CLASSES, scope)
            for cls, n in want.items():
                with self.subTest(scope=scope, cls=cls):
                    self.assertEqual(sum(1 for m in muts if m.cls == cls), n)
        # the trusted scope reaches `program_start` (and the tags in its head) only
        lines = self.lines()
        first = next(i for i, l in enumerate(lines, start=1) if l.startswith("method program_start("))
        last = next(i for i in range(first, len(lines)) if lines[i].startswith("// C/C++"))
        for m in lm.generate(lines, lm.RO_CLASSES, "trusted"):
            self.assertTrue(first <= m.line <= last, m.desc)
        # a program with no tagged block has no read-only mutant; a mutable array's rows are no concern (ro_mix_mutable: the store class reaches the tagged block only)
        plain = [l for l in lines if "read-only-global" not in l]
        self.assertEqual(lm.generate(plain, lm.RO_CLASSES, "contracts"), [])
        mix = self.lines("emitted_ro_mix_mutable.vpr")
        for m in lm.generate(mix, frozenset({"ro-store-added"}), "contracts"):
            self.assertIn("GB_T__1", m.desc)
        self.assertEqual(lm.generate((Path(__file__).resolve().parent / "testdata" / "part_s" / "str_offset.vpr").read_text().split("\n"), lm.RO_CLASSES, "contracts"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines = self.lines()

        def change(cls, k=0, name="emitted_ro_two_blocks.vpr"):
            m = self.muts(cls, name)[k]
            (n, text), = m.edits.items()
            return self.lines(name)[n - 1], text

        old, new = change("ro-share-whole")
        self.assertEqual(new, old.replace(", write / 2)", ")", 1))
        old, new = change("ro-share-smaller")
        self.assertEqual(new, old.replace("write / 2)", "write / 3)", 1))
        old, new = change("ro-share-larger")
        self.assertEqual(new, old.replace("write / 2)", "write / 1)", 1))
        old, new = change("ro-count-more")
        self.assertEqual(re.sub(r"\(k < ([0-9]+)\)", lambda x: f"(k < {int(x.group(1)) - 1})", new, count=1), old)
        old, new = change("ro-count-less", 2)
        self.assertEqual(re.sub(r"\(k < ([0-9]+)\)", lambda x: f"(k < {int(x.group(1)) + 1})", new, count=1), old)
        old, new = change("ro-field-swapped")
        self.assertTrue((".v_int, write" in old and new == old.replace(".v_int,", ".d_int,", 1)) or (".d_int, write" in old and new == old.replace(".d_int,", ".v_int,", 1)), (old, new))
        old, new = change("ro-return-whole")
        self.assertEqual(new, old.replace(">= (write / 2)", ">= write"))
        old, new = change("ro-return-share")
        self.assertEqual(new, old.replace("write / 2)", "write / 3)", 1))
        old, new = change("ro-block-swapped")
        self.assertEqual(new.count("GB_"), old.count("GB_"))
        self.assertNotEqual(new, old)
        for cls in ("ro-group-row-dropped", "ro-return-row-dropped", "ro-tag-dropped"):
            self.assertTrue(all(len(m.drops) == 1 and not m.edits for m in self.muts(cls)), cls)
        for cls in ("ro-group-row-doubled", "ro-tag-doubled"):
            self.assertTrue(all(m.double_after and not m.edits for m in self.muts(cls)), cls)
        # a whole run, a whole group
        self.assertTrue(all(len(m.drops) in (3, 6) and not m.edits for m in self.muts("ro-return-run-dropped")))
        self.assertTrue(all(len(m.drops) >= 5 and not m.edits for m in self.muts("ro-group-dropped")))
        # the zero rest is moved one cell down, the cell index one further, a constant another one
        old, new = change("ro-rest-bound", 0, "emitted_ro_zero_rest.vpr")
        self.assertEqual(new, old.replace("((2 <= k)", "((1 <= k)", 1))
        old, new = change("ro-value-moved")
        self.assertRegex(new, r"\.v_int == ")
        self.assertNotEqual(old, new)
        # `program_start`'s constants are the encoder's own: changed only where another method states the block
        trusted = self.muts("ro-value-changed", scope="trusted")
        self.assertEqual(len(trusted), 4)
        zero = self.lines("emitted_ro_zero_rest.vpr")
        self.assertEqual(lm.generate(zero, frozenset({"ro-value-changed"}), "trusted"), [])

    def test_the_store_class_inserts_a_store_and_keeps_the_map_consistent(self):
        text0, map0 = (self.DATA / "emitted_ro_table.vpr").read_text(), (self.DATA / "emitted_ro_table.vpr.map").read_text()
        lines = text0.split("\n")
        stores = self.muts("ro-store-added", "emitted_ro_table.vpr")
        self.assertEqual(len(stores), 3)
        for m in stores:
            self.assertTrue(m.inserts and not m.edits and not m.drops)
            mt, mm = lm.apply(lines, map0, m)
            self.assertEqual(len(mt.split("\n")), len(lines) + 1)
            (after, ins, _t), = m.inserts
            self.assertRegex(ins, r"^\s+loc\(block_of\(ga_T__0\), offset_of\(ga_T__0\) \+ 0\)\.v_int := 0$")
            self.assertEqual(mt.split("\n")[after], ins)
            self.assertEqual(sum(1 for e in mm.split("\n") if e.strip()), sum(1 for e in map0.split("\n") if e.strip()))

    def test_the_audit_cl3_classes_change_what_they_say_and_apply_cleanly(self):
        # B1: the label and its goto renamed (or the label removed) and the return run dropped; S1: a tied temporary and a store through an expression over it; S2: a facts row or a group moved by permuting the
        # texts of its own lines (the map stays aligned); S3: a value row added behind a group
        name = "emitted_ro_chain.vpr"
        text0, map0 = (self.DATA / name).read_text(), (self.DATA / (name + ".map")).read_text()
        lines = text0.split("\n")
        for m in self.muts("ro-label-renamed", name):
            self.assertEqual(sorted(l.strip() for l in m.edits.values()), ["goto l_fin"] * (len(m.edits) - 1) + ["label l_fin"])
            self.assertEqual(len(m.drops), 3)
        for m in self.muts("ro-label-removed", name):
            self.assertEqual(len(m.drops), 4)
            self.assertTrue(any(lines[n - 1] == "  label l_end" for n in m.drops))
        for m in self.muts("ro-store-expression", name):
            (a, t1, _x), (b, t2, _y) = m.inserts
            self.assertEqual(a, b)
            self.assertRegex(t1, r"^\s+t__ro := loc\(block_of\(ga_K__0\), offset_of\(ga_K__0\) \+ 0\)$")
            self.assertRegex(t2, r"^\s+loc\(block_of\(t__ro\), offset_of\(t__ro\) \+ 0\)\.v_int := 0$")
            mt, mm = lm.apply(lines, map0, m)
            self.assertEqual(len(mt.split("\n")), len(lines) + 2)
        for m in self.muts("ro-facts-moved", name):
            self.assertEqual(sorted(m.edits.values()), sorted(lines[n - 1] for n in m.edits))
            self.assertEqual(len(m.edits), 1 + 6)  # the facts row and K's six group rows
            self.assertFalse(m.drops or m.inserts)
        for m in self.muts("ro-clause-value-added", name):
            (after, ins, t), = m.inserts
            self.assertRegex(ins, r"^\s+(requires|ensures) loc\(GB_K__0\(\), 0\)\.v_int == 8$")
            self.assertEqual(after, t)
        self.assertTrue(self.muts("ro-group-moved", "emitted_ro_two_blocks.vpr"))
        for m in self.muts("ro-group-moved", "emitted_ro_two_blocks.vpr"):
            self.assertEqual(sorted(m.edits.values()), sorted(self.lines("emitted_ro_two_blocks.vpr")[n - 1] for n in m.edits))
        # a one-block program has no group to move in `program_start`, a program without a holder's body has nothing to rename
        self.assertEqual(self.muts("ro-group-moved", "emitted_ro_chain.vpr"), [])
        self.assertEqual(self.muts("ro-group-moved", "emitted_ro_zero_rest.vpr"), [])

    def test_the_real_lint_refuses_every_read_only_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for f in sorted(self.DATA.glob("emitted_*")):
                (corpus / f.name).write_text(f.read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, "--max-per-class", "3", "--seed", "7", "--jobs", "1", str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, "--max-per-class", "3", "--seed", "7", "--jobs", "1", str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())
        for cls in self.CLASSES:
            self.assertIn(cls, out.getvalue())


class ChClassTests(unittest.TestCase):
    """Part H's character-buffer classes (record 0075 item 16; the lint's counted `malloc` and `calloc` views of a character element, the zero row of `calloc`): each class changes one thing of a trusted view, the real lint refuses every
    mutant and a blind one does not.  `scripts/testdata/part_h/emitted_*` are the emitter's output (the VIR self-test's `st_*` cases and the regeneration's `heap_char_*` tests)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_h"
    CLASSES = sorted(lm.CH_CLASSES)

    def lines(self, name):
        return (self.DATA / name).read_text().split("\n")

    def muts(self, cls, name):
        return [m for m in lm.generate(self.lines(name), frozenset({cls}), "trusted") if m.cls == cls]

    def test_the_classes_are_the_eleven_of_part_h_and_apart_from_the_others(self):
        self.assertEqual(len(self.CLASSES), 11)
        self.assertTrue(lm.CH_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.CH_CLASSES & (lm.RO_CLASSES | lm.LIT_CLASSES | lm.STRING_CLASSES | lm.OFFSET_CLASSES | lm.CALL_CLASSES))
        self.assertEqual(len(lm.RO_CLASSES), 26)

    def test_each_class_generates_its_mutants_on_the_views_of_a_character_element_only(self):
        # emitted_st_hc_calloc_schar_roundtrip.vpr: one counted calloc view of `signed char` and the whole-block free view; emitted_st_hc_malloc_uchar_roundtrip.vpr: one counted malloc view of `unsigned char` and a free view
        calloc, malloc = "emitted_st_hc_calloc_schar_roundtrip.vpr", "emitted_st_hc_malloc_uchar_roundtrip.vpr"
        for cls in self.CLASSES:
            with self.subTest(cls=cls):
                if cls in ("ch-zero-in-malloc", "ch-tag-zero-claimed"):
                    self.assertEqual((len(self.muts(cls, calloc)), len(self.muts(cls, malloc))), (0, 1))
                elif cls == "ch-free-name-char":
                    self.assertEqual((len(self.muts(cls, calloc)), len(self.muts(cls, malloc))), (1, 1))
                else:
                    self.assertEqual((len(self.muts(cls, calloc)), len(self.muts(cls, malloc))), (1, 0))
        plain = (Path(__file__).resolve().parent / "testdata" / "heap_views" / "malloc_counted_int.vpr").read_text().split("\n")
        self.assertEqual(lm.generate(plain, lm.CH_CLASSES, "trusted"), [])

    def test_a_mutant_changes_only_what_its_class_says(self):
        name = "emitted_st_hc_calloc_schar_roundtrip.vpr"
        lines = self.lines(name)

        def change(cls):
            m, = self.muts(cls, name)
            (n, text), = m.edits.items()
            return lines[n - 1], text, m

        old, new, _ = change("ch-zero-dropped")
        self.assertEqual(new[:-1] + ZERO_SCHAR + ")", old)
        old, new, _ = change("ch-zero-widened")
        self.assertEqual(new.replace("(k < (p_n__0 + 1))", "(k < p_n__0)"), old)
        old, new, _ = change("ch-zero-narrowed")
        self.assertEqual(new.replace("(1 <= k)", "(0 <= k)"), old)
        old, new, _ = change("ch-zero-value")
        self.assertEqual(new.replace("v_schar == 1", "v_schar == 0"), old)
        old, new, _ = change("ch-zero-flag-dropped")
        self.assertEqual(old.count("d_schar"), new.count("d_schar") + 1)
        old, new, _ = change("ch-zero-doubled")
        self.assertEqual(new.count("v_schar == 0"), 2)
        old, new, m = change("ch-zero-outside")
        (after, ins, _t), = m.inserts
        self.assertTrue(ins.startswith("  ensures (forall k: Int ::"))
        self.assertNotIn("v_schar == 0", new)
        old, new, _ = change("ch-tag-type-swapped")
        self.assertIn("unsigned char", new)
        self.assertNotIn("an array of `signed char`", new)
        m, = self.muts("ch-free-name-char", name)
        (n, text), = m.edits.items()
        self.assertIn("the whole block of `char` elements", text)
        m, = self.muts("ch-zero-in-malloc", "emitted_st_hc_malloc_uchar_roundtrip.vpr")
        (n, text), = m.edits.items()
        self.assertEqual(text.count("v_uchar == 0"), 1)
        m, = self.muts("ch-tag-zero-claimed", "emitted_st_hc_malloc_uchar_roundtrip.vpr")
        (n, text), = m.edits.items()
        self.assertTrue(text.endswith(", every element zero"))

    def test_the_real_lint_refuses_every_character_view_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for f in sorted(self.DATA.glob("emitted_*")):
                (corpus / f.name).write_text(f.read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "trusted", "--classes", classes, "--expect-refused", classes, "--max-per-class", "2", "--seed", "3", "--jobs", "1", str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "trusted", "--classes", classes, "--expect-refused", classes, "--max-per-class", "2", "--seed", "3", "--jobs", "1", str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())
        for cls in self.CLASSES:
            self.assertIn(cls, out.getvalue())


class AvClassTests(unittest.TestCase):
    """HL B1 and B2: the array views' classes act on the counted `malloc`/`calloc` views and the whole-block `free` view of ANY element (the six wider types of `testdata/heap_views` as well as the characters of
    `testdata/part_h`): one row's grouping (`av-ante-regrouped`, `av-conseq-regrouped`, `av-wf-regrouped`) or one reason of a counted `malloc` view (`av-tag-*`) changed.  The real lint refuses every mutant;
    a blind one (and the lint of Re-read HL, which compared through `norm_viper` and read no `malloc` reason) does not."""

    PART_H = Path(__file__).resolve().parent / "testdata" / "part_h"
    VIEWS = Path(__file__).resolve().parent / "testdata" / "heap_views"
    CLASSES = sorted(lm.AV_CLASSES)

    def muts(self, cls, path):
        return [m for m in lm.generate(path.read_text().split("\n"), frozenset({cls}), "trusted") if m.cls == cls]

    def test_the_classes_are_the_seven_of_hl_and_apart_from_the_others(self):
        self.assertEqual(len(self.CLASSES), 7)
        self.assertTrue(lm.AV_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.AV_CLASSES & (lm.CH_CLASSES | lm.RO_CLASSES | lm.LIT_CLASSES | lm.STRING_CLASSES | lm.OFFSET_CLASSES | lm.CALL_CLASSES))
        self.assertEqual(len(lm.CH_CLASSES), 11)

    def test_each_class_generates_on_the_views_of_every_element_type(self):
        calloc = self.PART_H / "emitted_st_hc_calloc_uchar_zero_read.vpr"
        counted_int = self.VIEWS / "malloc_counted_size_t.vpr"
        self_test_int = self.VIEWS / "array_rows.vpr"
        got = {cls: (len(self.muts(cls, calloc)), len(self.muts(cls, counted_int)), len(self.muts(cls, self_test_int))) for cls in self.CLASSES}
        # (a calloc view of uchar, the encoder's malloc view of int, the self-test's malloc view of int); each file has one free view
        self.assertEqual(got["av-wf-regrouped"], (2, 2, 2))
        self.assertEqual(got["av-ante-regrouped"], (7, 6, 6))
        self.assertEqual(got["av-conseq-regrouped"], (1, 0, 0))
        self.assertEqual((got["av-tag-type"], got["av-tag-size"], got["av-tag-record"], got["av-tag-tail"]),
                         ((0, 1, 1), (0, 1, 0), (0, 1, 0), (0, 1, 0)))

    def test_a_mutant_changes_only_what_its_class_says(self):
        path = self.VIEWS / "malloc_counted_size_t.vpr"
        lines = path.read_text().split("\n")
        for cls in ("av-ante-regrouped", "av-wf-regrouped"):
            for m in self.muts(cls, path):
                (n, text), = m.edits.items()
                self.assertNotEqual(lines[n - 1], text)
                # the same tokens in the same order: only the parentheses moved
                self.assertEqual(re.sub(r"[\s()]", "", lines[n - 1]), re.sub(r"[\s()]", "", text), cls)
        m, = self.muts("av-tag-size", path)
        (n, text), = m.edits.items()
        self.assertIn("(1 bytes each)", text)
        m, = self.muts("av-tag-tail", path)
        (n, text), = m.edits.items()
        self.assertTrue(text.endswith("elements, every element owned (decision 0065 item 17)"))
        m, = self.muts("av-tag-type", path)
        (n, text), = m.edits.items()
        self.assertIn("an array of signed char (", text)

    def test_the_real_lint_refuses_every_array_view_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for f in ("emitted_st_hc_calloc_uchar_zero_read.vpr", "emitted_st_hc_malloc_uchar_roundtrip.vpr", "emitted_heap_char_borrow_range.vpr"):
                for suffix in ("", ".map"):
                    (corpus / (f + suffix)).write_text((self.PART_H / (f + suffix)).read_text())
            for f in ("array_rows.vpr", "malloc_counted_size_t.vpr"):
                for suffix in ("", ".map"):
                    (corpus / (f + suffix)).write_text((self.VIEWS / (f + suffix)).read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "trusted", "--classes", classes, "--expect-refused", classes, "--max-per-class", "3", "--seed", "3", "--jobs", "1", str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "trusted", "--classes", classes, "--expect-refused", classes, "--max-per-class", "3", "--seed", "3", "--jobs", "1", str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())
        for cls in self.CLASSES:
            self.assertIn(cls, out.getvalue())


class TgClassTests(unittest.TestCase):
    """Question 654: the grouping classes rotate ONE node of ONE clause of a bodiless method (a structure allocation, an array copy, a typed view, any other): the tokens keep their order and the formula changes.
    The real lint refuses every mutant; a blind one does not (nor does the lint of Commit 8, which compared these rows through `norm_viper`)."""

    DATA = Path(__file__).resolve().parent / "testdata"
    CLASSES = sorted(lm.TG_CLASSES)
    FILES = {"tg-alloc-struct": "part_e/matrix_member_alloc.vpr", "tg-copy-arr": "part_e/real_scopy_symbolic.vpr", "tg-view": "part_d/heap_owns_block_contract.vpr",
             "tg-trusted-other": "lint_step/real_five_global_shapes_g2.vpr"}

    def muts(self, cls, name):
        return [m for m in lm.generate((self.DATA / name).read_text().split("\n"), frozenset({cls}), "trusted") if m.cls == cls]

    def test_the_classes_are_the_four_of_question_654_and_apart_from_the_others(self):
        self.assertEqual(self.CLASSES, ["tg-alloc-struct", "tg-copy-arr", "tg-trusted-other", "tg-view"])
        self.assertTrue(lm.TG_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.TG_CLASSES & (lm.AV_CLASSES | lm.CH_CLASSES | lm.RO_CLASSES | lm.LIT_CLASSES | lm.STRING_CLASSES | lm.OFFSET_CLASSES | lm.CALL_CLASSES))

    def test_a_rotation_changes_only_the_grouping(self):
        for cls, name in self.FILES.items():
            lines = (self.DATA / name).read_text().split("\n")
            ms = self.muts(cls, name)
            self.assertGreater(len(ms), 3, cls)
            for m in ms:
                (n, text), = m.edits.items()
                self.assertNotEqual(lines[n - 1], text, (cls, n))
                self.assertEqual(re.sub(r"[\s()]", "", lines[n - 1]), re.sub(r"[\s()]", "", text), (cls, n))

    def test_a_rotation_changes_the_formula(self):
        # `((A && B) ==> C)` is `(A && (B ==> C))` after the rotation: the operators differ, so the two are not the same formula
        got = lm.tg_rotations("((0 <= k) && (k < n)) ==> C")
        self.assertEqual([n for _w, n in got], ["(0 <= k) && ((k < n) ==> C)"])
        self.assertEqual([n for _w, n in lm.tg_rotations("(res == null) || ((a && b) && c)")], ["((res == null) || (a && b)) && c"])
        # the same operator twice is associativity: no mutant
        self.assertEqual(lm.tg_rotations("((a && b) && c)"), [])

    def test_a_class_acts_on_its_family_of_methods_only(self):
        for cls, name in self.FILES.items():
            lines = (self.DATA / name).read_text().split("\n")
            meths = {m.line: m for m in lm.methods_of(lines)}
            for m in self.muts(cls, name):
                owner = max((x for x in meths.values() if x.line <= m.line), key=lambda x: x.line)
                self.assertEqual(lm.tg_class_of(owner.name), cls, (cls, owner.name))

    def test_the_real_lint_refuses_every_grouping_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES.values():
                f = Path(name).name
                for suffix in ("", ".map"):
                    (corpus / (f + suffix)).write_text((self.DATA / (name + suffix)).read_text())
            classes = ",".join(self.CLASSES)
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "trusted", "--classes", classes, "--expect-refused", classes, "--max-per-class", "6", "--seed", "3", "--jobs", "1", str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "trusted", "--classes", classes, "--expect-refused", classes, "--max-per-class", "6", "--seed", "3", "--jobs", "1", str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())
        for cls in self.CLASSES:
            self.assertIn(cls, out.getvalue())


class ArgClassTests(unittest.TestCase):
    """Part M's classes (record 0075 items 17 and 18; the lint's "The entry's arguments" rules D, P, E, A, B and S): each class generates the mutants it says on `program_start`'s thirteen rows, its head, the declaration of `ARGV_LIVE`,
    the entry's call, amount and use rows, and on nothing else, and the real lint refuses every one (the control `arg-live-comment`, the word in a comment, it does not).  `scripts/testdata/part_m_args/` holds the encoder's own output (the
    Part M tests' Viper and the VIR self-test's `ma_*` cases): `argv_loop`, `argv_globals`, `argv_nullptr`, `argv_pass`, `argv_offset`, `argv_store`, `argv_lit` (eight programs, seven with the entry's arguments) and `argv_noargs` (none).
    The rows and the one call are the SOUNDNESS pins of item 17 (Audit M0 should-fix 7): `arg-call-doubled`, `arg-call-moved` and `arg-call-actuals` are counted classes, with their ablation twins in `EntryArgsTests`."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_m_args"
    CLASSES = sorted(lm.ARG_CLASSES)
    FILES = sorted(p.name for p in DATA.glob("argv_*.vpr"))
    TRUSTED = {"arg-argc-bound": 21, "arg-axiom-added": 8, "arg-clause-between": 364, "arg-clause-head": 28, "arg-count-long": 35, "arg-count-short": 35, "arg-decl-added": 1, "arg-decl-doubled": 7, "arg-decl-dropped": 7, "arg-decl-moved": 7, "arg-decl-type": 21,
               "arg-disjunct-no-entry": 1, "arg-extra-function": 8, "arg-head-formal-added": 7, "arg-head-formal-dropped": 14, "arg-head-formal-type": 14, "arg-head-renamed": 7, "arg-live-all": 7, "arg-live-block": 14,
               "arg-live-comment": 8, "arg-live-elsewhere": 7, "arg-live-field": 35, "arg-nonnull-reach": 14, "arg-null-row": 21, "arg-row-doubled": 91, "arg-row-dropped": 91, "arg-row-moved": 84, "arg-row-regrouped": 63,
               "arg-share-other": 28, "arg-share-whole": 21}
    CONTRACTS = {**TRUSTED, "arg-amt-assign-doubled": 7, "arg-amt-assign-dropped": 7, "arg-amt-assign-moved": 7, "arg-amt-assign-other": 21, "arg-amt-decl-doubled": 7, "arg-amt-decl-dropped": 7, "arg-call-actuals": 35,
                 "arg-call-doubled": 8, "arg-call-dropped": 7, "arg-call-moved": 7, "arg-disjunct-and": 19, "arg-disjunct-contract": 16, "arg-disjunct-crafted": 19, "arg-disjunct-guard": 19, "arg-disjunct-negated": 19,
                 "arg-disjunct-order": 14, "arg-disjunct-other-var": 19, "arg-disjunct-second-statement": 19, "arg-entry-formal": 28, "arg-live-assume": 7, "arg-live-value": 7}

    def lines(self, name="argv_loop.vpr"):
        return (self.DATA / name).read_text().split("\n")

    def muts(self, cls, name="argv_loop.vpr", scope="contracts"):
        return [m for m in lm.generate(self.lines(name), frozenset({cls}), scope) if m.cls == cls]

    def test_the_classes_are_the_fifty_one_of_part_m_and_apart_from_the_others(self):
        self.assertEqual(len(self.CLASSES), 51)
        self.assertTrue(lm.ARG_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.ARG_CLASSES & (lm.TG_CLASSES | lm.AV_CLASSES | lm.CH_CLASSES | lm.RO_CLASSES | lm.LIT_CLASSES | lm.STRING_CLASSES | lm.OFFSET_CLASSES | lm.CALL_CLASSES | lm.LOOP_CLASSES))
        self.assertEqual(lm.CONTROLS & lm.ARG_CLASSES, {"arg-live-comment"})
        self.assertEqual(sorted(self.CONTRACTS), self.CLASSES)

    def test_each_class_generates_its_mutants_on_the_corpus(self):
        self.assertEqual(len(self.FILES), 8)
        for scope, want in (("trusted", self.TRUSTED), ("contracts", self.CONTRACTS)):
            got: dict[str, int] = {}
            for name in self.FILES:
                for m in lm.generate(self.lines(name), lm.ARG_CLASSES, scope):
                    got[m.cls] = got.get(m.cls, 0) + 1
            self.assertEqual(got, want, scope)

    def test_a_program_without_the_entry_arguments_has_none_of_the_entry_classes(self):
        got = {m.cls for m in lm.generate(self.lines("argv_noargs.vpr"), lm.ARG_CLASSES, "contracts")}
        self.assertEqual(got, {"arg-decl-added", "arg-extra-function", "arg-axiom-added", "arg-disjunct-no-entry", "arg-live-comment"})
        # and the text of an older program has the same five (its use rows have the shape that `arg-disjunct-no-entry` reads)
        old = (Path(__file__).resolve().parent / "testdata" / "part_s" / "str_offset.vpr").read_text().split("\n")
        self.assertEqual({m.cls for m in lm.generate(old, lm.ARG_CLASSES, "contracts")}, {"arg-decl-added", "arg-extra-function", "arg-axiom-added", "arg-disjunct-no-entry", "arg-live-comment"})

    def test_the_trusted_scope_never_reaches_the_entrys_body(self):
        lines = self.lines()
        body = next(i for i, l in enumerate(lines, start=1) if l.startswith("method f_main__0("))
        for m in lm.generate(lines, lm.ARG_CLASSES, "trusted"):
            latest = [*m.edits, *m.drops, m.double_after] + ([min(a for a, _t, _x in m.inserts)] if m.inserts else [])
            self.assertLess(max(latest), body, m.desc)

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines = self.lines()
        rows = [i for i, l in enumerate(lines, start=1) if l.startswith("  ensures ") and i < next(j for j, x in enumerate(lines, start=1) if x.startswith("method f_main__0("))][-13:]
        self.assertEqual(len(rows), 13)
        # a row class acts on one of the thirteen rows, a swap on two adjacent ones
        for cls in ("arg-row-dropped", "arg-row-doubled", "arg-row-regrouped", "arg-share-whole", "arg-share-other", "arg-count-short", "arg-count-long", "arg-argc-bound", "arg-null-row", "arg-nonnull-reach", "arg-live-all", "arg-live-block", "arg-live-field"):
            for m in self.muts(cls, scope="trusted"):
                self.assertTrue(m.line in rows, (cls, m.desc))
        moved = self.muts("arg-row-moved")
        self.assertEqual(len(moved), 12)
        for k, m in enumerate(moved):
            self.assertEqual(m.edits, {rows[k]: lines[rows[k + 1] - 1], rows[k + 1]: lines[rows[k] - 1]})
        whole = self.muts("arg-share-whole")
        self.assertEqual([lines[m.line - 1].count("write / 2") - next(iter(m.edits.values())).count("write / 2") for m in whole], [1, 1, 1])
        short = self.muts("arg-count-short")
        for m in short:
            (n, text), = m.edits.items()
            self.assertIn("p_argc__0 + 1", lines[n - 1])
            self.assertEqual(text, lines[n - 1].replace("(p_argc__0 + 1)", "p_argc__0", 1))
        # a regrouping keeps the tokens in their order
        for m in self.muts("arg-row-regrouped"):
            (n, text), = m.edits.items()
            self.assertEqual(re.sub(r"[\s()]", "", text), re.sub(r"[\s()]", "", lines[n - 1]))
            self.assertNotEqual(text, lines[n - 1])
        # the declaration classes act on the declaration, the call classes on the call, the amount classes on the amount
        decl = next(i for i, l in enumerate(lines, start=1) if "function ARGV_LIVE" in l)
        self.assertEqual([m.drops for m in self.muts("arg-decl-dropped")], [{decl}])
        self.assertEqual([m.double_after for m in self.muts("arg-decl-doubled")], [decl])
        call = next(i for i, l in enumerate(lines, start=1) if l == "  program_start(p_argc__0, p_argv__1)")
        amt = next(i for i, l in enumerate(lines, start=1) if l.strip() == "amt_0 := write / 2")
        self.assertEqual(amt, call + 1)
        self.assertEqual([m.drops for m in self.muts("arg-call-dropped")], [{call}])
        self.assertEqual([next(iter(m.edits.values())).strip() for m in self.muts("arg-call-actuals")], ["program_start(p_argv__1, p_argc__0)", "program_start(p_argc__0, v_argv__1)", "program_start(0, p_argv__1)",
                                                                                                          "program_start(p_argc__0, null)", "program_start(p_argc__0, p_argc__0)"])
        self.assertEqual([m.edits for m in self.muts("arg-call-moved")], [{call: lines[amt - 1], amt: lines[call - 1]}])
        self.assertEqual([next(iter(m.edits.values())).strip() for m in self.muts("arg-amt-assign-other")], ["amt_0 := write", "amt_0 := write / 3", "amt_0 := none"])
        # the second call classes: one in the entry and one in another method (the corpus file that has a second bodied method)
        doubled = self.muts("arg-call-doubled", "argv_pass.vpr")
        self.assertEqual(len(doubled), 2)
        # a use row's mutants keep the row's guard (the pointer) and change one thing
        for m in self.muts("arg-disjunct-other-var"):
            (n, text), = m.edits.items()
            self.assertIn("ARGV_LIVE(block_of(null))", text)
            self.assertEqual(text.replace("ARGV_LIVE(block_of(null))", "").count("ARGV_LIVE"), 0)
        for m in self.muts("arg-disjunct-second-statement"):
            (n, text), = m.edits.items()
            self.assertEqual(text, lines[n - 1] + " t__0 := 0")
        # the insertion classes keep the map consistent: each inserted row takes the entries of its template
        text0, map0 = (self.DATA / "argv_loop.vpr").read_text(), (self.DATA / "argv_loop.vpr.map").read_text()
        for m in self.muts("arg-live-elsewhere"):
            mt, mm = lm.apply(lines, map0, m)
            self.assertEqual(len(mt.split("\n")), len(lines) + len(m.inserts))
            mapped = {int(e.split("\t")[0]) for e in mm.split("\n") if e.strip()}
            self.assertIn(m.inserts[3][0] + 4, mapped)  # the `ensures` row (the fourth inserted line) takes the entries of row 13

    def test_the_stray_clause_classes_are_the_hole_of_audit_ml_b1(self):
        """`arg-clause-head` and `arg-clause-between` add a clause that names neither formal nor `ARGV_LIVE`: in the four corpus programs with neither globals nor literals the head mutants that are `ensures` rows are
        CLEAN when the account of `program_start`'s clauses (`lint_entry_account`) is ablated (the hole), and refused by it."""
        import lint_viper as lv
        from unittest import mock
        for name in ("argv_loop.vpr", "argv_pass.vpr", "argv_offset.vpr", "argv_nullptr.vpr"):
            lines, map0 = self.lines(name), (self.DATA / f"{name}.map").read_text()
            heads = self.muts("arg-clause-head", name)
            self.assertEqual(len(heads), 4, name)
            head = next(i for i, l in enumerate(lines, start=1) if l.startswith("method program_start("))
            for m in heads:
                self.assertEqual([a for a, _t, _x in m.inserts], [head], m.desc)
                self.assertNotRegex(m.inserts[0][1], r"p_arg[cv]__|ARGV_LIVE")
                mt, mm = lm.apply(lines, map0, m)
                real = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                self.assertTrue([p for p in real if "that no rule reads" in p and p.split(":")[1] == str(head + 1)], (name, m.desc, real))
                if m.inserts[0][1].startswith("  ensures"):
                    with mock.patch.object(lv, "lint_entry_account", lambda *a, **k: None):
                        self.assertEqual(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), [], (name, m.desc))
            between = self.muts("arg-clause-between", name)
            self.assertEqual(len(between), 52, name)
            for m in between:
                mt, mm = lm.apply(lines, map0, m)
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.desc))

    def test_the_real_lint_refuses_every_part_m_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}{suffix}").write_text((self.DATA / f"{name}{suffix}").read_text())
            for scope in ("trusted", "contracts"):
                # a class asked for by name must run in the scope, so each scope is asked for its own classes
                mine = [c for c in self.CLASSES if c in (self.TRUSTED if scope == "trusted" else self.CONTRACTS)]
                classes = ",".join(mine)
                expect = ",".join(c for c in mine if c not in lm.CONTROLS)
                out = io.StringIO()
                with contextlib.redirect_stdout(out):
                    real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", scope, "--classes", classes, "--expect-refused", expect, "--max-per-class", "3", "--seed", "5", "--jobs", "1", str(corpus)])
                    accept = write_lint(Path(tmp), f"accept-{scope}", ACCEPT)
                    blind = lm.run(["--new", str(accept), "--scope", scope, "--classes", classes, "--expect-refused", expect, "--max-per-class", "3", "--seed", "5", "--jobs", "1", str(corpus)])
                self.assertEqual(real, 0, (scope, out.getvalue()))
                self.assertEqual(blind, 1, (scope, out.getvalue()))
                for cls in (self.TRUSTED if scope == "trusted" else self.CONTRACTS):
                    self.assertIn(cls, out.getvalue())
                # the control is clean under the real lint: the word in a comment is not code
                self.assertRegex(out.getvalue(), r"arg-live-comment\s+\d+\s+\d+\s+0\s+\(control\)")

class HeldClassTests(unittest.TestCase):
    """Question 657's classes (record 0075 item 9, "Amended in session 7"; the lint's "The snapshots of a place beside a held group"): each class changes one snapshot of the new form in one way (a term dropped, doubled, with another
    share, another group's block, another place, a changed condition or else arm, two terms swapped, a term for a group the loop does not carry), on the corpus `testdata/held_snapshots/`, and the real lint refuses every mutant;
    with the exactness check ablated every one of them is accepted (the classes are not vacuous)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "held_snapshots"
    FILES = sorted(p.name for p in DATA.glob("snap_*.vpr"))
    COUNTS = {"held-term-dropped": 20, "held-term-doubled": 20, "held-share-changed": 60, "held-block-other": 20, "held-place-other": 20, "held-cond-changed": 32, "held-else-changed": 20, "held-order-swapped": 2, "held-term-extra": 18}

    def all_mutants(self, scope="contracts"):
        out = []
        for name in self.FILES:
            lines = (self.DATA / name).read_text().split("\n")
            out += [(name, lines, m) for m in lm.generate(lines, lm.HELD_CLASSES, scope)]
        return out

    def test_the_classes_and_their_counts(self):
        self.assertEqual(sorted(lm.HELD_CLASSES), sorted(self.COUNTS))
        self.assertFalse(lm.HELD_CLASSES & lm.ARG_CLASSES)
        self.assertEqual(len(lm.ARG_CLASSES), 51)
        self.assertEqual(lm.CONTROLS & lm.HELD_CLASSES, set())
        got: dict[str, int] = {}
        for _n, _l, m in self.all_mutants():
            got[m.cls] = got.get(m.cls, 0) + 1
        self.assertEqual(got, self.COUNTS)
        self.assertEqual(self.all_mutants("trusted"), [])  # the snapshots stand in a method's body

    def test_a_mutant_changes_one_snapshot_line_and_nothing_else(self):
        for name, lines, m in self.all_mutants():
            (n, text), = m.edits.items()
            self.assertEqual((m.drops, m.double_after, m.inserts), (set(), 0, []))
            self.assertRegex(lines[n - 1], r"^\s*k[lvd]_[\w$']+ := .* - \(")
            self.assertNotEqual(text, lines[n - 1])
            self.assertEqual(text.split(" := ")[0], lines[n - 1].split(" := ")[0])

    def test_the_real_lint_refuses_every_mutant_and_the_lint_without_the_exactness_check_accepts_them(self):
        import contextlib
        import lint_viper as lv
        from unittest import mock
        by_file: dict[str, list] = {}
        for name, lines, m in self.all_mutants():
            by_file.setdefault(name, []).append((lines, m))
        total = 0
        for name, items in by_file.items():
            map_text = (self.DATA / f"{name}.map").read_text()
            for lines, m in items:
                mt, mm = lm.apply(lines, map_text, m)
                real = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                (n, _t), = m.edits.items()
                self.assertTrue([p for p in real if int(p.split(":")[1]) == n], (name, m.cls, m.desc, [p[:120] for p in real]))
                with mock.patch.object(lv, "_held_snapshot_problem", lambda rhs, expected: False):
                    ablated = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                self.assertEqual(ablated, [], (name, m.cls, m.desc, [p[:120] for p in ablated]))
                total += 1
        self.assertEqual(total, sum(self.COUNTS.values()))


class LendClassTests(unittest.TestCase):
    """Question 668's classes (record 0075 item 9, "Amended in session 9"; the lint's "The lends of a formal's place beside a held group"): each class changes one lend amount of the new form in one way (a term dropped, doubled, with another
    share, another group's block, another place or other bounds, a changed condition or else arm, two terms swapped, a term for a group the method does not hold, the `-` a `+`, the head dropped, the chain under a subtraction,
    followed by one or compared; a chain replaced by its plain `perm` beside another chain of the place, the printer's parentheses dropped before a `/`, a division appended to a bare chain), on the corpus `testdata/q668_lends/`, and the real lint refuses every mutant at its line; with the check that the class is about ablated none of the sampled mutants is refused by the rule."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q668_lends"
    FILES = sorted(p.name for p in DATA.glob("lend_*.vpr"))
    SAMPLE = ("lend_cell_ro.vpr", "lend_cell_ro_lit.vpr", "lend_cell_two_lit.vpr", "lend_range_lit.vpr", "lend_reads_char_lit.vpr", "lend_reads_cell_ro.vpr", "lend_range_to_reads_lit.vpr", "lend_member_lit.vpr")
    COUNTS = {"lend-term-dropped": 4, "lend-term-doubled": 168, "lend-share-changed": 504, "lend-block-other": 168, "lend-place-other": 280, "lend-head-other": 166, "lend-cond-changed": 504, "lend-else-changed": 168,
              "lend-order-swapped": 2, "lend-term-extra": 166, "lend-op-plus": 166, "lend-term-alone": 166, "lend-negated": 166, "lend-trailing-sub": 166, "lend-compared": 166, "lend-bound-changed": 208,
              "lend-perm-bare": 145, "lend-paren-dropped": 9, "lend-div-appended": 12}

    def all_mutants(self, scope="contracts", names=None):
        out = []
        for name in names or self.FILES:
            lines = (self.DATA / name).read_text().split("\n")
            out += [(name, lines, m) for m in lm.generate(lines, lm.LEND_CLASSES, scope)]
        return out

    def test_the_classes_and_their_counts(self):
        self.assertEqual(sorted(lm.LEND_CLASSES), sorted(self.COUNTS))
        self.assertFalse(lm.LEND_CLASSES & (lm.ARG_CLASSES | lm.HELD_CLASSES))
        self.assertEqual(lm.CONTROLS & lm.LEND_CLASSES, set())
        self.assertEqual(len(lm.CLASSES), len(set(lm.CLASSES)))
        self.assertEqual(lm.CLASSES[-len(lm.LEND_CLASSES):], tuple(sorted(lm.LEND_CLASSES, key=lm.CLASSES.index)))
        got: dict[str, int] = {}
        for _n, _l, m in self.all_mutants():
            got[m.cls] = got.get(m.cls, 0) + 1
        self.assertEqual(got, self.COUNTS)
        self.assertEqual(self.all_mutants("trusted"), [])  # the amounts stand in a method's body

    def test_a_mutant_changes_one_amount_on_one_line_and_nothing_else(self):
        for name, lines, m in self.all_mutants():
            (n, text), = m.edits.items()
            self.assertEqual((m.drops, m.double_after, m.inserts), (set(), 0, []))
            self.assertIn("? (write", lines[n - 1])
            self.assertNotEqual(text, lines[n - 1])
            self.assertEqual(m.line, n)
            self.assertFalse(lines[n - 1].lstrip().startswith(("requires", "ensures", "invariant", "//")))

    def test_a_chain_with_every_term_dropped_is_the_plain_lend_and_is_no_mutant(self):
        # the plain `perm(..)` is what the lowering writes for a place that is not a formal's (and wrote for a formal's before question 668): the class never takes the last term
        for name, lines, m in self.all_mutants():
            if m.cls == "lend-term-dropped":
                (n, text), = m.edits.items()
                self.assertGreater(text.count("? (write"), 0)
        self.assertEqual(sum(1 for _n, _l, m in self.all_mutants() if m.cls == "lend-term-dropped"), 4)  # the two programs of two groups, each of two terms

    def test_the_real_lint_refuses_a_sample_of_every_class_at_its_line_and_without_the_class_check_the_rule_does_not(self):
        import contextlib
        import lint_viper as lv
        from unittest import mock
        ablate = {"lend-negated": ("_held_lend_context_ok",), "lend-trailing-sub": ("_held_lend_context_ok",), "lend-compared": ("_held_lend_context_ok",), "lend-term-alone": ("_held_lend_remnant", "_held_lend_context_ok"),
                  "lend-perm-bare": ("_held_lend_bare_perm",), "lend-paren-dropped": ("_held_lend_chain_operand_ok",), "lend-div-appended": ("_held_lend_chain_operand_ok",)}
        seen: dict[str, int] = {}
        for name, lines, m in self.all_mutants(names=self.SAMPLE):
            seen[m.cls] = seen.get(m.cls, 0) + 1
            if seen[m.cls] > 3:
                continue
            map_text = (self.DATA / f"{name}.map").read_text()
            mt, mm = lm.apply(lines, map_text, m)
            real = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
            self.assertTrue([p for p in real if int(p.split(":")[1]) == m.line and "Amended in session 9" in p], (name, m.cls, m.desc, [p[:120] for p in real]))
            with contextlib.ExitStack() as stack:
                for rname in ablate.get(m.cls, ("_held_lend_problem",)):
                    stack.enter_context(mock.patch.object(lv, rname, (lambda marked: True) if rname in ("_held_lend_context_ok", "_held_lend_chain_operand_ok") else (lambda *a, **k: []) if rname == "_held_lend_bare_perm" else (lambda *a, **k: False)))
                after = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
            self.assertEqual([p for p in after if int(p.split(":")[1]) == m.line and "Amended in session 9" in p], [], (name, m.cls, m.desc, [p[:120] for p in after]))
        self.assertEqual(sorted(seen), sorted(lm.LEND_CLASSES))

    def test_the_tool_prints_a_row_per_class_and_refuses_the_lend_corpus_without_a_clean_mutant(self):
        import tempfile
        with tempfile.TemporaryDirectory() as tmp:
            for name in ("lend_cell_two_lit.vpr", "lend_reads_char_lit.vpr", "lend_cell_ro.vpr"):
                (Path(tmp) / name).write_text((self.DATA / name).read_text())
                (Path(tmp) / f"{name}.map").write_text((self.DATA / f"{name}.map").read_text())
            out = io.StringIO()
            classes = ",".join(sorted(lm.LEND_CLASSES))
            with contextlib.redirect_stdout(out):
                rc = lm.run(["--new", str(Path(__file__).resolve().parent / "lint_viper.py"), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, "--max-per-class", "2", "--seed", "1", "--jobs", "1", tmp])
        self.assertEqual(rc, 0, out.getvalue()[-2000:])
        rows = {x.split()[0]: x.split() for x in out.getvalue().splitlines() if x.split() and x.split()[0] in lm.LEND_CLASSES}
        self.assertEqual(sorted(rows), sorted(lm.LEND_CLASSES))
        for cls, row in rows.items():
            self.assertEqual(row[2], "0", row)  # no clean mutant
        self.assertIn("clean mutants of expected classes 0", out.getvalue())




class S16ClassTests(unittest.TestCase):
    """S16's classes on `testdata/s16/`: the real lint refuses every mutant at its line, and each is one edit of one line."""

    DATA = Path(__file__).resolve().parent / "testdata" / "s16"
    GUARD = {"s16-cover-antecedent": 2, "s16-cover-dropped": 1, "s16-cover-positive": 1, "s16-cover-false": 1, "s16-second-same": 1, "s16-second-respelled": 1, "s16-second-conditional": 1}
    COUNTS = {"cond_wf.vpr": {"s16-cond-wf-regrouped": 1, **GUARD, "s16-carrier-respelled": 3, "s16-route-chain": 2, "s16-route-then": 1, "s16-route-cell": 1, "s16-route-leaf": 4},
              "carried.vpr": {**GUARD, "s16-carrier-respelled": 6, "s16-cover-ungrouped": 1, "s16-cover-regrouped": 1}, "uncarried.vpr": {},
              "share_sum.vpr": {"s16-share-held": 4, "s16-share-form": 8, "s16-route-chain": 2, "s16-route-leaf": 4},
              "route_cell.vpr": {"s16-route-chain": 2, "s16-route-then": 1, "s16-route-cell": 1, "s16-route-leaf": 2, "s16-route-null-test": 1},
              "route_two.vpr": {"s16-route-chain": 2, "s16-route-then": 1, "s16-route-cell": 1, "s16-route-leaf": 2, "s16-route-null-test": 2},
              "then_cell.vpr": {"s16-route-chain": 2, "s16-route-then": 1, "s16-route-cell": 1, "s16-route-leaf": 2, "s16-route-null-test": 1},
              "collapsed.vpr": {"s16-route-chain": 2, "s16-route-then": 1, "s16-route-cell": 1, "s16-route-leaf": 2, "s16-route-null-test": 1},
              "ro_split.vpr": {"s16-split-filled": 1, "s16-split-operand": 1}, "ro_split_wrong.vpr": {"s16-split-filled": 1, "s16-split-operand": 1}}

    def test_the_classes_their_counts_and_the_refusals(self):
        import lint_viper as lv
        self.assertEqual(sorted(lm.S16_CLASSES), ["s16-carrier-respelled", "s16-cond-wf-regrouped", "s16-cover-antecedent", "s16-cover-dropped", "s16-cover-false", "s16-cover-positive", "s16-cover-regrouped", "s16-cover-ungrouped",
                                                  "s16-route-cell", "s16-route-chain", "s16-route-leaf", "s16-route-null-test", "s16-route-then", "s16-second-conditional", "s16-second-respelled", "s16-second-same",
                                                  "s16-share-form", "s16-share-held", "s16-split-filled", "s16-split-operand"])
        self.assertFalse(lm.S16_CLASSES & lm.LEND_CLASSES)
        for name, want in self.COUNTS.items():
            lines = (self.DATA / name).read_text().split("\n")
            map_text = (self.DATA / f"{name}.map").read_text()
            got: dict[str, int] = {}
            for m in lm.generate(lines, lm.S16_CLASSES, "contracts"):
                got[m.cls] = got.get(m.cls, 0) + 1
                self.assertEqual((len(m.edits), m.drops, m.double_after, m.inserts), (1, set(), 0, []))
                (n, text), = m.edits.items()
                self.assertNotEqual(text, lines[n - 1])
                mt, mm = lm.apply(lines, map_text, m)
                probs = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                # a case split that is no longer the empty one is reported at the rows it stands below
                where = [p for p in probs if (int(p.split(":")[1]) < n and "rows of a read-only block's group" in p) or int(p.split(":")[1]) == n] if m.cls.startswith("s16-split-") else [p for p in probs if int(p.split(":")[1]) == n]
                self.assertTrue(where, (name, m.cls, [p[:150] for p in probs]))
            self.assertEqual(got, want, name)


class LandingClassTests(unittest.TestCase):
    """S12's classes on `testdata/returns/` (record 0038 item 9a): each class generates its mutants, each is the change its name says, and the real lint refuses every one."""

    DATA = Path(__file__).resolve().parent / "testdata" / "returns"
    COUNTS = {"two_returns.vpr": {"landing-jump-swapped": 2, "landing-jump-doubled": 2, "landing-label-dropped": 3, "landing-end-dropped": 3, "landing-fall-dropped": 1, "landing-statement-added": 9},
              "literal.vpr": {"landing-label-dropped": 1, "landing-end-dropped": 1, "landing-fall-dropped": 1, "landing-statement-added": 3, "landing-return-rows-dropped": 1},
              "read_only.vpr": {"landing-label-dropped": 1, "landing-end-dropped": 1, "landing-fall-dropped": 1, "landing-statement-added": 3, "landing-return-rows-dropped": 1},
              "aggregate_array_body.vpr": {"landing-label-dropped": 1, "landing-end-dropped": 1, "landing-fall-dropped": 1, "landing-statement-added": 3, "landing-exit-dropped": 1}}

    def test_the_classes_and_their_counts(self):
        self.assertEqual(sorted(lm.LANDING_CLASSES), ["landing-end-dropped", "landing-exit-dropped", "landing-fall-dropped", "landing-jump-doubled", "landing-jump-swapped", "landing-label-dropped",
                                                      "landing-return-rows-dropped", "landing-statement-added"])
        self.assertFalse(lm.LANDING_CLASSES & lm.LEND_CLASSES)
        for name, want in self.COUNTS.items():
            lines = (self.DATA / name).read_text().split("\n")
            got: dict[str, int] = {}
            for m in lm.generate(lines, lm.LANDING_CLASSES, "contracts"):
                got[m.cls] = got.get(m.cls, 0) + 1
                self.assertNotEqual(lm.apply(lines, None, m)[0], "\n".join(lines), (name, m.cls, m.desc))
            self.assertEqual(got, want, name)
            self.assertEqual(lm.generate(lines, lm.LANDING_CLASSES, "trusted"), [], name)

    def test_what_each_class_changes(self):
        lines = (self.DATA / "two_returns.vpr").read_text().split("\n")
        by_class: dict[str, list] = {}
        for m in lm.generate(lines, lm.LANDING_CLASSES, "contracts"):
            by_class.setdefault(m.cls, []).append(m)
        swapped = by_class["landing-jump-swapped"][0]
        a, b = sorted(swapped.edits)
        self.assertEqual((swapped.edits[a].strip(), swapped.edits[b].strip()), ("goto l_ret__2", "goto l_ret__1"))
        doubled = by_class["landing-jump-doubled"][0]
        self.assertEqual([t.strip() for t in doubled.edits.values()], ["goto l_ret__1"])
        for cls, text in (("landing-label-dropped", "  label l_ret__1"), ("landing-end-dropped", "  goto l_end"), ("landing-fall-dropped", "  goto l_end")):
            (n,) = by_class[cls][0].drops
            self.assertEqual(lines[n - 1], text, cls)
        ((after, _text, _map),) = by_class["landing-statement-added"][0].inserts
        self.assertEqual(lines[after], "  goto l_end")

    def test_the_real_lint_refuses_every_mutant(self):
        import lint_viper as lv
        for name in self.COUNTS:
            lines = (self.DATA / name).read_text().split("\n")
            map_text = (self.DATA / f"{name}.map").read_text()
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr"), [], name)
            for m in lm.generate(lines, lm.LANDING_CLASSES, "contracts"):
                text, mm = lm.apply(lines, map_text, m)
                self.assertTrue(lv.lint_vpr(text, mm, "t.vpr"), (name, m.cls, m.desc))


ZERO_SCHAR = " && (forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> (loc(block_of(res), k).d_schar && (loc(block_of(res), k).v_schar == 0)))"


class FnptrClassTests(unittest.TestCase):
    """Record 0076's classes (M4.7 Part A) over `testdata/q76_fnptr/` (the dispatcher and the trusted method of `int (*)(int)` with two implementers, the fixture of test_lint_viper.py's FnptrMethodTests):
    each class changes what it says, and the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q76_fnptr"
    COUNTS = {"fnptr-ext-ensures-changed": 2, "fnptr-ext-tag-dropped": 1, "function-type-moved": 18, "fnptr-branch-dropped": 2, "fn-range-added": 1, "fnptr-contract-stronger": 2, "fnptr-contract-differs": 10, "fnptr-type-clause": 3, "fnptr-result-replaced": 15, "static-atom-bodiless": 0, "fnptr-string-ghost": 0, "fnptr-string-bound": 0}

    def read(self):
        return (self.DATA / "fnptr_int.vpr").read_text().split("\n"), (self.DATA / "fnptr_int.vpr.map").read_text()

    def test_the_classes_and_their_counts(self):
        lines, map_text = self.read()
        self.assertEqual(sorted(lm.FNPTR_CLASSES), sorted(self.COUNTS))
        got: dict[str, int] = {}
        for m in lm.generate(lines, lm.FNPTR_CLASSES, "trusted", map_text):
            got[m.cls] = got.get(m.cls, 0) + 1
        # the fixture has no `static` local (`test_a_static_locals_atom_on_a_method_without_a_body_is_not_lost` reads emitted ones)
        self.assertEqual(got, {cls: n for cls, n in self.COUNTS.items() if n})

    def test_every_mutant_changes_the_unit_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        from unittest import mock
        lines, map_text = self.read()
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [])
            for m in lm.generate(lines, lm.FNPTR_CLASSES, "contracts", map_text):
                mt, mm = lm.apply(lines, map_text, m)
                self.assertNotEqual((mt, mm), ("\n".join(lines), map_text), (m.cls, m.desc))
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (m.cls, m.line, m.desc))

    def mutants(self, name, classes):
        """The mutants of `classes` of an emitted file of the directory and whether the real lint leaves each clean."""
        import lint_viper as lv
        from unittest import mock
        lines = (self.DATA / f"{name}.vpr").read_text().split("\n")
        map_text = (self.DATA / f"{name}.vpr.map").read_text()
        out = []
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [])
            for m in lm.generate(lines, frozenset(classes), "contracts", map_text):
                mt, mm = lm.apply(lines, map_text, m)
                out.append((m.desc, not lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")))
        return out

    def test_a_branch_whose_number_only_a_comparison_brings_to_the_pointer_is_not_lost(self):
        # Audit A, L1 (`q = needs; if (p == q) return p(0);`): both branches' drops are refused
        got = self.mutants("fnptr_compare", {"fnptr-branch-dropped"})
        self.assertEqual([clean for _d, clean in got], [False, False], got)

    def test_a_stronger_contract_on_both_methods_is_refused(self):
        # Audit A, L2, on emitted text: the result's, and the values of `static` locals (an enumeration's cells are not mutated by the class)
        for name, at_least in (("fnptr_compare", 2), ("fnptr_static_local_atoms", 1)):
            with self.subTest(name):
                got = self.mutants(name, {"fnptr-contract-stronger"})
                self.assertGreaterEqual(len(got), at_least, got)
                self.assertFalse([d for d, clean in got if clean])

    def test_a_static_locals_atom_on_a_method_without_a_body_is_not_lost(self):
        # record 0076 item 8, on emitted text: two functions used only through their contracts and the trusted method; a method that returns not; an owning local
        import lint_viper as lv
        from unittest import mock
        # a method that returns not has its atom's `requires` alone, and nothing the class can change there without an equivalent mutant
        self.assertEqual(self.mutants("static_atoms_noreturn", {"static-atom-bodiless"}), [])
        for name, at_least in (("static_atoms_declared", 9), ("static_atoms_owning", 2)):
            with self.subTest(name):
                got = self.mutants(name, {"static-atom-bodiless"})
                self.assertGreaterEqual(len(got), at_least, got)
                self.assertFalse([d for d, clean in got if clean])
        # the rule of the methods without a body is what refuses a declared function's (the dispatcher's equality holds the trusted method's apart)
        with mock.patch.object(lv, "lint_static_atoms", lambda *args: None):
            got = self.mutants("static_atoms_declared", {"static-atom-bodiless"})
        self.assertTrue([d for d, clean in got if clean and d.startswith("f_fire__1")], got)

    def test_a_string_of_a_contract_type_is_not_lost_or_taken_from_another_parameter(self):
        # record 0076 item 5, on emitted text (`str_*`): the ghost length of every call of a dispatcher and the bound rows; and the clause classes over a type with a string (its marked rows among them)
        for name, ghost, bound in (("str_compare", 14, 8), ("str_no_implementer", 7, 8), ("str_owned", 6, 4)):
            with self.subTest(name):
                got = self.mutants(name, {"fnptr-string-ghost"})
                self.assertGreaterEqual(len(got), ghost, got)
                self.assertFalse([d for d, clean in got if clean])
                got = self.mutants(name, {"fnptr-string-bound"})
                self.assertGreaterEqual(len(got), bound, got)
                self.assertFalse([d for d, clean in got if clean])
        got = self.mutants("str_owned", set(self.CLAUSE_CLASSES))
        self.assertGreaterEqual(len(got), 26, got)
        self.assertFalse([d for d, clean in got if clean])

    CONTRACT_FILES = ("contract_int", "contract_old", "contract_no_implementer", "fnptr_two_types", "contract_range")
    CLAUSE_CLASSES = ("fnptr-contract-differs", "fnptr-type-clause", "fnptr-contract-stronger")

    def test_the_clauses_of_a_contract_type_are_not_lost_changed_or_invented(self):
        # M4.7 Part B, on emitted text: one method alone, the marks, a stronger unmarked clause on both
        for name in self.CONTRACT_FILES:
            with self.subTest(name):
                got = self.mutants(name, set(self.CLAUSE_CLASSES))
                self.assertGreaterEqual(len(got), 26, got)
                self.assertFalse([d for d, clean in got if clean])
        # an implicit atom twice, in both methods
        got = self.mutants("fnptr_static_local_atoms", {"fnptr-contract-differs"})
        self.assertTrue([d for d, _clean in got if "an implicit atom twice" in d], got)
        self.assertFalse([d for d, clean in got if clean])

    def test_a_result_replaced_in_a_dispatcher_is_not_lost(self):
        # Audit B, S1, on emitted text: `bool`, enumeration, pointer, structure and integer results, and an output amount
        for name, at_least in (("fnptr_result_kinds", 45), ("contract_amount", 14), ("contract_int", 15)):
            with self.subTest(name):
                got = self.mutants(name, {"fnptr-result-replaced"})
                self.assertGreaterEqual(len(got), at_least, got)
                self.assertFalse([d for d, clean in got if clean])
        import lint_viper as lv
        from unittest import mock

        def nothing(src, decls, map_text, *rest):
            return map_text
        lines, map_text = self.read()
        with mock.patch.object(lv, "TOKEN_CHECK", False), mock.patch.object(lv, "lint_fnptr", nothing):
            clean = [m.desc for m in lm.generate(lines, frozenset({"fnptr-result-replaced"}), "contracts", map_text) if not lv.lint_vpr(*lm.apply(lines, map_text, m), "t.vpr", "t.vpr.map")]
        for what in ("a constant", "plus 1", "dropped", "assigned twice", "another path's"):
            self.assertTrue([d for d in clean if what in d], (what, clean))

    def test_a_mark_is_never_the_text_a_mutant_appends_to(self):
        # a conjunct written after the mark would stand in the comment: the class edits unmarked lines alone, so no mutant of it is the unit unchanged
        for name in self.CONTRACT_FILES:
            lines = (self.DATA / f"{name}.vpr").read_text().split("\n")
            for m in lm.generate(lines, frozenset({"fnptr-contract-stronger"}), "contracts", (self.DATA / f"{name}.vpr.map").read_text()):
                for n, text in m.edits.items():
                    self.assertNotIn(lm.TYPE_CLAUSE_MARK, lines[n - 1], (name, m.desc))

    def test_without_the_rules_the_clause_mutants_of_a_contract_type_are_clean(self):
        import lint_viper as lv
        from unittest import mock

        def nothing(src, decls, map_text, *rest):
            return map_text
        lines = (self.DATA / "contract_int.vpr").read_text().split("\n")
        map_text = (self.DATA / "contract_int.vpr.map").read_text()
        clean = []
        with mock.patch.object(lv, "TOKEN_CHECK", False), mock.patch.object(lv, "lint_fnptr", nothing):
            for m in lm.generate(lines, frozenset(self.CLAUSE_CLASSES), "contracts", map_text):
                mt, mm = lm.apply(lines, map_text, m)
                if not lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"):
                    clean.append(m.desc)
        for what in ("a clause dropped from one method", "`ensures false` added", "a mark dropped from one method", "every mark dropped", "`ensures res == 7` by both methods"):
            self.assertTrue([d for d in clean if what in d], (what, clean))

    def test_without_the_rules_the_mutants_are_clean(self):
        # the rules of record 0076 are what refuses them: with `lint_fnptr` doing nothing, a changed `ensures` of the trusted method and a branch's wrapper on the tail lint clean
        import lint_viper as lv
        from unittest import mock
        lines, map_text = self.read()

        def nothing(src, decls, map_text, *rest):
            return map_text
        with mock.patch.object(lv, "TOKEN_CHECK", False), mock.patch.object(lv, "lint_fnptr", nothing):
            clean = set()
            for m in lm.generate(lines, frozenset({"fnptr-ext-ensures-changed"}), "trusted", map_text):
                mt, mm = lm.apply(lines, map_text, m)
                clean.add((m.cls, not lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")))
        self.assertIn(("fnptr-ext-ensures-changed", True), clean)


class PlaceClassTests(unittest.TestCase):
    """Record 0076 items 13 to 16's classes (M4.7 Part N1) over `testdata/q76_place/`: the separation row, the snapshot and the exemption of the returned instance, the unit and the cell's `owns(*n)`; the real
    lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q76_place"

    def test_every_mutant_changes_the_unit_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        from unittest import mock
        counts: collections.Counter = collections.Counter()
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for f in sorted(self.DATA.glob("*.vpr")):
                lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], f.name)
                for m in lm.generate(lines, lm.PLACE_CLASSES, "contracts", map_text):
                    mt, mm = lm.apply(lines, map_text, m)
                    self.assertNotEqual(mt, "\n".join(lines), (f.name, m.cls, m.desc))
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (f.name, m.cls, m.line, m.desc))
                    counts[m.cls] += 1
        # the generator finds rows of every class: a change that loses one shows here
        self.assertEqual(sorted(counts), sorted(lm.PLACE_CLASSES), counts)
        self.assertGreaterEqual(min(counts.values()), 5, counts)

    def test_the_classes_change_bodies_only(self):
        for f in sorted(self.DATA.glob("*.vpr")):
            lines = f.read_text().split("\n")
            self.assertEqual(lm.generate(lines, lm.PLACE_CLASSES, "trusted", None), [], f.name)


class PairClassTests(unittest.TestCase):
    """Record 0076 item 22's classes (M4.7 Part L) over `testdata/q76_pairs/`: a row of a list of two or more instances dropped, the counted and the weak row in another form, a row of one kind in
    another's place, the separation rows of two places, the counted leak bound and its category, a branch before the separation rows and one ghost for two places; the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q76_pairs"

    def test_every_mutant_changes_the_unit_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        from unittest import mock
        counts: collections.Counter = collections.Counter()
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for f in sorted(self.DATA.glob("*.vpr")):
                lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], f.name)
                for m in lm.generate(lines, lm.PAIR_CLASSES, "contracts", map_text):
                    mt, mm = lm.apply(lines, map_text, m)
                    if m.retags:
                        self.assertNotEqual(mm, map_text, (f.name, m.cls, m.desc))
                    else:
                        self.assertNotEqual(mt, "\n".join(lines), (f.name, m.cls, m.desc))
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (f.name, m.cls, m.line, m.desc))
                    counts[m.cls] += 1
        self.assertEqual(sorted(counts), sorted(lm.PAIR_CLASSES), counts)
        # (the result's value: one return of one fixture, in three other forms)
        self.assertGreaterEqual(min(counts.values()), 3, counts)

    def test_the_classes_change_bodies_only(self):
        for f in sorted(self.DATA.glob("*.vpr")):
            lines = f.read_text().split("\n")
            self.assertEqual(lm.generate(lines, lm.PAIR_CLASSES, "trusted", None), [], f.name)

    def test_a_null_pair_row_is_told_from_a_null_test(self):
        # three instances over `null`: `assert null != null` is the pair row, not the `a != null` of a predicate that is not nullable
        lines = (self.DATA / "pair22_three_strict.vpr").read_text().split("\n")
        found = [m for m in lm.generate(lines, frozenset({"pair-strict-weakened"}), "contracts", None)]
        self.assertGreaterEqual(len(found), 9, found)


class ElemClassTests(unittest.TestCase):
    """Record 0076 item 10's classes (M4.7 Part R) over `testdata/q76_elems/`: a range or a value of an element that nothing gives, under a quantifier, in a loop's rows and in `program_start`, and a `const`
    table's literal changed in one holder's clauses; the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q76_elems"

    def read(self, f):
        return f.read_text().split("\n"), Path(str(f) + ".map").read_text()

    def test_every_mutant_changes_the_unit_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        from unittest import mock
        counts: collections.Counter = collections.Counter()
        where: collections.Counter = collections.Counter()
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for f in sorted(self.DATA.glob("*.vpr")):
                lines, map_text = self.read(f)
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], f.name)
                for m in lm.generate(lines, lm.ELEM_CLASSES, "contracts", map_text):
                    mt, mm = lm.apply(lines, map_text, m)
                    self.assertNotEqual(mt, "\n".join(lines), (f.name, m.cls, m.desc))
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (f.name, m.cls, m.line, m.desc))
                    counts[m.cls] += 1
                    where[(m.cls, m.desc.split(":", 1)[0].split("__")[0] if m.desc.startswith("program_start") else lines[m.line - 1].split()[0])] += 1
        # the generator finds rows: a change that loses them shows here
        self.assertGreater(counts["fn-elem-range"], 250, counts)
        self.assertGreater(counts["fn-elem-fact"], 80, counts)
        self.assertGreater(counts["fn-table-literal"], 8, counts)
        # `copy_member`'s two value rows, seven changes of each and each row stated elsewhere
        self.assertGreaterEqual(counts["fn-copy-field"], 16, counts)
        # the read rows of `read_shapes` and `read_type`, a dozen changes and more of each
        self.assertGreaterEqual(counts["fn-read-row"], 13 * 12, counts)
        # a row of `program_start` and of a loop's invariant are among them
        self.assertGreater(where[("fn-elem-range", "program_start")], 0, where)
        self.assertGreater(where[("fn-elem-range", "invariant")], 0, where)

    def test_the_trusted_scope_holds_the_rows_of_the_methods_without_a_body(self):
        counts: collections.Counter = collections.Counter()
        for f in sorted(self.DATA.glob("*.vpr")):
            lines, map_text = self.read(f)
            counts.update(m.cls for m in lm.generate(lines, lm.ELEM_CLASSES, "trusted", map_text))
        self.assertGreater(counts["fn-elem-range"], 50, counts)
        self.assertGreater(counts["fn-elem-fact"], 10, counts)


    def test_the_copy_class_reaches_both_value_rows_in_the_trusted_scope_and_their_rows_are_refused_where_they_stand(self):
        import lint_viper as lv
        from unittest import mock
        lines, map_text = self.read(self.DATA / "copy_member.vpr")
        rows = [n for n, line in enumerate(lines, start=1) if line.startswith("  ensures forall k") and " == old(" in line]
        self.assertEqual(len(rows), 2, rows)
        muts = lm.generate(lines, frozenset({"fn-copy-field"}), "trusted", map_text)
        self.assertEqual({n for m in muts for n in m.edits}, set(rows), [m.desc for m in muts])
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for m in muts:
                mt, mm = lm.apply(lines, map_text, m)
                probs = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                new = mt.split("\n")
                # the changed row itself, or the copy of it in another method, is reported (not only the method's clause set)
                at = [new.index(text) + 1 for text in m.edits.values()] if m.edits else [m.inserts[0][0] + 1]
                for n in at:
                    self.assertTrue([p for p in probs if f":{n}: " in p and "a quantified row states something of a function pointer's value" in p], (m.desc, n, [p[:160] for p in probs[:4]]))


    def test_the_read_row_class_reaches_the_trusted_scope_and_no_mutant_leaves_a_read_row_in_its_place(self):
        import lint_viper as lv
        lines, map_text = self.read(self.DATA / "read_type.vpr")
        muts = lm.generate(lines, frozenset({"fn-read-row"}), "trusted", map_text)
        # the dispatcher's caller has a body; the function type's trusted method has none
        self.assertGreater(len(muts), 20, [m.desc for m in muts])
        rows = {n for n, line in enumerate(lines, start=1) if lm._READ_ROW_RE.match(line)}
        self.assertEqual(len(rows), 6, sorted(rows))
        for m in muts:
            mt, _mm = lm.apply(lines, map_text, m)
            src = lv.split_source(mt)
            taken = lv.fn_read_rows(src, lv.declarations(src))
            new = mt.split("\n")
            # the row the mutant is about is taken no more; an `assert` copy is not taken either
            row = lines[int(m.desc.split("line ")[1].split(":")[0]) - 1]
            if "asserted in the body" not in m.desc:
                at = int(m.desc.split("line ")[1].split(":")[0]) + sum(1 for after, _t, _f in m.inserts if after < int(m.desc.split("line ")[1].split(":")[0]))
                self.assertNotIn(at, taken, (m.desc, new[at - 1][-160:], row[-60:]))


class CellClassTests(unittest.TestCase):
    """Record 0076 item 9's classes (M4.7 Part C) over `testdata/q76_cells/`: a fact about a cell's value, on any clause or assertion, and a negative known value; the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q76_cells"
    NAMES = ("auto", "copy", "decl", "global", "heap", "list", "loop", "param", "pp", "static", "taken",
             "vir_address_taken", "vir_by_value", "vir_calloc", "vir_global_unknown", "vir_loop", "vir_member_contract", "vir_reads_pointee", "vir_static_local",
             "main_compare", "main_only_zero", "main_only_struct", "main_only_unknown", "main_only_layout")

    def read(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n"), (self.DATA / f"{name}.vpr.map").read_text()

    def test_every_mutant_changes_the_unit_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        from unittest import mock
        counts: collections.Counter = collections.Counter()
        trusted = 0
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for name in self.NAMES:
                lines, map_text = self.read(name)
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], name)
                trusted += len(lm.generate(lines, lm.CELL_CLASSES, "trusted", map_text))
                for m in lm.generate(lines, lm.CELL_CLASSES, "contracts", map_text):
                    mt, mm = lm.apply(lines, map_text, m)
                    self.assertNotEqual(mt, "\n".join(lines), (name, m.cls, m.desc))
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))
                    counts[m.cls] += 1
        # the generator finds rows: a change that loses them shows here
        self.assertGreater(counts["fn-cell-fact"], 200, counts)
        self.assertGreater(counts["fn-cell-literal"], 5, counts)
        self.assertGreater(trusted, 50)

    def test_the_contract_mutants_die_on_a_type_without_a_branch(self):
        # `main_only_*`: the two methods of a type with no implementer, which state the layout of the globals in `program_start`'s words; a clause more, a clause less on one method and a range on the
        # pointer are refused as on a type with branches
        import lint_viper as lv
        from unittest import mock
        counts: collections.Counter = collections.Counter()
        classes = frozenset({"fnptr-contract-stronger", "fnptr-contract-differs", "fn-range-added", "fnptr-ext-ensures-changed"})
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for name in ("main_only_zero", "main_only_struct", "main_only_unknown", "main_only_layout"):
                lines, map_text = self.read(name)
                for m in lm.generate(lines, classes, "contracts", map_text):
                    mt, mm = lm.apply(lines, map_text, m)
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))
                    counts[m.cls] += 1
        self.assertEqual(set(counts), set(classes), counts)

    def test_the_rule_of_the_cells_is_what_refuses_a_fact_on_an_assertion(self):
        # with the rule of record 0076 over the cells doing nothing, a range on a checked line lints clean: no other rule of the lint reads it
        import lint_viper as lv
        from unittest import mock
        lines, map_text = self.read("vir_loop")
        with mock.patch.object(lv, "TOKEN_CHECK", False), mock.patch.object(lv, "lint_fn_cells", lambda *a: None):
            clean = [m for m in lm.generate(lines, frozenset({"fn-cell-fact"}), "contracts", map_text) if not lv.lint_vpr(*lm.apply(lines, map_text, m), "t.vpr", "t.vpr.map")]
        self.assertGreater(len(clean), 0)

    def test_the_read_that_the_generator_takes(self):
        for text, want in (("loc(member(s, 0), 0).v_fn_1_x == 1", "loc(member(s, 0), 0).v_fn_1_x"), ("acc(r.v_fn_1_x) && r.v_fn_1_x == 0", "r.v_fn_1_x"),
                           ("((old(loc(GB_g__0(), 0).v_fn_1_x) != 0) ? 1 : 0)", "loc(GB_g__0(), 0).v_fn_1_x"), ("x.v_int == 1", None)):
            with self.subTest(text=text):
                self.assertEqual(lm.first_cell_read(text), want)



class ClauseClassTests(unittest.TestCase):
    """Record 0076 item 9's member clauses (question 722 (b)) over `testdata/q722_preds/`: the rows right before each `fold` and the clause in the body; the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q722_preds"
    NAMES = ("fnptr_pred_unfold_call", "fnptr_pred_guarded", "fnptr_pred_two", "fnptr_pred_list", "fnptr_pred_getter_over_another_member")

    def read(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n"), (self.DATA / f"{name}.vpr.map").read_text()

    def test_every_mutant_changes_the_unit_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        from unittest import mock
        counts: collections.Counter = collections.Counter()
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for name in self.NAMES:
                lines, map_text = self.read(name)
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], name)
                for m in lm.generate(lines, lm.CLAUSE_CLASSES, "contracts", map_text):
                    mt, mm = lm.apply(lines, map_text, m)
                    self.assertNotEqual((mt, mm), ("\n".join(lines), map_text), (name, m.cls, m.desc))
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))
                    counts[m.cls] += 1
        # the generator finds rows: a change that loses them shows here
        for cls, least in (("fn-clause-row-dropped", 12), ("fn-clause-row-weakened", 70), ("fn-clause-row-cell", 20), ("fn-clause-row-moved", 14), ("fn-clause-row-category", 12), ("fn-clause-body", 30)):
            self.assertGreaterEqual(counts[cls], least, counts)

    def test_the_rule_of_the_rows_is_what_refuses_a_row_mutant(self):
        # with the rule of the rows at a `fold` doing nothing, a dropped or weakened row lints clean: no other rule of the lint requires it
        import lint_viper as lv
        from unittest import mock
        lines, map_text = self.read("fnptr_pred_unfold_call")
        rows = frozenset({"fn-clause-row-dropped", "fn-clause-row-weakened", "fn-clause-row-category"})
        with mock.patch.object(lv, "TOKEN_CHECK", False), mock.patch.object(lv, "lint_member_clause_rows", lambda *a: None):
            mutants = lm.generate(lines, rows, "contracts", map_text)
            clean = {m.cls for m in mutants if not lv.lint_vpr(*lm.apply(lines, map_text, m), "t.vpr", "t.vpr.map")}
        self.assertEqual(clean, set(rows), clean)

    def off(self, name):
        """The unit with every member clause and every row at a `fold` made `== 0` (record 0076 item 24 (i)): the off state."""
        lines, map_text = self.read(name)
        return [re.sub(r"(\.v_fn_[0-9]+_[A-Za-z0-9_]+) != 0", r"\1 == 0", line) for line in lines], map_text

    def test_the_off_state_is_mutated_as_the_armed_one(self):
        import lint_viper as lv
        from unittest import mock
        counts: collections.Counter = collections.Counter()
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for name in self.NAMES:
                lines, map_text = self.off(name)
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], name)
                mutants = lm.generate(lines, lm.CLAUSE_CLASSES, "contracts", map_text)
                self.assertTrue(any(m.cls == "fn-clause-row-weakened" and m.desc.endswith("made `!= 0`") for m in mutants), name)
                self.assertTrue(any(m.cls == "fn-clause-body" and m.desc.endswith("made `!= 0`") for m in mutants), name)
                for m in mutants:
                    mt, mm = lm.apply(lines, map_text, m)
                    self.assertNotEqual((mt, mm), ("\n".join(lines), map_text), (name, m.cls, m.desc))
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))
                    counts[m.cls] += 1
        for cls, least in (("fn-clause-row-dropped", 12), ("fn-clause-row-weakened", 70), ("fn-clause-body", 30)):
            self.assertGreaterEqual(counts[cls], least, counts)

    def test_a_clause_that_names_a_function_is_mutated_with_its_number(self):
        # record 0076 item 24 (ii): 1 is the number of the one branch of each unit's dispatcher
        import lint_viper as lv
        from unittest import mock
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for name in self.NAMES:
                lines, map_text = self.read(name)
                lines = [re.sub(r"(\.v_fn_[0-9]+_[A-Za-z0-9_]+) != 0", r"\1 == 1", line) for line in lines]
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], name)
                mutants = lm.generate(lines, lm.CLAUSE_CLASSES, "contracts", map_text)
                for what in ("made `!= 1`", "made `== 0`", "about another number", "compared with a number no branch has"):
                    self.assertTrue(any(m.desc.endswith(what) for m in mutants), (name, what))
                for m in mutants:
                    mt, mm = lm.apply(lines, map_text, m)
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))

    def test_the_other_comparison_of_a_body_is_a_mutant_only_beside_a_fold(self):
        # without a `fold` nothing but the body says which comparison the program wrote
        lines, map_text = self.read("fnptr_pred_unfold_call")
        lines = ["" if line.lstrip().startswith("fold ") else line for line in lines]
        mutants = lm.generate(lines, frozenset({"fn-clause-body"}), "contracts", map_text)
        self.assertTrue(mutants)
        self.assertFalse([m for m in mutants if m.desc.endswith("made `== 0`")])


class CallbackGetterClassTests(unittest.TestCase):
    """Record 0076 item 24's classes over `testdata/q740_getter/` (the lowering's own units): the clauses that name a function and the getters that read a callback; the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "q740_getter"
    CLAUSE_UNITS = ("sq_null", "sq_eq_guarded", "sq_ne_guarded_stored_inc", "sq_two_callbacks")
    GETTER_UNITS = ("sq_get_result", "sq_get_ensures_inc", "sq_get_ensures_null", "sq_get_nullable_box", "sq_get_loop", "sq_get_two_holders", "sq_get_equals", "sq_get_compare", "sq_get_bool")

    def read(self, name):
        return (self.DATA / f"{name}.vpr").read_text().split("\n"), (self.DATA / f"{name}.vpr.map").read_text()

    def test_the_classes(self):
        self.assertEqual(sorted(lm.CB_CLASSES), ["cb-application", "cb-ensures", "cb-getter-value", "cb-wf-fact"])
        self.assertFalse(lm.CB_CLASSES & lm.CLAUSE_CLASSES)

    def mutate(self, names, classes):
        import lint_viper as lv
        from unittest import mock
        counts: collections.Counter = collections.Counter()
        with mock.patch.object(lv, "TOKEN_CHECK", False):
            for name in names:
                lines, map_text = self.read(name)
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], name)
                for m in lm.generate(lines, classes, "contracts", map_text):
                    mt, mm = lm.apply(lines, map_text, m)
                    self.assertNotEqual((mt, mm), ("\n".join(lines), map_text), (name, m.cls, m.desc))
                    self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))
                    counts[m.cls] += 1
        return counts

    def test_every_mutant_of_a_clause_that_names_a_function_is_refused(self):
        counts = self.mutate(self.CLAUSE_UNITS, lm.CLAUSE_CLASSES)
        for cls, least in (("fn-clause-row-dropped", 8), ("fn-clause-row-weakened", 64), ("fn-clause-row-cell", 16), ("fn-clause-body", 39)):
            self.assertGreaterEqual(counts[cls], least, counts)

    def test_every_mutant_of_a_getter_and_an_application_is_refused(self):
        counts = self.mutate(self.GETTER_UNITS, lm.CB_CLASSES)
        # the generator finds the sites: a change that loses them shows here
        for cls, least in (("cb-application", 14), ("cb-ensures", 6), ("cb-wf-fact", 6), ("cb-getter-value", 8)):
            self.assertGreaterEqual(counts[cls], least, counts)

    def test_the_rule_of_the_applications_is_what_refuses_an_order_or_a_sum(self):
        import lint_viper as lv
        from unittest import mock
        lines, map_text = self.read("sq_get_ensures_inc")
        with mock.patch.object(lv, "TOKEN_CHECK", False), mock.patch.object(lv, "lint_callback_applications", lambda *a: None):
            mutants = lm.generate(lines, frozenset({"cb-application"}), "contracts", map_text)
            clean = [m for m in mutants if not lv.lint_vpr(*lm.apply(lines, map_text, m), "t.vpr", "t.vpr.map")]
        self.assertTrue(clean)


class WindowClassTests(unittest.TestCase):
    """Audit S1's classes (M4.7) over emitted files (the fixtures of test_lint_viper.py's StringCallWindowTests and ReadOnlyComputedUseTests): each class changes what it says, and the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata"
    COUNTS = {
        "part_s/emitted_str_reads_place": {"str-window-line": 4, "str-row-guarded": 2},
        "part_s/emitted_str_splits": {"str-window-line": 11, "str-row-guarded": 6},
        "q76_fnptr/str_reads": {"str-window-line": 4, "str-row-guarded": 4},
        "part_c2/emitted_ro_offset": {"ro-use-row": 5},
        "part_c2/emitted_ro_computed": {"ro-use-row": 70},
    }

    def test_the_classes_are_the_three_of_the_two_readings(self):
        self.assertEqual(sorted(lm.WINDOW_CLASSES), ["ro-use-row", "str-row-guarded", "str-window-line"])
        self.assertFalse(lm.WINDOW_CLASSES & lm.CLAUSE_CLASSES)

    def test_the_counts_and_the_real_lint_refuses_every_mutant(self):
        import lint_viper as lv
        from unittest import mock
        for name, counts in self.COUNTS.items():
            with self.subTest(name):
                lines = (self.DATA / f"{name}.vpr").read_text().split("\n")
                map_text = (self.DATA / f"{name}.vpr.map").read_text()
                mutants = lm.generate(lines, lm.WINDOW_CLASSES, "contracts", map_text)
                got: dict[str, int] = {}
                for m in mutants:
                    got[m.cls] = got.get(m.cls, 0) + 1
                self.assertEqual(got, counts)
                with mock.patch.object(lv, "TOKEN_CHECK", False):
                    self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [])
                    for m in mutants:
                        mt, mm = lm.apply(lines, map_text, m)
                        self.assertNotEqual(mt, "\n".join(lines), (m.cls, m.desc))
                        self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (m.cls, m.line, m.desc))



class DeepClassTests(unittest.TestCase):
    """Record 0073 item 17's classes over `testdata/predicates/deep_*.vpr` (the nested blocks of a fold on demand: a conjunct of the head dropped, the head over another link or predicate, a block after a
    held row, a nested `fold` without its held row, a block over a link of another node, a separation row, one link's block and a null instance's fold dropped) and `list-unit-dropped` (audit FL-1: one
    holder's units dropped from a clause beside another's); the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "predicates"
    # (`deep_tree_d3.vpr` alone has some hundreds of mutants of a file of 290 KB: `DeepFoldTests` reads it; `deep_loop_d2.vpr` adds nothing to the classes here)
    FILES = ("deep_landing_d2", "deep_list_d2", "deep_list_d3", "deep_mutual_d2", "deep_payload_d2", "deep_sites_d2", "deep_tree_d2")

    def test_every_mutant_changes_the_unit_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        counts: collections.Counter = collections.Counter()
        for f in (self.DATA / f"{name}.vpr" for name in self.FILES):
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], f.name)
            for m in lm.generate(lines, lm.DEEP_CLASSES, "contracts", map_text):
                mt, mm = lm.apply(lines, map_text, m)
                self.assertNotEqual(mt, "\n".join(lines), (f.name, m.cls, m.desc))
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (f.name, m.cls, m.line, m.desc))
                counts[m.cls] += 1
        self.assertEqual(sorted(counts), sorted(lm.DEEP_CLASSES), counts)
        self.assertGreaterEqual(min(counts.values()), 5, counts)

    def test_the_payload_rows_of_a_fold_on_demand_of_one_level_are_dropped_one_by_one(self):
        # question 1208: the rows stand at a depth of one too; `deep_payload_d1.vpr` holds four hand-over blocks without a nested block, each with four rows (two payloads by two block sites)
        import lint_viper as lv
        lines, map_text = (self.DATA / "deep_payload_d1.vpr").read_text().split("\n"), (self.DATA / "deep_payload_d1.vpr.map").read_text()
        self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [])
        rows = [i + 1 for f, line in enumerate(lines) if line.startswith("    fold acc(PL_entry__0(loc(member(") for i in range(f - 4, f)]
        self.assertEqual(len(rows), 16)
        got = lm.generate(lines, frozenset(["deep-separation-dropped"]), "contracts", map_text)
        self.assertEqual(sorted(m.line for m in got), rows)
        for m in got:
            mt, mm = lm.apply(lines, map_text, m)
            self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (m.line, m.desc))

    def test_the_head_the_mutants_start_from_is_the_emitted_one(self):
        # the control: the generator's spelling of the five conjuncts, none dropped, is the line in the file, so a mutant differs from it by its one change and nothing else
        seen = 0
        for f in sorted(self.DATA.glob("deep_*.vpr")):
            lines = f.read_text().split("\n")
            for n, _close, m in lm.deep_blocks(lines, 1, len(lines) + 1):
                a, v, d, q = m.group("a"), m.group("v"), m.group("d"), m.group("q")
                self.assertEqual(lm._deep_head(m.group("ind"), [f"{a} != null", f"perm({v}) > none", d, f"{v} != null", f"perm({q}({v})) < write"], d), lines[n - 1], f.name)
                seen += 1
        self.assertGreaterEqual(seen, 20)

    def test_the_classes_are_ten_apart_from_the_others_and_change_contracts_scope_only(self):
        self.assertEqual(len(lm.DEEP_CLASSES), 10)
        self.assertTrue(lm.DEEP_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.DEEP_CLASSES & lm.LEND_CLASSES)
        for f in sorted(self.DATA.glob("deep_*.vpr")):
            self.assertEqual(lm.generate(f.read_text().split("\n"), lm.DEEP_CLASSES, "trusted", None), [], f.name)


class LoopTestClassTests(unittest.TestCase):
    """`loop-test-dropped` (audit R2, S14): a loop's own test dropped where it holds the method's only `goto l_brk__N`, in a walk that keeps its structure (`testdata/part_k/`) and in ordinary loops (`testdata/`); the
    real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata"
    FILES = ("part_k/a1_last.vpr", "part_k/cond_chain.vpr", "part_k/inner_return.vpr", "predicates/list_loop.vpr", "predicates/list_loop_create.vpr", "predicates/tree_loop_descend.vpr",
             "part_s/str_range.vpr", "q76_cells/list.vpr", "part_c1/lit_base.vpr")

    def test_every_mutant_drops_one_test_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        total = 0
        for name in self.FILES:
            f = self.DATA / name
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], name)
            muts = lm.generate(lines, frozenset({"loop-test-dropped"}), "contracts", map_text)
            self.assertTrue(muts, name)
            for m in muts:
                self.assertEqual(len(m.drops), 3, (name, m.line))
                mt, mm = lm.apply(lines, map_text, m)
                problems = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                self.assertTrue(any("with no `goto l_brk__" in p for p in problems), (name, m.line, [p[:200] for p in problems[:3]]))
                total += 1
        self.assertGreaterEqual(total, len(self.FILES))

    def test_a_test_beside_another_jump_to_its_label_is_no_mutant(self):
        # the label keeps a jump, and the lint admits the loop with its test dropped: a gap that is unsound for such a text, since the paths that left by the test are then not checked behind the loop (no encoder writes it)
        lines = ["method m()", "{", "  while (true)", "  {", "    if (!(c)) {", "      goto l_brk__1", "    }", "    if (d) {", "      goto l_brk__1", "    }", "  }", "  label l_brk__1", "}"]
        self.assertEqual(lm.generate(lines, frozenset({"loop-test-dropped"}), "contracts"), [])
        del lines[7:10]
        self.assertEqual([(m.line, sorted(m.drops)) for m in lm.generate(lines, frozenset({"loop-test-dropped"}), "contracts")], [(5, [5, 6, 7])])


class ReturnUnfoldClassTests(unittest.TestCase):
    """Record 0071 item 6, last bullet (question 1421): the classes over `testdata/return_unfold/`: the block before a return's rows dropped, weakened, over a local, moved, doubled, exchanged, or its map row
    changed; the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "return_unfold"
    # per file: a list on a parameter at a return in a loop and at the end; two node sites (a tree and the result) behind a block that is no node's
    COUNTS = {"list.vpr": {"return-unfold-dropped": 2, "return-unfold-guard": 4, "return-unfold-pointer": 2, "return-unfold-moved": 2, "return-unfold-doubled": 2, "return-unfold-row": 2},
              "sites.vpr": {"return-unfold-dropped": 2, "return-unfold-guard": 4, "return-unfold-pointer": 1, "return-unfold-moved": 1, "return-unfold-doubled": 2, "return-unfold-order": 1,
                            "return-unfold-row": 2}}

    def test_the_classes_and_their_counts(self):
        self.assertEqual(sorted(lm.RETURN_UNFOLD_CLASSES), ["return-unfold-doubled", "return-unfold-dropped", "return-unfold-guard", "return-unfold-moved", "return-unfold-order",
                                                            "return-unfold-pointer", "return-unfold-row"])
        self.assertFalse(lm.RETURN_UNFOLD_CLASSES & (lm.LEND_CLASSES | lm.LANDING_CLASSES | lm.FNPTR_CLASSES))
        for name, want in self.COUNTS.items():
            lines, map_text = (self.DATA / name).read_text().split("\n"), (self.DATA / (name + ".map")).read_text()
            got = collections.Counter(m.cls for m in lm.generate(lines, lm.RETURN_UNFOLD_CLASSES, "contracts", map_text))
            self.assertEqual(dict(got), want, name)
            self.assertEqual(lm.generate(lines, lm.RETURN_UNFOLD_CLASSES, "trusted", map_text), [], name)

    def test_the_real_lint_refuses_every_mutant(self):
        import lint_viper as lv
        for name in self.COUNTS:
            lines, map_text = (self.DATA / name).read_text().split("\n"), (self.DATA / (name + ".map")).read_text()
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], name)
            for m in lm.generate(lines, lm.RETURN_UNFOLD_CLASSES, "contracts", map_text):
                mt, mm = lm.apply(lines, map_text, m)
                self.assertTrue(mt != "\n".join(lines) or mm != map_text, (name, m.cls, m.desc))
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))


class KeptSweep:
    """Every `kept-*` mutant of every fixture of `KeptClassTests` changes its unit and the real lint refuses it.  Some 2,500 mutants at 0.1 to 1.5 s of lint each are about 20 minutes in one class, so
    they are cut into `SHARES` classes (every `SHARES`th mutant of the whole list, in its order): each is a unit of its own in `run_selftests.py`'s pool."""

    SHARES = 4
    SHARE = 0

    def test_the_mutants_of_this_share_are_refused(self):
        import lint_viper as lv
        at = 0
        ran = 0
        for f, lines, map_text in KeptClassTests.units():
            for m in lm.generate(lines, lm.KEPT_CLASSES, "contracts", map_text):
                at += 1
                if (at - 1) % self.SHARES != self.SHARE:
                    continue
                ran += 1
                mt, mm = lm.apply(lines, map_text, m)
                # (the class of the two marked rows of one line changes the map alone)
                self.assertNotEqual(mm if m.swap_ids else mt, map_text if m.swap_ids else "\n".join(lines), (f.name, m.cls, m.desc))
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (f.name, m.cls, m.line, m.desc))
        self.assertGreaterEqual(ran, at // self.SHARES)
        self.assertGreater(ran, 0)


class KeptSweep0Tests(KeptSweep, unittest.TestCase):
    SHARE = 0


class KeptSweep1Tests(KeptSweep, unittest.TestCase):
    SHARE = 1


class KeptSweep2Tests(KeptSweep, unittest.TestCase):
    SHARE = 2


class KeptSweep3Tests(KeptSweep, unittest.TestCase):
    SHARE = 3


class KeptClassTests(unittest.TestCase):
    """Record 0077's classes over `testdata/part_k/*.vpr` (a walk that keeps its structure: the step's guard dropped, the script without a `fold`, `apply` or `unfold`, a wand's sides swapped, a row dropped or
    weakened, a give-back without its fold on demand or another line, a `package` outside a shape, the link row, which makes the wand sound, dropped, weakened by a disjunct or aimed at another pointer or a
    constant, the ghost of whether the walk ran (question 1417): its conjunct of the give-back's guard dropped, its reset dropped or `true`, a row or a give-back moved, or a walk's ghost reset behind the walk, so that a leak row stands where it
    reads the wrong state, the `unfold`s before a walk's test (item 10): over another variable, behind the rows that read its node, in an ordinary loop, and the whole step dropped at a jump behind an assignment of the cursor); the real
    lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_k"
    USER_DATA = Path(__file__).resolve().parent / "testdata" / "part_f"

    # (that every mutant changes its unit and is refused by the real lint is `KeptSweep*Tests`' below)
    @classmethod
    def units(cls):
        """(the file, its lines, its map) of every fixture of both directories."""
        for f in [*sorted(cls.DATA.glob("*.vpr")), *sorted(cls.USER_DATA.glob("*.vpr"))]:
            yield f, f.read_text().split("\n"), Path(str(f) + ".map").read_text()

    def test_every_fixture_is_clean_and_every_class_occurs(self):
        import lint_viper as lv
        counts: collections.Counter = collections.Counter()
        for f, lines, map_text in self.units():
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], f.name)
            counts += collections.Counter(m.cls for m in lm.generate(lines, lm.KEPT_CLASSES, "contracts", map_text))
        self.assertEqual(sorted(counts), sorted(lm.KEPT_CLASSES), counts)
        self.assertGreaterEqual(min(counts.values()), 4, counts)

    def test_the_shares_cover_every_mutant_once(self):
        shares = [c.SHARE for c in KeptSweep.__subclasses__()]
        self.assertEqual(sorted(shares), list(range(KeptSweep.SHARES)))

    def test_every_class_of_a_users_walk_occurs_and_a_clauseless_wand_has_no_fact_to_weaken(self):
        counts: collections.Counter = collections.Counter()
        for f in sorted(self.USER_DATA.glob("*.vpr")):
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            got = collections.Counter(m.cls for m in lm.generate(lines, lm.KEPT_CLASSES, "contracts", map_text))
            counts += got
            if f.stem in ("keeps_nothing", "walk_in_loop"):
                self.assertFalse(set(got) & {"kept-when-dropped", "kept-when-row", "kept-fact-weakened", "kept-old-dropped", "kept-ghost-assignment", "kept-ghost-invariant", "kept-else-untested"}, (f.name, got))
                self.assertEqual(got["kept-marks-swapped"], got["kept-link-row-dropped"], (f.name, got))
        for cls in ("kept-when-dropped", "kept-when-row", "kept-fact-weakened", "kept-old-dropped", "kept-ghost-assignment", "kept-ghost-invariant", "kept-else-untested", "kept-marks-swapped"):
            self.assertGreaterEqual(counts[cls], 4, counts)

    def test_the_step_is_dropped_only_behind_an_assignment_of_the_cursor(self):
        lines, map_text = (self.DATA / "for_break.vpr").read_text().split("\n"), (self.DATA / "for_break.vpr.map").read_text()
        assigned = next(n for n, t in enumerate(lines, start=1) if re.match(r"\s*v_c__2 := t__[0-9]+$", t))
        got = lm.generate(lines, frozenset({"kept-jump-step-dropped"}), "contracts", map_text)
        self.assertEqual(len(got), 2, got)  # the `break` and the `return` behind the assignment, not the two `break`s before it
        for m in got:
            self.assertGreater(min(m.drops), assigned, m.desc)
            mt, _mm = lm.apply(lines, map_text, m)
            self.assertEqual(sum(1 for t in mt.split("\n") if "v_c__2 != w_p_0" in t), sum(1 for t in lines if "v_c__2 != w_p_0" in t) - 1)

    def test_every_link_row_of_every_fixture_has_each_mutant(self):
        for f in sorted(self.DATA.glob("*.vpr")):
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            rows = [n for n, t in enumerate(lines, start=1) if re.match(r"\s*assert \(w_p_[0-9]+ != null\) && \(", t)]
            self.assertTrue(rows, f.name)
            for cls, per_row in (("kept-link-row-dropped", 1), ("kept-link-row-weakened", 1), ("kept-link-row-reaimed", 2)):
                got = collections.Counter(m.line for m in lm.generate(lines, frozenset({cls}), "contracts", map_text))
                self.assertEqual(got, {n: per_row for n in rows}, (f.name, cls))

    def test_the_ran_ghost_has_each_of_its_three_mutants(self):
        for f in sorted(self.DATA.glob("*.vpr")):
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            descs = {m.desc.split(": ", 1)[1] for m in lm.generate(lines, frozenset({"kept-ran-ghost"}), "contracts", map_text)}
            self.assertEqual(sorted(descs), ["a give-back without its ran conjunct", "the walk's ran ghost not reset", "the walk's ran ghost reset to `true`"], f.name)

    def test_a_moved_line_keeps_its_map_entry_and_is_refused_for_where_it_stands(self):
        import lint_viper as lv
        for f in sorted(self.DATA.glob("*.vpr")):
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            for m in lm.generate(lines, frozenset({"kept-row-moved", "kept-give-back-behind-rows"}), "contracts", map_text):
                self.assertTrue(m.carry, m.desc)
                mt, mm = lm.apply(lines, map_text, m)
                count = lambda text: sum(1 for e in text.split("\n") if e.strip())  # noqa: E731
                self.assertEqual(count(mm), count(map_text), (f.name, m.desc))
                problems = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                self.assertTrue(any("stand only leak rows" in p or "rows `assert " in p or "stays inside the loop" in p or "stands after its loop" in p or "stands in no loop" in p or "K1 row" in p
                                    for p in problems), (f.name, m.cls, m.line, m.desc, [p[:200] for p in problems[:4]]))

    def test_every_reset_of_a_walks_ghost_is_moved_behind_the_walk_and_refused_for_it(self):
        import lint_viper as lv
        for f in sorted(self.DATA.glob("*.vpr")):
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            resets = [n for n, t in enumerate(lines, start=1) if lm._KEPT_RESET.match(t)]
            got = lm.generate(lines, frozenset({"kept-reset-moved"}), "contracts", map_text)
            self.assertEqual(sorted(m.line for m in got), resets, f.name)
            for m in got:
                mt, mm = lm.apply(lines, map_text, m)
                problems = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                self.assertTrue(any("stands once at the method's start" in p or "stands only at the method's start" in p for p in problems), (f.name, m.line, [p[:200] for p in problems[:4]]))

    def test_the_head_unfold_has_each_of_its_three_mutants(self):
        import lint_viper as lv
        seen: dict[str, set] = {}
        for f in sorted(self.DATA.glob("*.vpr")):
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            for m in lm.generate(lines, frozenset({"kept-head-unfold"}), "contracts", map_text):
                what = next(w for w in ("over another variable", "behind the rows", "in an ordinary loop") if w in m.desc)
                seen.setdefault(what, set()).add(f.name)
                mt, mm = lm.apply(lines, map_text, m)
                problems = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                why = {"over another variable": "is over its cursor", "behind the rows": "before the inserted `unfold` of that node", "in an ordinary loop": "does not hold its unit"}[what]
                self.assertTrue(any(why in p for p in problems), (f.name, m.line, m.desc, [p[:200] for p in problems[:4]]))
        self.assertTrue({"cond_chain.vpr", "cond_flag.vpr"} <= seen.get("over another variable", set()), seen)
        self.assertTrue({"cond_chain.vpr", "cond_flag.vpr"} <= seen.get("behind the rows", set()), seen)
        self.assertTrue(seen.get("in an ordinary loop"), seen)

    def test_the_classes_stand_apart_from_the_others_and_change_contracts_scope_only(self):
        self.assertEqual(len(lm.KEPT_CLASSES), 25)
        self.assertTrue(lm.KEPT_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.KEPT_CLASSES & (lm.DEEP_CLASSES | lm.LEND_CLASSES | lm.CHAIN_CLASSES | lm.LANDING_CLASSES))
        for f in sorted(self.DATA.glob("*.vpr")):
            self.assertEqual(lm.generate(f.read_text().split("\n"), lm.KEPT_CLASSES, "trusted", None), [], f.name)


class ChainClassTests(unittest.TestCase):
    """Record 0073 items 18 and 19's classes over `testdata/predicates/chain_*.vpr` (the inserted `unfold` over a chain of links: a conjunct of the head dropped or two exchanged, the `unfold` over another
    path than its head's, the condition in front replaced or misplaced); the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "predicates"
    # (the other fixtures' blocks are of the same shapes and their files large: `ChainUnfoldTests` reads all six)
    FILES = ("chain_holder", "chain_node", "chain_loop", "chain_cond")
    WALK = Path(__file__).resolve().parent / "testdata" / "part_k" / "cond_chain.vpr"
    FORMS = ("a field read", "a `perm`", "an application", "a temporary", "a variable the method has not", "moved behind the root's conjunct", "stated twice")

    def condition_mutants(self, path):
        lines, map_text = path.read_text().split("\n"), Path(str(path) + ".map").read_text()
        return lines, map_text, lm.generate(lines, frozenset({"chain-condition"}), "contracts", map_text)

    def test_the_condition_class_has_its_forms_at_every_chain_and_on_the_variables_blocks(self):
        lines, _m, mutants = self.condition_mutants(self.DATA / "chain_cond.vpr")
        chains = len(lm.chain_blocks(lines, 1, len(lines) + 1))
        self.assertGreaterEqual(chains, 6)
        for form in self.FORMS:
            self.assertEqual(sum(m.desc.endswith(f"the condition of a chain's block: {form}") for m in mutants), chains, form)
        self.assertGreaterEqual(sum("on the block of the variable" in m.desc for m in mutants), 5)
        self.assertEqual(sum("before a kept walk's test" in m.desc for m in mutants), 0)
        self.assertEqual(len(mutants), len(self.FORMS) * chains + sum("on the block of the variable" in m.desc for m in mutants))

    def test_a_condition_on_a_kept_walks_head_is_a_mutant_the_real_lint_refuses(self):
        import lint_viper as lv
        lines, map_text, mutants = self.condition_mutants(self.WALK)
        self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [])
        head = [m for m in mutants if "before a kept walk's test" in m.desc]
        self.assertTrue(head)
        for m in head:
            mt, mm = lm.apply(lines, map_text, m)
            self.assertTrue(any("stand under no condition" in p for p in lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")), (m.line, m.desc))

    def test_each_condition_mutant_needs_its_own_rule(self):
        # the class exercises the lint's refusals: with one of them weakened, its mutants survive
        from unittest import mock

        import lint_viper as lv

        def survivors(path):
            lines, map_text, mutants = self.condition_mutants(path)
            found = []
            for m in mutants:
                mt, mm = lm.apply(lines, map_text, m)
                if not lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"):
                    found.append(m.desc)
            return found

        fixture = self.DATA / "chain_cond.vpr"
        with mock.patch.object(lv, "chain_condition_problem", lambda text, names: None):
            left = survivors(fixture)
        for form in ("a field read", "a `perm`", "an application", "a temporary", "a variable the method has not"):
            self.assertTrue(any(d.endswith(form) for d in left), (form, left[:3]))
        with mock.patch.object(lv, "_kept_head_conditions", lambda *a: None):
            self.assertTrue(any("before a kept walk's test" in d for d in survivors(self.WALK)))

    def test_every_mutant_changes_the_unit_and_the_real_lint_refuses_it(self):
        import lint_viper as lv
        counts: collections.Counter = collections.Counter()
        for f in (self.DATA / f"{name}.vpr" for name in self.FILES):
            lines, map_text = f.read_text().split("\n"), Path(str(f) + ".map").read_text()
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "t.vpr", "t.vpr.map"), [], f.name)
            for m in lm.generate(lines, lm.CHAIN_CLASSES, "contracts", map_text):
                mt, mm = lm.apply(lines, map_text, m)
                self.assertNotEqual(mt, "\n".join(lines), (f.name, m.cls, m.desc))
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (f.name, m.cls, m.line, m.desc))
                counts[m.cls] += 1
        self.assertEqual(sorted(counts), sorted(lm.CHAIN_CLASSES), counts)
        self.assertGreaterEqual(min(counts.values()), 20, counts)

    def test_the_head_the_mutants_start_from_is_the_emitted_one(self):
        # the control: the generator's reading of a head and its spelling of the conjuncts, none dropped, give the line in the file
        seen = 0
        for f in sorted(self.DATA.glob("chain_*.vpr")):
            lines = f.read_text().split("\n")
            for n, m, conds in lm.chain_blocks(lines, 1, len(lines) + 1):
                ind = m.group("ind")[:-2]
                cond = lm.chain_condition_split(lines[n - 1], ind, m.group("v"))[0]
                self.assertEqual(bool(cond), f.name == "chain_cond.vpr", (f.name, n))
                self.assertEqual(lm._chain_head(ind, conds, cond), lines[n - 1], f.name)
                seen += 1
        self.assertEqual(seen, 25)

    def test_the_classes_are_three_apart_from_the_others_and_change_contracts_scope_only(self):
        self.assertEqual(len(lm.CHAIN_CLASSES), 3)
        self.assertTrue(lm.CHAIN_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.CHAIN_CLASSES & (lm.DEEP_CLASSES | lm.LEND_CLASSES | lm.LANDING_CLASSES))
        for f in sorted(self.DATA.glob("chain_*.vpr")):
            self.assertEqual(lm.generate(f.read_text().split("\n"), lm.CHAIN_CLASSES, "trusted", None), [], f.name)


class OrderDClassTests(unittest.TestCase):
    """Record 0081 item 4 (order D) over `testdata/orderd` (its README): a call of a function that owns a range over structures at an offset writes that range's marked rows in front of its shape
    row.  The class moves each behind it, the callers' classes mutate the rows where they stand, and the real lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "orderd"
    FILES = ("ranges", "element")

    def lines(self, name, data=None):
        return ((data or self.DATA) / f"{name}.vpr").read_text().split("\n")

    def muts(self, cls, lines, scope="contracts"):
        return [m for m in lm.generate(lines, frozenset({cls}), scope) if m.cls == cls]

    def test_the_class_is_outside_the_callers_slice(self):
        self.assertEqual(lm.ORDERD_CLASSES, frozenset({"orderd-row-behind-shape"}))
        self.assertTrue(lm.ORDERD_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.ORDERD_CLASSES & lm.CALL_CLASSES)

    def test_each_row_in_front_is_moved_behind_the_shape_row(self):
        for name in self.FILES:
            lines = self.lines(name)
            muts = self.muts("orderd-row-behind-shape", lines)
            with self.subTest(name):
                self.assertEqual(len(muts), 4)
                for m in muts:
                    (n,), ((after, text, source),) = tuple(m.drops), m.inserts
                    self.assertEqual((text, source, m.carry), (lines[n - 1], n, True))
                    self.assertLess(n, after)
                    self.assertIn("<= len(block_of(t__0)))", lines[after - 1])
                self.assertEqual(self.muts("orderd-row-behind-shape", lines, "trusted"), [])
        # a range of cells has no row in front
        self.assertEqual(self.muts("orderd-row-behind-shape", self.lines("e2c3b2_call_owns_ok", self.DATA.parent / "part_c")), [])

    def test_the_callers_classes_mutate_the_rows_in_front(self):
        for name in self.FILES:
            lines = self.lines(name)
            front = {n for m in self.muts("orderd-row-behind-shape", lines) for n in m.drops}
            with self.subTest(name):
                self.assertEqual(front, front & {m.line for m in self.muts("call-row-offset-dropped-lo", lines)})

    def test_the_real_lint_refuses_every_mutant_and_a_blind_one_does_not(self):
        with tempfile.TemporaryDirectory() as tmp:
            corpus = Path(tmp) / "corpus"
            corpus.mkdir()
            for name in self.FILES:
                for suffix in ("", ".map"):
                    (corpus / f"{name}.vpr{suffix}").write_text((self.DATA / f"{name}.vpr{suffix}").read_text())
            # the text with a sum form's interval, the one site of `call-sum-interval`: a class asked for by name must run
            for suffix in ("", ".map"):
                (corpus / f"e2c3b2_reads_two_ranges_ok.vpr{suffix}").write_text((self.DATA.parent / "part_c" / f"e2c3b2_reads_two_ranges_ok.vpr{suffix}").read_text())
            classes = ",".join(sorted(lm.CALL_CLASSES | lm.ORDERD_CLASSES))
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                real = lm.run(["--new", str(Path(__file__).resolve().parent), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
                accept = write_lint(Path(tmp), "accept", ACCEPT)
                blind = lm.run(["--new", str(accept), "--scope", "contracts", "--classes", classes, "--expect-refused", classes, str(corpus)])
        self.assertEqual(real, 0, out.getvalue())
        self.assertEqual(blind, 1, out.getvalue())


class LeastClassTests(unittest.TestCase):
    """Record 0081 item 7's classes over `testdata/least` (the least statement): every class generates its mutants and the lint refuses each one by item 7's own rule."""

    DATA = Path(__file__).resolve().parent / "testdata" / "least"
    FILES = ("scalars", "matrix")

    def test_every_class_generates_and_item_7_refuses_every_mutant(self):
        import lint_viper as lv
        counts: collections.Counter = collections.Counter()
        for name in self.FILES:
            lines = (self.DATA / f"{name}.vpr").read_text(encoding="utf-8").split("\n")
            map_text = (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "F"), [], name)
            self.assertEqual(lm.generate(lines, lm.LEAST_CLASSES, "trusted", map_text), [])
            for m in lm.generate(lines, lm.LEAST_CLASSES, "contracts", map_text):
                counts[m.cls] += 1
                text, mapped = lm.apply(lines, map_text, m)
                self.assertNotEqual(text, "\n".join(lines), (name, m.cls, m.desc))
                problems = lv.lint_vpr(text, mapped, "F")
                self.assertTrue(any("record 0081" in p for p in problems), (name, m.cls, m.desc, [p[:200] for p in problems[:4]]))
        self.assertEqual(set(counts), lm.LEAST_CLASSES, counts)
        # two statements in each file; an inner bound only in `matrix`
        self.assertEqual(counts["least-guard-dropped"], 4, counts)
        self.assertEqual(counts["least-marked-row"], 4, counts)
        self.assertEqual(counts["least-binding-first-slot"], 4, counts)
        self.assertEqual(counts["least-inner-bound"], 4, counts)

    def test_a_structure_copys_statements(self):
        # record 0081 item 5: `copy` has six groups of two statements over `[0, N)`, each with its binding, marked rows and `copy_arr_<t>`; its cells have no inner binder
        import lint_viper as lv
        lines = (self.DATA / "copy.vpr").read_text(encoding="utf-8").split("\n")
        map_text = (self.DATA / "copy.vpr.map").read_text(encoding="utf-8")
        self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "F"), [])
        counts: collections.Counter = collections.Counter()
        for m in lm.generate(lines, lm.LEAST_CLASSES, "contracts", map_text):
            counts[m.cls] += 1
            text, mapped = lm.apply(lines, map_text, m)
            self.assertNotEqual(text, "\n".join(lines), (m.cls, m.desc))
            problems = lv.lint_vpr(text, mapped, "F")
            self.assertTrue(any("record 0081" in p for p in problems), (m.cls, m.desc, [p[:200] for p in problems[:4]]))
        self.assertEqual(set(counts), lm.LEAST_CLASSES - {"least-inner-bound"}, counts)
        for cls in ("least-guard-dropped", "least-witness-range", "least-binding-first-slot", "least-marked-row"):
            self.assertEqual(counts[cls], 12, (cls, counts))

    def test_the_classes_are_twenty_and_stand_apart(self):
        self.assertEqual(len(lm.LEAST_CLASSES), 20)
        self.assertTrue(lm.LEAST_CLASSES <= set(lm.CLASSES))
        for other in (lm.LEND_CLASSES, lm.HELD_CLASSES, lm.WINDOW_CLASSES, lm.S16_CLASSES, lm.KEPT_CLASSES, lm.RETURN_UNFOLD_CLASSES, lm.RO_CAST_CLASSES, lm.CALL_CLASSES):
            self.assertFalse(lm.LEAST_CLASSES & other)


class LoopLeastClassTests(unittest.TestCase):
    """Record 0081 item 7 (5b)'s classes over `testdata/least/loop_*` (a loop's snapshots and their rows): every class generates its mutants and the lint refuses each one by record 0081's rules."""

    DATA = Path(__file__).resolve().parent / "testdata" / "least"
    FILES = ("loop_guarded", "loop_parts", "loop_heap", "loop_main", "loop_nested")

    def test_every_class_generates_and_record_0081_refuses_every_mutant(self):
        import lint_viper as lv
        counts: collections.Counter = collections.Counter()
        for name in self.FILES:
            lines = (self.DATA / f"{name}.vpr").read_text(encoding="utf-8").split("\n")
            map_text = (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "F"), [], name)
            self.assertEqual(lm.generate(lines, lm.KR_CLASSES, "trusted", map_text), [])
            for m in lm.generate(lines, lm.KR_CLASSES, "contracts", map_text):
                counts[m.cls] += 1
                text, mapped = lm.apply(lines, map_text, m)
                self.assertNotEqual(text, "\n".join(lines), (name, m.cls, m.desc))
                problems = lv.lint_vpr(text, mapped, "F")
                self.assertTrue(any("record 0081" in p for p in problems), (name, m.cls, m.desc, [p[:200] for p in problems[:4]]))
        self.assertEqual(set(counts), lm.KR_CLASSES, counts)
        # six `kr_` snapshots and two amounts of a heap array part over the files
        for cls in ("kr-assigned-in-body", "kr-assigned-twice", "kr-label", "kr-between"):
            self.assertEqual(counts[cls], 8, (cls, counts))
        self.assertEqual(counts["kr-elsewhere"], 6, counts)
        for cls in ("kr-entry-row", "kr-back-row"):
            self.assertEqual(counts[cls], 48, (cls, counts))

    def test_the_classes_stand_apart(self):
        self.assertEqual(len(lm.KR_CLASSES), 17)
        self.assertTrue(lm.KR_CLASSES <= set(lm.CLASSES))
        for other in (lm.LEAST_CLASSES, lm.LEND_CLASSES, lm.HELD_CLASSES, lm.WINDOW_CLASSES, lm.S16_CLASSES, lm.KEPT_CLASSES, lm.RETURN_UNFOLD_CLASSES, lm.RO_CAST_CLASSES, lm.CALL_CLASSES):
            self.assertFalse(lm.KR_CLASSES & other)


class RoCastClassTests(unittest.TestCase):
    """The classes of RO5's one admitted store (record 0078 item 3), over `testdata/ro_cast/`: each class generates its mutants and the lint refuses every one by RO5."""

    DATA = Path(__file__).resolve().parent / "testdata" / "ro_cast"

    def test_every_class_generates_and_ro5_refuses_every_mutant(self):
        import lint_viper as lv
        seen = collections.Counter()
        for name in ("temporary", "local", "frozen"):
            lines = (self.DATA / f"{name}.vpr").read_text(encoding="utf-8").split("\n")
            map_text = (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "F"), [], name)
            self.assertEqual(lm.generate(lines, lm.RO_CAST_CLASSES, "trusted", map_text), [])
            for m in lm.generate(lines, lm.RO_CAST_CLASSES, "contracts", map_text):
                seen[m.cls] += 1
                text, mapped = lm.apply(lines, map_text, m)
                problems = lv.lint_vpr(text, mapped, "F")
                why = ("through a local tied to one",) if m.cls == "ro-cast-given" else ("a store through a read-only block's address", "not a local")
                self.assertTrue(any(w in p for p in problems for w in why), (name, m.cls, m.desc, problems[:3]))
        self.assertEqual(set(seen), lm.RO_CAST_CLASSES)
        self.assertEqual(seen["ro-cast-row-weakened"], 15)
        self.assertEqual(seen["ro-cast-row-dropped"], 3)
        self.assertEqual(seen["ro-cast-given"], 9)
        self.assertEqual(seen["ro-cast-two-statements"], 9)
        self.assertEqual(seen["ro-cast-freeze-between"], 1)

    def test_the_classes_are_ten_and_stand_apart(self):
        self.assertEqual(len(lm.RO_CAST_CLASSES), 10)
        self.assertFalse(lm.RO_CAST_CLASSES & (lm.RO_CLASSES | lm.FREEZE_CLASSES | lm.LEND_CLASSES | lm.CH_CLASSES))


class TestFreezeClasses(unittest.TestCase):
    """The classes of record 0078's frozen `const` locals, over `testdata/freezes/` (a scalar and an array; a `const` parameter copy and structure with loops and `return`s; a `const` array declared directly in a `switch` body; and the self-test's emitted `cof_*` text): each class generates mutants,
    and the lint refuses every one of them."""

    DATA = Path(__file__).resolve().parent / "testdata" / "freezes"

    def mutants(self, name):
        lines = (self.DATA / f"{name}.vpr").read_text(encoding="utf-8").split("\n")
        map_text = (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")
        return lines, map_text, lm.generate(lines, lm.FREEZE_CLASSES, "contracts", map_text)

    def test_every_class_generates_and_the_lint_kills_every_mutant(self):
        import lint_viper as lv
        seen = set()
        emitted = sorted(p.name[:-len(".vpr")] for p in self.DATA.glob("emitted_*.vpr"))
        self.assertEqual(len(emitted), 16)
        new = {c for c in lm.FREEZE_CLASSES if c.startswith(("freeze-method-", "freeze-ensures-", "freeze-old-", "freeze-count-", "freeze-array-", "freeze-type-", "freeze-call-"))}
        new -= {"freeze-call-category"}
        self.assertEqual(len(new), 12)
        share = {c for c in lm.FREEZE_CLASSES if c.startswith("freeze-share-")}
        share -= {"freeze-share-cap-dropped"}
        self.assertEqual(len(share), 8)
        # an audit class is refused by the rule that was written for it
        why = {"freeze-reassigned": "is assigned after", "freeze-exit-dropped": "record 0078", "freeze-call-category": "category `internal`", "freeze-share-cap-dropped": "`Perm` local",
               "freeze-moved-down": "record 0078", "freeze-conditional": "record 0078", "freeze-row-weakened": "record 0078",
               # Audit LL2's late freezes, each by the condition written for it
               "freeze-conditional-address": "bound a second time", "freeze-filled-store": "out of an initializer's order", "freeze-second-fill": "a second zero fill", "freeze-fill-late": "behind a store into it"}
        for name in ("scalar_array", "struct_param", "switch_array", "global_array", "beside_list", "fnptr_table", "copy_struct", "zero_fill", "cond_address", *emitted):
            lines, map_text, muts = self.mutants(name)
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "F"), [], name)
            for m in muts:
                seen.add(m.cls)
                text, mapped = lm.apply(lines, map_text, m)
                problems = lv.lint_vpr(text, mapped, "F")
                self.assertNotEqual(problems, [], (name, m.cls, m.desc))
                if m.cls in new:
                    # refused by the rule of the freeze itself, not only by a rule that happens to read the changed line
                    self.assertTrue(any("record 0078" in p for p in problems), (name, m.cls, m.desc, problems[:3]))
                if m.cls in why:
                    self.assertTrue(any(why[m.cls] in p for p in problems), (name, m.cls, m.desc, problems[:3]))
                if m.cls in share:
                    # an amount that is not the pinned one is refused by the rule of the `Perm` locals
                    self.assertTrue(any("`Perm` local" in p for p in problems), (name, m.cls, m.desc, problems[:3]))
        # the classes of a frozen array of rows or of structures are reached over their own fixtures (`TestFreezeSarrClasses`)
        self.assertEqual(seen, lm.FREEZE_CLASSES - lm.FREEZE_SARR_CLASSES)

    def test_the_late_freezes_of_audit_ll2_are_reached(self):
        # a freeze behind a store through a conditional address, behind a store into an element the fill had written, behind a second fill, and the fill behind a store: both arrays of each fixture
        # (a local and a structure's array member)
        for name, classes in (("cond_address", ("freeze-conditional-address",)), ("zero_fill", ("freeze-filled-store", "freeze-second-fill", "freeze-fill-late"))):
            _lines, _map, muts = self.mutants(name)
            for c in classes:
                self.assertEqual(sum(1 for m in muts if m.cls == c), 2, (name, c))

    def test_the_classes_are_the_fifty_four_and_stand_apart(self):
        self.assertEqual(len(lm.FREEZE_CLASSES), 54)
        self.assertEqual(len(lm.FREEZE_SARR_CLASSES), 10)
        self.assertTrue(lm.FREEZE_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.FREEZE_CLASSES & (lm.RO_CLASSES | lm.LEND_CLASSES | lm.CH_CLASSES))
        lines, map_text, _muts = self.mutants("scalar_array")
        self.assertEqual(lm.generate(lines, lm.FREEZE_CLASSES, "trusted", map_text), [])


class TestFreezeSarrClasses(unittest.TestCase):
    """The freeze classes over a frozen array of rows or of structures, `testdata/part_a/fz_sarr_*`: the method `fz_sarr_E` and the exit's rows over every cell are reached, and the lint refuses every mutant."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_a"

    def test_every_mutant_of_a_frozen_array_is_refused(self):
        import lint_viper as lv
        seen = set()
        for name in ("rows", "struct", "nested", "elem_array", "members", "loop", "decayed", "fnptr"):
            lines = (self.DATA / f"fz_sarr_{name}.vpr").read_text(encoding="utf-8").split("\n")
            map_text = (self.DATA / f"fz_sarr_{name}.vpr.map").read_text(encoding="utf-8")
            self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "F"), [], name)
            made = lm.generate(lines, lm.FREEZE_CLASSES, "contracts", map_text)
            self.assertTrue(any(m.cls in lm.FREEZE_SARR_CLASSES for m in made), name)
            for m in made:
                seen.add(m.cls)
                text, mapped = lm.apply(lines, map_text, m)
                problems = lv.lint_vpr(text, mapped, "F")
                self.assertNotEqual(problems, [], (name, m.cls, m.desc))
                if m.cls in lm.FREEZE_SARR_CLASSES:
                    # refused by the rule of the freeze itself
                    self.assertTrue(any("record 0078" in p for p in problems), (name, m.cls, m.desc, problems[:3]))
        self.assertLessEqual(lm.FREEZE_SARR_CLASSES, seen)


class RoCellClassTests(unittest.TestCase):
    """Record 0078 items 4 and 6 (S15, Part G1): the classes of the scalar read-only blocks (`ro-cell-*`; the lint's RO2, RO3, RO4s, RO5s) and of the count rule (`ro-lv-*`; RO7), over `testdata/part_g1/`, the
    encoder's and lowering's own Viper: each class generates mutants, and the real lint refuses every one (a lint that accepted any line would not)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_g1"
    FILES = ("emitted_ro_cell_chain", "emitted_ro_cell_loop", "emitted_ro_cell_fn", "emitted_ro_cell_store", "emitted_ro_cell_lend_conflict", "emitted_pointer_global")

    def load(self, name):
        return (self.DATA / f"{name}.vpr").read_text(encoding="utf-8"), (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")

    def test_the_classes_are_apart_from_the_others(self):
        self.assertEqual((len(lm.RO_CELL_CLASSES), len(lm.RO_LV_CLASSES)), (23, 3))
        self.assertTrue(lm.RO_CELL_CLASSES | lm.RO_LV_CLASSES <= set(lm.CLASSES))
        others = lm.RO_CLASSES | lm.LIT_CLASSES | lm.STRING_CLASSES | lm.FREEZE_CLASSES | lm.LEND_CLASSES | lm.HELD_CLASSES | lm.RO_CAST_CLASSES
        self.assertFalse((lm.RO_CELL_CLASSES | lm.RO_LV_CLASSES) & others)
        self.assertFalse(lm.RO_CELL_CLASSES & lm.RO_LV_CLASSES)

    def test_the_scalar_blocks_of_a_file(self):
        self.assertEqual(lm.ro_cell_blocks(self.load("emitted_ro_cell_loop")[0].split("\n")), {"GB_K__0": "int"})
        # an array's block has none, and a file without a tag neither
        array = (self.DATA.parent / "part_c2" / "emitted_ro_two_blocks.vpr").read_text(encoding="utf-8").split("\n")
        self.assertEqual(lm.ro_cell_blocks(array), {})
        self.assertEqual(lm.generate(array, lm.RO_CELL_CLASSES, "contracts"), [])

    def test_every_mutant_is_refused_and_every_class_has_some(self):
        import lint_viper as lv

        seen = set()
        for name in self.FILES:
            text, mp = self.load(name)
            self.assertEqual(lv.lint_vpr(text, mp, "t.vpr", "t.vpr.map"), [], name)
            for m in lm.generate(text.split("\n"), lm.RO_CELL_CLASSES | lm.RO_LV_CLASSES, "contracts", mp):
                mt, mm = lm.apply(text.split("\n"), mp, m)
                self.assertNotEqual(mt, text, m.desc)
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))
                seen.add(m.cls)
        self.assertEqual(sorted(seen), sorted(lm.RO_CELL_CLASSES | lm.RO_LV_CLASSES))

    def test_the_trusted_scope_reaches_program_start_only(self):
        lines = self.load("emitted_ro_cell_chain")[0].split("\n")
        first = next(i for i, l in enumerate(lines, start=1) if l.startswith("method program_start("))
        last = next(i for i in range(first, len(lines)) if lines[i].startswith("// C/C++"))
        muts = lm.generate(lines, lm.RO_CELL_CLASSES | lm.RO_LV_CLASSES, "trusted")
        self.assertTrue(muts)
        self.assertTrue(all(first <= m.line <= last for m in muts), [m.desc for m in muts if not first <= m.line <= last])

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines = self.load("emitted_ro_cell_loop")[0].split("\n")

        def change(cls):
            m = next(m for m in lm.generate(lines, frozenset({cls}), "contracts") if m.edits)
            (n, new), = m.edits.items()
            return lines[n - 1], new

        old, new = change("ro-cell-share-whole")
        self.assertIn(new, (old.replace(", write / 2)", ")", 1),))
        old, new = change("ro-cell-value-moved")
        self.assertEqual(new, old.replace("(), 0)", "(), 1)", 1))
        for m in lm.generate(lines, frozenset({"ro-lv-row-dropped"}), "contracts"):
            (n,) = m.drops
            self.assertRegex(lines[n - 1], r"^\s*(requires|ensures|invariant) acc\(lvloc\(GB_K__0\(\)\)\.lv, write / 2\)$")

    def test_the_liveness_row_of_an_array_block_is_the_same_classes(self):
        import lint_viper as lv

        text = (self.DATA.parent / "part_c2" / "emitted_ro_two_blocks.vpr").read_text(encoding="utf-8")
        mp = (self.DATA.parent / "part_c2" / "emitted_ro_two_blocks.vpr.map").read_text(encoding="utf-8")
        muts = lm.generate(text.split("\n"), lm.RO_LV_CLASSES, "contracts", mp)
        self.assertEqual(sorted({m.cls for m in muts}), sorted(lm.RO_LV_CLASSES))
        for m in muts:
            mt, mm = lm.apply(text.split("\n"), mp, m)
            self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (m.cls, m.line, m.desc))


class RoStClassTests(unittest.TestCase):
    """Record 0078 items 5 and 6 (S15, Part G2): the classes of the `const` structures (`ro-st-*`) and of the count rule over a block of several leaves (`ro-lv-*`), over `testdata/part_g2/`, the encoder's and lowering's
    own Viper: each class generates mutants, and the real lint refuses every one tried (a few per class and file: the whole run is `lint_mutate.py`'s)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_g2"
    FILES = ("emitted_ro_struct_loop", "emitted_ro_struct_contract", "emitted_ro_struct_states", "emitted_ro_struct_leaves", "emitted_ro_struct_split", "emitted_ro_struct_pointer_leaf",
             "emitted_ro_struct_nested_lengths")
    PER_CLASS = 3

    def load(self, name):
        return (self.DATA / f"{name}.vpr").read_text(encoding="utf-8"), (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")

    def test_the_classes_are_apart_from_the_others(self):
        self.assertEqual(len(lm.RO_ST_CLASSES), 31)
        self.assertTrue(lm.RO_ST_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.RO_ST_CLASSES & (lm.RO_CLASSES | lm.RO_CELL_CLASSES | lm.RO_LV_CLASSES | lm.LIT_CLASSES | lm.FREEZE_CLASSES | lm.LEND_CLASSES | lm.HELD_CLASSES | lm.RO_CAST_CLASSES))

    def test_the_structure_blocks_of_a_file(self):
        self.assertEqual(lm.ro_st_blocks(self.load("emitted_ro_struct_loop")[0].split("\n")), {"GB_K__1": 1})
        # a scalar block's file has none
        scalar = (self.DATA.parent / "part_g1" / "emitted_ro_cell_loop.vpr").read_text(encoding="utf-8").split("\n")
        self.assertEqual(lm.ro_st_blocks(scalar), {})
        self.assertEqual(lm.generate(scalar, lm.RO_ST_CLASSES, "contracts"), [])

    def test_every_mutant_tried_is_refused_and_every_class_has_some(self):
        import lint_viper as lv

        seen = set()
        for name in self.FILES:
            text, mp = self.load(name)
            self.assertEqual(lv.lint_vpr(text, mp, "t.vpr", "t.vpr.map"), [], name)
            tried: dict[str, int] = {}
            for m in lm.generate(text.split("\n"), lm.RO_ST_CLASSES | lm.RO_LV_CLASSES, "contracts", mp):
                if tried.setdefault(m.cls, 0) >= self.PER_CLASS:
                    continue
                tried[m.cls] += 1
                mt, mm = lm.apply(text.split("\n"), mp, m)
                self.assertNotEqual(mt, text, m.desc)
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))
                seen.add(m.cls)
        self.assertEqual(sorted(seen), sorted(lm.RO_ST_CLASSES | lm.RO_LV_CLASSES))

    def test_a_respelled_address_and_an_exchanged_length_are_refused(self):
        """Audit GL3 S1, S2: every mutant of the two, not a sample: the own address spelled again with an index that reads a name, and a member given the length of another member with the same index."""
        import lint_viper as lv

        for name, cls, said, least in (("emitted_ro_struct_states", "ro-st-wf-equate", "respelled", 2), ("emitted_ro_struct_nested_lengths", "ro-st-facts-length-swap", "of another member", 2)):
            text, mp = self.load(name)
            muts = [m for m in lm.generate(text.split("\n"), frozenset({cls}), "contracts", mp) if said in m.desc]
            self.assertGreaterEqual(len(muts), least, (name, cls))
            for m in muts:
                mt, mm = lm.apply(text.split("\n"), mp, m)
                self.assertNotEqual(mt, text, m.desc)
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, cls, m.line, m.desc))

    def test_a_lost_entry_of_a_global_with_a_longer_member_is_refused_without_a_tag_too(self):
        """Audit GL4 F1: a mutable global and no tag (`emitted_mutable_nested_lengths`), where the entry is the only tie of the lengths to a type."""
        import lint_viper as lv

        text, mp = self.load("emitted_mutable_nested_lengths")
        self.assertNotIn("read-only-global", text)
        muts = lm.generate(text.split("\n"), frozenset({"ro-st-facts-entry-lost"}), "contracts", mp)
        self.assertEqual(len(muts), 2, [m.desc for m in muts])
        for m in muts:
            with self.subTest(mutant=m.desc):
                mt, mm = lm.apply(text.split("\n"), mp, m)
                self.assertNotEqual(mt, text, m.desc)
                self.assertTrue(any("no type witness entry names its allocated type" in p for p in lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")), m.desc)

    def test_the_ghost_values_are_refused_as_ghost_values(self):
        import lint_viper as lv

        text, mp = self.load("emitted_ro_struct_states")
        muts = lm.generate(text.split("\n"), frozenset({"ro-st-wf-value"}), "contracts", mp)
        self.assertTrue(muts)
        for m in muts:
            mt, mm = lm.apply(text.split("\n"), mp, m)
            self.assertTrue(any("ghost" in p or "the leaf's value" in p or "a ghost" in p for p in lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")), (m.line, m.desc))

    def test_the_implication_and_pointer_rows_of_a_definition_check(self):
        import lint_viper as lv

        for name, cls, fragment in (("emitted_ro_struct_states", "ro-st-wf-equate", "that the lowering does not write"),
                                    ("emitted_ro_struct_pointer_leaf", "ro-st-wf-pointer-count", "that the lowering does not write")):
            text, mp = self.load(name)
            muts = lm.generate(text.split("\n"), frozenset({cls}), "contracts", mp)
            self.assertTrue(muts, cls)
            for m in muts:
                mt, mm = lm.apply(text.split("\n"), mp, m)
                # a condition that names the block in an address the lint does not know is read as a row that names the block in a method with no group
                said = "in a method that holds no group of it" if "respelled" in m.desc else fragment
                self.assertTrue(any(said in p for p in lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")), (m.line, m.desc))

    def test_the_held_classes_over_a_snapshot_of_a_parameters_member(self):
        """The place of the snapshot is `loc(member(p, k), 0)`, nested calls: every mutant of `held-cond-changed` changes its line (an upper bound that the pattern missed left the line as it was) and is refused."""
        import lint_viper as lv

        text, mp = self.load("emitted_ro_other_snapshot")
        lines = text.split("\n")
        muts = lm.generate(lines, frozenset({"held-cond-changed"}), "contracts", mp)
        self.assertTrue(any("loc(member(" in lines[m.line - 1] for m in muts))
        for m in muts:
            with self.subTest(mutant=m.desc):
                self.assertNotEqual(m.edits[m.line], lines[m.line - 1])
                mt, mm = lm.apply(lines, mp, m)
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), m.desc)

    def test_the_witness_classes_over_tagged_files(self):
        """Audit GL2 B1: a file with a read-only tag is read for its witness entries too.  A dropped comment or entry, a doubled or foreign one are refused; a name no allocation declares, or another declared type, is
        refused where the global's lengths need a table (the others are the admission that `lint_facts_row_witness` says)."""
        import lint_viper as lv

        classes = frozenset({"witness-comment-dropped", "witness-entry-dropped", "witness-entry-doubled", "witness-ref-bogus", "witness-type-bogus", "witness-entry-renamed"})
        for name in ("emitted_ro_mutable_struct_beside", "emitted_ro_struct_pointer_leaf", "emitted_ro_struct_arg", "emitted_ro_struct_contract"):
            text, mp = self.load(name)
            muts = lm.generate(text.split("\n"), classes, "contracts", mp)
            self.assertTrue(muts, name)
            for m in muts:
                with self.subTest(program=name, mutant=m.desc):
                    mt, mm = lm.apply(text.split("\n"), mp, m)
                    probs = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                    if m.cls not in ("witness-type-bogus", "witness-entry-renamed"):
                        self.assertTrue(probs, m.desc)
                    elif name == "emitted_ro_mutable_struct_beside" and "GB_M__0" in m.desc:
                        self.assertTrue(probs, m.desc)

    def test_a_mutant_changes_only_what_its_class_says(self):
        lines = self.load("emitted_ro_struct_loop")[0].split("\n")

        def first(cls):
            return next(m for m in lm.generate(lines, frozenset({cls}), "contracts"))

        (n, new), = first("ro-st-share-whole").edits.items()
        self.assertEqual(new, lines[n - 1].replace(", write / 2)", ")", 1))
        m = first("ro-st-leaves-swapped")
        self.assertEqual(sorted(lines[x - 1] for x in m.drops), sorted(row for _a, row, _t in m.inserts))
        m = first("ro-st-liveness-per-leaf")
        self.assertEqual({row for _a, row, _t in m.inserts}, {lines[m.line - 1]})
        self.assertEqual(len(m.inserts), 3)


class RoArrClassTests(unittest.TestCase):
    """Record 0078 item 7 (S15, Part A): the classes of the `const` arrays of units (`ro-arr-*`), over the `ro_arr_*` files of `testdata/part_a/`, real output of the built verifier: each class generates mutants, and
    the real lint refuses every one tried (a few per class and file: the whole run is `lint_mutate.py`'s)."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_a"
    FILES = ("ro_arr_elems", "ro_arr_members", "ro_arr_held", "ro_arr_loop", "ro_arr_tied", "ro_copy_ok", "ro_tie_matrix", "ro_tie_keep", "../part_sp/ro_keep_hvq")
    PER_CLASS = 1

    def load(self, name):
        return (self.DATA / f"{name}.vpr").read_text(encoding="utf-8"), (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")

    def test_the_classes_are_apart_from_the_others(self):
        self.assertEqual(len(lm.RO_ARR_CLASSES), 20)
        self.assertTrue(lm.RO_ARR_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.RO_ARR_CLASSES & (lm.RO_CLASSES | lm.RO_CELL_CLASSES | lm.RO_LV_CLASSES | lm.RO_ST_CLASSES | lm.FREEZE_CLASSES | lm.LEND_CLASSES | lm.HELD_CLASSES | lm.RO_CAST_CLASSES))

    def test_the_unit_blocks_of_a_file(self):
        # a file whose half rows are a pointer's (a frozen array's) has them too, and names no global: the generator goes on
        frozen = self.load("fz_sarr_rows")[0].split("\n")
        self.assertTrue(any((m := lm.RO_ARR_UNIT_PERM.match(x)) is not None and "GB_" not in m.group("t") for x in frozen))
        self.assertEqual(lm.ro_arr_blocks(frozen), [])
        self.assertEqual(lm.ro_arr_blocks(self.load("ro_arr_elems")[0].split("\n")), ["GB_B__3", "GB_M__2", "GB_T__1", "GB_Z__4"])
        self.assertEqual(lm.ro_arr_blocks(self.load("ro_arr_members")[0].split("\n")), ["GB_S0__0"])
        # a file of `const` structures alone has none
        other = (self.DATA.parent / "part_g2" / "emitted_ro_struct_loop.vpr").read_text(encoding="utf-8").split("\n")
        self.assertEqual(lm.ro_arr_blocks(other), [])
        self.assertEqual(lm.generate(other, lm.RO_ARR_CLASSES, "contracts"), [])

    def test_every_mutant_tried_is_refused_and_every_class_has_some(self):
        import lint_viper as lv

        seen = set()
        for name in self.FILES:
            text, mp = self.load(name)
            tried: dict[str, int] = {}
            for m in lm.generate(text.split("\n"), lm.RO_ARR_CLASSES, "contracts", mp):
                if tried.setdefault(m.cls, 0) >= self.PER_CLASS:
                    continue
                tried[m.cls] += 1
                mt, mm = lm.apply(text.split("\n"), mp, m)
                self.assertNotEqual(mt, text, m.desc)
                self.assertTrue(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map"), (name, m.cls, m.line, m.desc))
                seen.add(m.cls)
        self.assertEqual(sorted(seen), sorted(lm.RO_ARR_CLASSES))

    def test_every_change_to_a_keep_row_or_a_quantified_tie_is_refused(self):
        import lint_viper as lv

        counts = {}
        for name in ("ro_keep_range", "ro_keep_owned", "ro_keep_struct", "ro_keep_two", "ro_keep_guarded", "ro_keep_hvq"):
            text, mp = self.load(f"../part_sp/{name}")
            for m in lm.generate(text.split("\n"), frozenset({"ro-arr-keep-condition", "ro-arr-hvq-tie"}), "contracts", mp):
                mt, mm = lm.apply(text.split("\n"), mp, m)
                self.assertNotEqual(mt, text, m.desc)
                # a guarded range beside a table is refused unaltered (fails closed): what counts is the change's own refusal
                probs = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                self.assertTrue(set(probs) - set(lv.lint_vpr(text, mp, "t.vpr", "t.vpr.map")), (name, m.cls, m.desc))
                counts[m.desc.partition(": ")[2]] = counts.get(m.desc.partition(": ")[2], 0) + 1
        self.assertEqual(sorted(counts), ["a keep row moved onto another element's ghost", "a keep row's guard changed", "a pointer's range in a keep row widened",
                                          "a quantified ghost tied at another index", "a quantified ghost tied to another element's ghost"])

    def test_two_ghosts_exchanged_in_every_row_are_refused_by_their_order(self):
        import lint_viper as lv

        count = 0
        for name in ("ro_keep_owned", "ro_keep_struct", "ro_keep_guarded", "ro_keep_hvq"):
            text, mp = self.load(f"../part_sp/{name}")
            for m in lm.generate(text.split("\n"), frozenset({"ro-arr-ghost-exchange"}), "contracts", mp):
                mt, mm = lm.apply(text.split("\n"), mp, m)
                self.assertNotEqual(mt, text, m.desc)
                probs = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
                self.assertTrue(any("do not follow the order" in x for x in set(probs) - set(lv.lint_vpr(text, mp, "t.vpr", "t.vpr.map"))), (name, m.desc, probs[:5]))
                count += 1
        self.assertGreaterEqual(count, 3)

    def test_two_leaves_of_one_element_exchanged_are_refused_by_their_members(self):
        # Audit PL SF2: no order changes, the leaves share the number; the ghost's member path says which leaf it holds
        import lint_viper as lv

        for name in ("ro_keep_leaves", "ro_keep_members_apart"):
            text, mp = self.load(f"../part_sp/{name}")
            muts = [m for m in lm.generate(text.split("\n"), frozenset({"ro-arr-ghost-exchange"}), "contracts", mp) if "`hv_e0_m0` and `hv_e0_m1`" in m.desc]
            self.assertEqual(len(muts), 1, name)
            mt, mm = lm.apply(text.split("\n"), mp, muts[0])
            probs = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
            self.assertTrue(any("does not end in its members" in x for x in probs), (name, [x[:300] for x in probs[:5]]))

    def test_every_change_to_a_copys_flags_row_is_refused(self):
        import lint_viper as lv

        for name in ("ro_copy_ok", "ro_copy_wrong", "ro_copy_write_copy", "ro_copy_vac"):
            text, mp = self.load(name)
            muts = lm.generate(text.split("\n"), frozenset({"ro-arr-copy-flags"}), "contracts", mp)
            self.assertEqual(len(muts), 5, name)
            for m in muts:
                mt, mm = lm.apply(text.split("\n"), mp, m)
                self.assertNotEqual(mt, text, m.desc)
                self.assertTrue(any("outside the shapes" in p for p in lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")), (name, m.desc))

    def test_the_widened_array_member_is_consistent_in_all_but_the_allocation(self):
        import lint_viper as lv

        text, mp = self.load("ro_arr_elems")
        muts = lm.generate(text.split("\n"), frozenset({"ro-arr-length-widened"}), "contracts", mp)
        self.assertEqual(len(muts), 1, [m.desc for m in muts])
        mt, mm = lm.apply(text.split("\n"), mp, muts[0])
        probs = lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")
        self.assertTrue(any("not those of `alloc_struct_1_R`" in p for p in probs), [p[:300] for p in probs[:6]])


class RoGpClassTests(unittest.TestCase):
    """Record 0078 item 11 (b) (S15 Part P): the classes over a pointer global whose initial value is a read-only block's address, on `testdata/part_sp/ro_gp_*.vpr`."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_sp"
    NAMES = ("ro_gp_holder", "ro_gp_only", "ro_gp_designation", "ro_gp_reversed", "ro_gp_scalar", "ro_gp_lend_range", "ro_gp_lend_argument", "ro_gp_lend_own_place", "ro_gp_lend_member", "ro_gp_leaf", "ro_gp_kinds", "ro_gp_lend_two", "ro_gp_guarded", "ro_gp_wf",
             "ro_gp_guarded_range", "ro_gp_two_guarded", "ro_gp_two_members", "ro_gp_two_calls", "ro_gp_range_behind_call", "ro_gp_three_calls",
             "ro_gp_two_statements", "ro_gp_two_guards", "ro_gp_two_ranges", "ro_gp_two_in_expression")

    def mutants(self, name, classes, scope):
        import lint_viper as lv

        text = (self.DATA / f"{name}.vpr").read_text(encoding="utf-8")
        mp = (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")
        lines = text.split("\n")
        base = set(lv.lint_vpr(text, mp, "t.vpr", "t.vpr.map"))
        out = []
        for m in lm.generate(lines, frozenset(classes), scope, mp):
            mt, mm = lm.apply(lines, mp, m)
            self.assertNotEqual(mt, text, m.desc)
            out.append((m, lines[m.line - 1].strip(), set(lv.lint_vpr(mt, mm, "t.vpr", "t.vpr.map")) - base))
        return out

    def test_the_classes(self):
        self.assertEqual(sorted(lm.RO_GP_CLASSES), ["ro-gp-address-spelled", "ro-gp-address-stored", "ro-gp-between-calls", "ro-gp-designation", "ro-gp-guard", "ro-gp-other-call", "ro-gp-range-row", "ro-gp-term-dropped", "ro-gp-value-row"])
        self.assertFalse(lm.RO_GP_CLASSES & lm.RO_ARR_CLASSES)

    def test_every_class_has_mutants_and_the_lint_refuses_them(self):
        seen = {c: 0 for c in lm.RO_GP_CLASSES}
        for name in self.NAMES:
            for scope in ("trusted", "contracts"):
                for m, line, found in self.mutants(name, lm.RO_GP_CLASSES, scope):
                    seen[m.cls] += 1
                    # a value pointed at another block that every holder holds too: the source alone says which block it is
                    if m.cls == "ro-gp-value-row" and "another block's" in m.desc and not found:
                        continue
                    self.assertTrue(found, (name, scope, m.cls, m.desc))
        for c, n in seen.items():
            self.assertGreater(n, 0, c)

    def test_a_stored_address_is_refused_by_its_own_rule(self):
        # Audit PL SF5: the spelling code writes, `loc(block_of(ga_K), offset_of(ga_K) + 0)`, and its neighbours
        muts = self.mutants("ro_gp_guarded", {"ro-gp-address-stored"}, "contracts")
        self.assertEqual(len(muts), 3, [m.desc for m, _l, _f in muts])
        for m, _line, found in muts:
            self.assertTrue(any("stores the address" in x for x in found), (m.desc, [x[:200] for x in found]))


class RoGuardClassTests(unittest.TestCase):
    """Record 0078 item 13 (S15 session 5): the classes over the texts beside a guarded range place, on `testdata/part_sp/ro_guard_*.vpr`."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_sp"
    NAMES = ("ro_guard_rows", "ro_guard_framed", "ro_guard_two")

    mutants = RoGpClassTests.mutants

    def test_the_classes(self):
        self.assertEqual(sorted(lm.RO_GUARD_CLASSES), ["ro-guard-cover", "ro-guard-cover-atom", "ro-guard-rows-hidden"])
        self.assertFalse(lm.RO_GUARD_CLASSES & (lm.RO_ARR_CLASSES | lm.RO_GP_CLASSES | lm.FREEZE_CLASSES))

    def test_every_class_has_mutants_and_the_lint_refuses_them(self):
        seen = {c: 0 for c in lm.RO_GUARD_CLASSES}
        for name in self.NAMES:
            for m, _line, found in self.mutants(name, lm.RO_GUARD_CLASSES, "contracts"):
                seen[m.cls] += 1
                self.assertTrue(found, (name, m.cls, m.desc))
                self.assertTrue(any("read-only" in x for x in found), (name, m.cls, m.desc, [x[:200] for x in found]))
        for c, n in seen.items():
            self.assertGreater(n, 0, c)

    def test_the_rows_are_hidden_at_the_return_and_at_the_call(self):
        muts = self.mutants("ro_guard_rows", {"ro-guard-rows-hidden"}, "contracts")
        self.assertEqual(sorted({m.desc.split(":")[0] for m, _l, _f in muts}), ["f_grd__0", "f_main__1"])

    def test_the_cover_mutant_reads_the_block(self):
        muts = self.mutants("ro_guard_framed", {"ro-guard-cover"}, "contracts")
        self.assertGreaterEqual(len(muts), 2)
        for m, _line, _found in muts:
            self.assertIn("(loc(GB_K__0(), 0).v_int == 1) && (((block_of(", m.edits[m.line])


class WfOwnTieClassTests(unittest.TestCase):
    """Record 0082 item 5 (b): the class over the tie of a formal's own scalar ghost, on `testdata/part_sp/wf_own_tie.vpr`."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_sp"

    mutants = RoGpClassTests.mutants

    def test_the_mutants_are_refused(self):
        muts = self.mutants("wf_own_tie", {"wf-own-tie"}, "contracts")
        self.assertEqual(len(muts), 3, [m.desc for m, _l, _f in muts])
        for m, _line, found in muts:
            self.assertTrue(any("a tie of a scalar ghost that is no element's" in x for x in found), (m.desc, [x[:200] for x in found]))


class CmClassTests(unittest.TestCase):
    """Record 0078 item 10 (S15 session 5, Part M): the classes over the words, the freezes, `program_start`, the atoms and the rows of members that are `const`, on `testdata/part_sp/cm_*.vpr`."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_sp"
    NAMES = ("cm_local", "cm_two", "cm_array", "cm_global", "cm_heap", "cm_object", "cm_lend_member")

    mutants = RoGpClassTests.mutants

    def test_the_classes(self):
        self.assertEqual(sorted(lm.CM_CLASSES), ["cm-array-freeze-gone", "cm-array-word-added", "cm-atom-half", "cm-atom-write", "cm-aw-amount", "cm-aw-back", "cm-aw-elsewhere", "cm-aw-entry", "cm-aw-mutable", "cm-aw-share-all", "cm-aw-share-amount", "cm-aw-share-guard", "cm-aw-source", "cm-block-half", "cm-freeze-leaf", "cm-freeze-pair", "cm-global-half", "cm-global-loop-write", "cm-global-write", "cm-object-leaf", "cm-row-ge", "cm-row-temp", "cm-word-dropped",
                                                  "cm-word-leaf", "cm-word-renamed"])

    def test_every_class_has_mutants_and_the_lint_refuses_them(self):
        seen = set()
        for name in self.NAMES:
            with self.subTest(name):
                muts = self.mutants(name, lm.CM_CLASSES, "contracts")
                self.assertTrue(muts)
                for m, _line, found in muts:
                    seen.add(m.cls)
                    # a word changed in a file whose only freezes are of `const` objects (frozen whole whatever the word says) states no amount the text relies on: the word has no other witness
                    if name == "cm_object" and m.cls.startswith("cm-word-"):
                        continue
                    self.assertTrue(found, (name, m.cls, m.desc))
        # no local array of structures and no loop over a global here: `CmCarrClassTests` has them
        # nor a written atom of a loop: `CmAwClassTests`
        self.assertEqual(sorted(seen), sorted(c for c in lm.CM_CLASSES - {"cm-array-freeze-gone", "cm-array-word-added", "cm-global-loop-write"} if not c.startswith("cm-aw-")))


class CmCarrClassTests(unittest.TestCase):
    """Record 0078 item 10, "Clarified in session 6" (S15 session 6, Part E): the `cm-` and freeze classes over arrays of structures with a `const` member, on `testdata/part_sp/cm_carr_*.vpr`: each class
    that has a text to change there generates a mutant, and the lint refuses every one."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_sp"
    NAMES = ("cm_carr_local", "cm_carr_member", "cm_carr_global", "cm_carr_range", "cm_carr_loop", "cm_carr_gloop", "cm_carr_gmember", "cm_carr_mixed")
    NETS = ("cm-array-freeze-gone", "cm-array-word-added", "cm-global-write", "cm-global-loop-write", "cm-atom-half", "cm-word-dropped", "cm-word-leaf", "cm-word-renamed", "freeze-call-dropped", "freeze-count-less", "freeze-count-more", "freeze-type-swapped",
            "freeze-sarr-flag-dropped", "freeze-sarr-hole", "freeze-exit-whole", "freeze-exit-dropped", "freeze-loop-row-amount", "freeze-ensures-whole", "freeze-method-tagged", "cm-row-temp")

    def test_every_mutant_is_refused(self):
        import lint_viper as lv
        seen = set()
        for name in self.NAMES:
            with self.subTest(name):
                lines = (self.DATA / f"{name}.vpr").read_text(encoding="utf-8").split("\n")
                map_text = (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "F"), [])
                made = lm.generate(lines, frozenset(lm.CM_CLASSES | lm.FREEZE_CLASSES), "contracts", map_text)
                self.assertTrue(made)
                for m in made:
                    seen.add(m.cls)
                    text, mapped = lm.apply(lines, map_text, m)
                    self.assertNotEqual(lv.lint_vpr(text, mapped, "F"), [], (name, m.cls, m.desc))
        self.assertLessEqual(set(self.NETS), seen)


class RankClassTests(unittest.TestCase):
    """Record 0088 item 1a: the `rank-` classes over one order in a contract, one in code behind its row and one behind a guarded row, and a second method with two rows behind opposite guards; the lint's own
    rule refuses every mutant."""

    CLASSES = ("rank-axiom", "rank-edge-dropped", "rank-index-turned", "rank-index-weak", "rank-one-dropped", "rank-one-weakened", "rank-op", "rank-plain-offsets", "rank-refs-swapped",
               "rank-row-of-two-dropped")

    def setUp(self):
        import test_lint_viper as tlv
        fx = tlv.PointerOrderTests("test_the_shapes_are_accepted")
        guard = f"((({fx.order(fx.A, fx.B, '<=')}) ? 1 : 0) != 0)"
        self.lines = fx.program([f"  assert {fx.one()}", f"  res := (({fx.order()}) ? 1 : 0) != 0", f"  assert {fx.one(fx.B, fx.A)}", f"  res := {guard} && (({fx.order(fx.B, fx.A, '>=')}) ? 1 : 0) != 0"],
                                requires=[f"!(({fx.one()}) && ({fx.order(fx.A, fx.B, '>')}))"])
        value = f"((({fx.order()}) ? 1 : 0) != 0)"
        self.pair = ["method g__2(p_p__0: Ref, p_q__1: Ref)", "  decreases", "{", "  var v_p__0: Ref", "  var v_q__1: Ref", f"  assert (v_c__9 != 0) ==> ({fx.one()})",
                     f"  res := ((v_c__9 != 0) && {value}) ? 1 : 0", f"  assert (!(v_c__9 != 0)) ==> ({fx.one()})", f"  res := ((v_c__9 != 0) || {value}) ? 1 : 0", "}"]
        self.lines = self.lines + self.pair

    @staticmethod
    def problems(lines):
        import lint_viper as lv
        src, decls, _seq, _blocks = lv.masked_source("\n".join(lines))
        found = []
        lv.lint_pointer_order(src, decls, lambda n, why: found.append(why))
        return found

    def test_the_classes(self):
        self.assertEqual(sorted(lm.RANK_CLASSES), sorted(self.CLASSES))
        self.assertTrue(lm.RANK_CLASSES <= set(lm.CLASSES))
        self.assertFalse(lm.RANK_CLASSES & (lm.LEND_CLASSES | lm.HELD_CLASSES | lm.KEPT_CLASSES))

    def test_every_class_has_mutants_and_the_rule_refuses_them(self):
        self.assertEqual(self.problems(self.lines), [])
        made = lm.generate(self.lines, lm.RANK_CLASSES, "contracts")
        self.assertEqual(sorted({m.cls for m in made}), sorted(self.CLASSES))
        self.assertEqual(lm.generate(self.lines, lm.RANK_CLASSES, "trusted"), [])
        for m in made:
            with self.subTest(m.cls, what=m.desc, line=m.line):
                text, _map = lm.apply(self.lines, None, m)
                self.assertNotEqual(text, "\n".join(self.lines))
                self.assertNotEqual(self.problems(text.split("\n")), [], (m.cls, m.desc))

    def test_a_file_without_an_order_has_no_mutant(self):
        self.assertEqual(lm.generate(["method f()", "  requires true", "{", "}"], lm.RANK_CLASSES, "contracts"), [])

    def test_each_of_two_rows_of_opposite_guards_is_dropped_alone(self):
        made = lm.generate(self.lines, frozenset({"rank-row-of-two-dropped"}), "contracts")
        rows = [n for n, l in enumerate(self.lines, start=1) if "(v_c__9 != 0)" in l and l.startswith("  assert")]
        self.assertEqual(len(rows), 2)
        self.assertEqual(sorted(sorted(m.drops) for m in made), [[k] for k in rows])
        for m in made:
            text, _map = lm.apply(self.lines, None, m)
            self.assertTrue(any("in code with no row" in p for p in self.problems(text.split("\n"))), m.desc)

    def test_rows_of_one_guard_or_a_single_row_are_no_pair(self):
        cls = frozenset({"rank-row-of-two-dropped"})
        same = [l.replace("(!(v_c__9 != 0))", "(v_c__9 != 0)") for l in self.lines]
        self.assertEqual(lm.generate(same, cls, "contracts"), [])
        single = [l for l in self.lines if "(!(v_c__9 != 0))" not in l]
        self.assertEqual(lm.generate(single, cls, "contracts"), [])

    def test_conjuncts_that_a_row_already_stated_are_not_mutated(self):
        fx_lines = self.lines[:-len(self.pair)]
        at = next(i for i, l in enumerate(fx_lines) if l.startswith("  res :="))
        fx_lines.insert(at + 1, fx_lines[next(i for i, l in enumerate(fx_lines) if "requires" in l)].replace("requires", "assert"))
        made = lm.generate(fx_lines, frozenset({"rank-one-dropped", "rank-one-weakened"}), "contracts")
        self.assertFalse([m for m in made if m.line == at + 2], "the `assert` behind the row of the same two")


class CmAwClassTests(unittest.TestCase):
    """Record 0078 item 10, "A loop's written atom": the `cm-aw-` classes on `testdata/part_sp/cm_aw_*.vpr`: each generates a mutant, and the lint refuses every one."""

    DATA = Path(__file__).resolve().parent / "testdata" / "part_sp"
    NAMES = ("cm_aw_local", "cm_aw_param", "cm_aw_array", "cm_aw_null_array", "cm_aw_reads", "cm_aw_two_arrays", "cm_aw_unguarded", "cm_aw_two_atoms")

    def test_every_mutant_is_refused(self):
        import lint_viper as lv
        classes = frozenset(c for c in lm.CM_CLASSES if c.startswith("cm-aw-"))
        seen = set()
        for name in self.NAMES:
            with self.subTest(name):
                lines = (self.DATA / f"{name}.vpr").read_text(encoding="utf-8").split("\n")
                map_text = (self.DATA / f"{name}.vpr.map").read_text(encoding="utf-8")
                self.assertEqual(lv.lint_vpr("\n".join(lines), map_text, "F"), [])
                for m in lm.generate(lines, classes, "contracts", map_text):
                    seen.add(m.cls)
                    text, mapped = lm.apply(lines, map_text, m)
                    self.assertNotEqual(lv.lint_vpr(text, mapped, "F"), [], (name, m.cls, m.desc))
        self.assertEqual(sorted(seen), sorted(classes))


class AmountClassTests(unittest.TestCase):
    """Record 0086 item 11 (S19): the classes over the named amounts of calls, on `testdata/amounts`."""

    DATA = Path(__file__).resolve().parent / "testdata" / "amounts"
    NAMES = ("e20_ie11", "g_struct", "y_range_rd", "lit", "two_ranges", "st_consume_param")

    mutants = RoGpClassTests.mutants

    def test_the_classes(self):
        self.assertEqual(sorted(lm.AMOUNT_CLASSES), ["amt-after-row", "amt-barrier", "amt-between-call", "amt-cap-alone", "amt-doubled", "amt-guard-dropped", "amt-guard-swapped",
                                                     "amt-max", "amt-not-output", "amt-second-call", "amt-step-skipped", "amt-sum", "amt-turned", "amt-wildcard"])
        self.assertFalse(lm.AMOUNT_CLASSES & lm.LEND_CLASSES)

    def test_every_class_has_mutants_and_the_lint_refuses_them(self):
        seen = {c: 0 for c in lm.AMOUNT_CLASSES}
        for name in self.NAMES:
            for m, _line, found in self.mutants(name, lm.AMOUNT_CLASSES, "contracts"):
                seen[m.cls] += 1
                self.assertTrue(found, (name, m.cls, m.desc))
        for c, n in seen.items():
            self.assertGreater(n, 0, c)


class BoundClassTests(unittest.TestCase):
    """Record 0086 item 10 (b): the classes of the temporary that a call takes (`ba-*`), over the lowering's own text of `testdata/bound_args`."""

    DATA = Path(__file__).resolve().parent / "testdata" / "bound_args"
    NAMES = ("param", "two", "loop", "count", "leaf")

    mutants = RoGpClassTests.mutants

    def test_the_classes(self):
        self.assertEqual(sorted(lm.BOUND_CLASSES), ["ba-after-row", "ba-doubled", "ba-memory-written", "ba-operand-assigned", "ba-written-out"])
        self.assertFalse(lm.BOUND_CLASSES & (lm.LEND_CLASSES | lm.AMOUNT_CLASSES))

    def test_every_class_has_mutants_and_the_rule_refuses_them(self):
        seen = {c: 0 for c in lm.BOUND_CLASSES}
        for name in self.NAMES:
            for m, _line, found in self.mutants(name, lm.BOUND_CLASSES, "contracts"):
                seen[m.cls] += 1
                self.assertTrue(any("decision 0086 item 10" in p for p in found), (name, m.cls, m.desc, found))
        for c, n in seen.items():
            self.assertGreater(n, 0, c)


class GroupLoopRowClassTests(unittest.TestCase):
    """Record 0087 item 5 (M4.8, S21): the `gl-` classes over the held groups' rows at a loop, on `test_lint_viper.HELD_LOOP_VPR` (a holder and the entry with a call that keeps, a loop that carries no group and a
    holder with no such call)."""

    def test_the_classes(self):
        self.assertEqual(sorted(lm.GL_CLASSES), ["gl-category", "gl-end-run-dropped", "gl-entry-run-dropped", "gl-live-compared", "gl-live-elsewhere", "gl-row-doubled", "gl-row-dropped", "gl-rows-swapped", "gl-run-early", "gl-run-planted", "gl-runs-dropped", "gl-share"])
        for other in (lm.LEND_CLASSES, lm.HELD_CLASSES, lm.FQ_CLASSES, lm.RO_CLASSES, lm.LIT_CLASSES, lm.WINDOW_CLASSES, lm.OFFSET_CLASSES, lm.FNPTR_CLASSES):
            self.assertFalse(lm.GL_CLASSES & other)

    def test_every_class_has_mutants_and_the_lint_refuses_them(self):
        import lint_viper as lv
        import test_lint_viper as tl

        lines = tl.HELD_LOOP_VPR.split("\n")
        mp = tl.HeldGroupLoopRowTests.mapped(tl.HELD_LOOP_VPR)
        self.assertEqual(lv.lint_vpr(tl.HELD_LOOP_VPR, mp, "t.vpr", "t.vpr.map"), [])
        made = lm.generate(lines, lm.GL_CLASSES, "contracts", mp)
        self.assertEqual(sorted({m.cls for m in made}), sorted(lm.GL_CLASSES))
        # two loops with rows (the holder's and the entry's), and every other loop of the file takes a planted run
        self.assertEqual(sum(1 for m in made if m.cls == "gl-runs-dropped"), 2)
        self.assertEqual(sum(1 for m in made if m.cls == "gl-run-planted"), 2)
        # the liveness rows at the loops (two places of one group of `f` and of the entry's), and the comparisons of the returns
        self.assertEqual(sum(1 for m in made if m.cls == "gl-live-compared"), 12)
        self.assertEqual(sum(1 for m in made if m.cls == "gl-live-elsewhere"), sum(1 for l in lines if tl.HeldGroupLoopRowTests.COMPARED.match(l)))
        for m in made:
            with self.subTest(m.cls, line=m.line):
                text, mapped = lm.apply(lines, mp, m)
                self.assertNotEqual(text + str(mapped), tl.HELD_LOOP_VPR + mp, m.desc)
                self.assertNotEqual(lv.lint_vpr(text, mapped, "t.vpr", "t.vpr.map"), [], m.desc)

    def test_the_runs_dropped_are_refused_after_a_kept_liveness_share_and_after_a_pair_under_a_condition(self):
        import lint_viper as lv
        import test_lint_viper as tl

        for guarded in (False, True):
            lines = tl.HeldGroupLoopRowTests.live_callee(guarded)
            mp = tl.HeldGroupLoopRowTests.mapped("\n".join(lines))
            self.assertEqual(lv.lint_vpr("\n".join(lines), mp, "t.vpr", "t.vpr.map"), [])
            made = lm.generate(lines, frozenset({"gl-runs-dropped", "gl-entry-run-dropped", "gl-end-run-dropped"}), "contracts", mp)
            self.assertEqual(len(made), 6)
            for m in made:
                with self.subTest(m.cls, guarded=guarded, line=m.line):
                    text, mapped = lm.apply(lines, mp, m)
                    self.assertNotEqual(lv.lint_vpr(text, mapped, "t.vpr", "t.vpr.map"), [], m.desc)

    def test_no_mutant_of_the_trusted_scope(self):
        import test_lint_viper as tl

        self.assertEqual(lm.generate(tl.HELD_LOOP_VPR.split("\n"), lm.GL_CLASSES, "trusted"), [])


class JoinedRowClassTests(unittest.TestCase):
    """Record 0087 item 5 (M4.8, S21): the `gj-` classes over the joined rows at a loop, on `test_lint_viper.HELD_LOOP_VPR`."""

    def test_every_class_has_mutants_and_the_rule_refuses_them(self):
        import lint_viper as lv
        import test_lint_viper as tl

        self.assertEqual(sorted(lm.GJ_CLASSES), ["gj-const-field", "gj-dropped", "gj-operand"])
        self.assertFalse(lm.GJ_CLASSES & lm.GL_CLASSES)
        lines = tl.HELD_LOOP_VPR.split("\n")
        mp = tl.HeldGroupLoopRowTests.mapped(tl.HELD_LOOP_VPR)
        made = lm.generate(lines, lm.GJ_CLASSES, "contracts", mp)
        # two places of `f`'s loop with one joined row and of the entry's with three; a `const` cell stands in each of the four runs
        self.assertEqual({c: sum(1 for m in made if m.cls == c) for c in lm.GJ_CLASSES}, {"gj-dropped": 8, "gj-operand": 8, "gj-const-field": 4})
        for m in made:
            with self.subTest(m.cls, line=m.line):
                text, mapped = lm.apply(lines, mp, m)
                self.assertNotEqual(text + str(mapped), tl.HELD_LOOP_VPR + mp, m.desc)
                self.assertTrue([p for p in lv.lint_vpr(text, mapped, "t.vpr", "t.vpr.map") if "one joined row for each field" in p], m.desc)

    def test_no_mutant_of_the_trusted_scope(self):
        import test_lint_viper as tl

        self.assertEqual(lm.generate(tl.HELD_LOOP_VPR.split("\n"), lm.GJ_CLASSES, "trusted"), [])


class HeapSnapshotClassTests(unittest.TestCase):
    """Record 0087 item 5 (M4.8, S21): the `held-` classes over the snapshot of a heap place, on `test_lint_viper.HELD_HEAP_VPR`."""

    def test_every_mutant_is_refused(self):
        import lint_viper as lv
        import test_lint_viper as tl

        lines = tl.HELD_HEAP_VPR.split("\n")
        mp = tl.HeldHeapSnapshotTests.mapped(tl.HELD_HEAP_VPR)
        self.assertEqual(lv.lint_vpr(tl.HELD_HEAP_VPR, mp, "t.vpr", "t.vpr.map"), [])
        made = lm.generate(lines, lm.HELD_CLASSES, "contracts", mp)
        self.assertTrue({"held-term-dropped", "held-term-doubled", "held-share-changed", "held-block-other", "held-place-other", "held-cond-changed"} <= {m.cls for m in made})
        for m in made:
            with self.subTest(m.cls, line=m.line):
                text, mapped = lm.apply(lines, mp, m)
                self.assertNotEqual(lv.lint_vpr(text, mapped, "t.vpr", "t.vpr.map"), [], m.desc)


class CarriedGhostClassTests(unittest.TestCase):
    """Record 0087 items 2 and 4 (M4.8, S21): the `cg-` classes over a loop's carried ghosts, on `test_lint_viper.CARRIED_VPR` (a carried site with a guard and the user's site read through it)."""

    CG = {"cg-entry-dropped": 2, "cg-end-dropped": 2, "cg-assigned-again": 1, "cg-live-always": 2, "cg-guard-dropped": 2, "cg-end-stale": 1, "cg-end-early": 1, "cg-end-late": 1, "cg-conjunct-dropped": 2,
          "cg-conjunct-unguarded": 1, "cg-conjunct-assumed": 2, "cg-read-pointer": 3, "cg-read-member": 3, "cg-read-else": 3, "cg-entry-ghost": 1, "cg-guard-everywhere": 1, "cg-no-site": 1}

    def test_the_classes(self):
        self.assertEqual(sorted(lm.CG_CLASSES), sorted(self.CG))
        for other in (lm.LEND_CLASSES, lm.HELD_CLASSES, lm.FQ_CLASSES, lm.RO_CLASSES, lm.LIT_CLASSES, lm.WINDOW_CLASSES, lm.OFFSET_CLASSES, lm.FNPTR_CLASSES, lm.GL_CLASSES, lm.GJ_CLASSES):
            self.assertFalse(lm.CG_CLASSES & other)

    def test_every_class_has_mutants_and_the_lint_refuses_them(self):
        import lint_viper as lv
        import test_lint_viper as tl

        text, mp = tl.CARRIED_VPR, tl.carried_map(tl.CARRIED_VPR)
        lines = text.split("\n")
        self.assertEqual([p for p in lv.lint_vpr(text, mp, "t.vpr", "t.vpr.map") if "record 0087 item" in p], [])
        made = lm.generate(lines, lm.CG_CLASSES, "contracts", mp)
        self.assertEqual({c: sum(1 for m in made if m.cls == c) for c in {m.cls for m in made}}, self.CG)
        for m in made:
            with self.subTest(m.cls, line=m.line, desc=m.desc):
                mutant, mapped = lm.apply(lines, mp, m)
                self.assertNotEqual(mutant + str(mapped), text + mp, m.desc)
                self.assertTrue([p for p in lv.lint_vpr(mutant, mapped, "t.vpr", "t.vpr.map") if "record 0087 item" in p], m.desc)

    def test_no_mutant_of_the_trusted_scope(self):
        import test_lint_viper as tl

        self.assertEqual(lm.generate(tl.CARRIED_VPR.split("\n"), lm.CG_CLASSES, "trusted"), [])


class AtomReadRowClassTests(unittest.TestCase):
    """Record 0087 item 7 (M4.8, S21): the `ar-` classes over the rows of a written atom's own read and the restated exemption beside them, on the lowering case `scripts/testdata/atom_reads`."""

    AR = {"ar-kind": 0, "ar-entry-dropped": 1, "ar-end-dropped": 1, "ar-weakened": 2, "ar-assumed": 2, "ar-category": 2, "ar-message": 2, "ar-entry-early": 1, "ar-end-early": 1,
          "ar-stated-guard": 1, "ar-stated-dropped": 1, "ar-stated-other-guard": 1, "ar-stated-offset": 1, "ar-stated-token": 1}

    def test_the_classes(self):
        self.assertEqual(sorted(lm.AR_CLASSES), sorted(self.AR))
        for other in (lm.CG_CLASSES, lm.LEND_CLASSES, lm.HELD_CLASSES, lm.FQ_CLASSES, lm.RO_CLASSES, lm.LIT_CLASSES, lm.WINDOW_CLASSES, lm.OFFSET_CLASSES, lm.FNPTR_CLASSES, lm.GL_CLASSES, lm.GJ_CLASSES):
            self.assertFalse(lm.AR_CLASSES & other)

    def test_every_class_has_mutants_and_the_lint_refuses_them(self):
        import lint_viper as lv
        import test_lint_viper as tl

        text, mp = tl.ATOM_READS_DATA.read_text(), Path(str(tl.ATOM_READS_DATA) + ".map").read_text()
        lines = text.split("\n")
        self.assertEqual(lv.lint_vpr(text, mp, "t.vpr", "t.vpr.map"), [])
        made = lm.generate(lines, lm.AR_CLASSES, "contracts", mp)
        self.assertEqual({c: sum(1 for m in made if m.cls == c) for c in {m.cls for m in made}}, {c: n for c, n in self.AR.items() if n})
        for m in made:
            with self.subTest(m.cls, line=m.line, desc=m.desc):
                mutant, mapped = lm.apply(lines, mp, m)
                self.assertNotEqual(mutant + str(mapped), text + mp, m.desc)
                rule = "offset_of(<pointer>) == 0" if m.cls.startswith("ar-stated-") else "record 0087 item 7"
                self.assertTrue([p for p in lv.lint_vpr(mutant, mapped, "t.vpr", "t.vpr.map") if rule in p], m.desc)

    def test_the_other_kinds_text_at_every_row_is_refused(self):
        # the lowering case's atom has no text, so its kind is not to be seen there: the two loops of `test_lint_viper.ATOM_ROWS_VPR`, whose atom is an `owns_block`
        import lint_viper as lv
        import test_lint_viper as tl

        for atom, order in (("owns_block(p->q)", ""), ("owns(*p->q)", tl.ATOM_ORDER_WORDS)):
            lines, mp = tl.ATOM_ROWS_VPR.split("\n"), tl.atom_map(tl.ATOM_ROWS_VPR, atom=atom, order=order)
            made = lm.generate(lines, frozenset({"ar-kind"}), "contracts", mp)
            self.assertEqual(len(made), 1)
            mutant, mapped = lm.apply(lines, mp, made[0])
            self.assertTrue([p for p in lv.lint_vpr(mutant, mapped, "t.vpr", "t.vpr.map") if "the words on the order of the reads" in p])

    def test_no_mutant_of_the_trusted_scope(self):
        import test_lint_viper as tl

        self.assertEqual(lm.generate(tl.ATOM_READS_DATA.read_text().split("\n"), lm.AR_CLASSES, "trusted", ""), [])


if __name__ == "__main__":
    unittest.main()
