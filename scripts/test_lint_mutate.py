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
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import lint_mutate as lm  # noqa: E402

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


def write_text_lint(root: Path, name: str, text: str, source: str) -> Path:
    d = root / name
    d.mkdir()
    (d / "lint_viper.py").write_text(f"ORIGINAL = {text!r}\n" + source)
    return d


if __name__ == "__main__":
    unittest.main()
