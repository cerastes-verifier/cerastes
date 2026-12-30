#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test of scripts/viper_mutate.py (record 0067 item 2).

The twins of the check itself: a mutant that drops the row that produces the test's expected error must be KILLED (the error is lost: the
twin exercises the row); a mutant that drops a row the twin is not about must SURVIVE (Silicon reports exactly the base's errors); a mutation that
Silicon cannot read is INVALID, never a survivor; `--rows expected` mutates only the rows that map to the expected C lines.  The Silicon runs of the
last class are real.  The pinned tools are read from build/env.sh (rt.load_env(), as the other self-tests do, so that check.sh needs no `. build/env.sh`)
or from the environment.  Without them the class is skipped, and said to be skipped, unless CERASTES_REQUIRE_E2E=1 (scripts/check.sh sets it), in which
case it FAILS: a missing Silicon must not switch the check's own self-test off."""

import os
import random
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import viper_mutate as vm  # noqa: E402
import run_tests as rt  # noqa: E402

# a method with two checked rows: line 4 (`assert x > 1`, fails for the caller's bound x > 0) and line 5 (`assert x > 0`, holds)
SMALL = """method m(x: Int)
  requires x > 0
{
  assert x > 1
  assert x > 0
  assert x > -1 && -5 < x
}
"""
SMALL_MAP = "\n".join(["2\tnot.wellformed\tinternal\tt.c\t1\t1\tinternal",
                       "4\tassert.failed\tassertion\tt.c\t5\t3\tthe first check",
                       "5\tassert.failed\tassertion\tt.c\t7\t3\tthe second check",
                       "6\tassert.failed\tassertion\tt.c\t9\t3\tthe third check", ""])


TOOL_KEYS = ("CERASTES_JAVA", "SILICON_JAR", "Z3_EXE")


def pinned_tools(environ=None, load=None) -> dict[str, str]:
    """The pinned tools that exist: from build/env.sh (authoritative, as rt.load_env), else the environment.  A path that is not a file is missing."""
    env = (rt.load_env() if load is None else load()) if environ is None else environ
    return {k: env[k] for k in TOOL_KEYS if k in env and Path(env[k]).is_file()}


def silicon_gate(tools: dict[str, str], require: bool):
    """Class decorator for the tests that run Silicon: they run when all three tools exist; else they are skipped, or fail when `require`."""
    if all(k in tools for k in TOOL_KEYS):
        return lambda cls: cls
    reason = "SKIPPED: " + ", ".join(k for k in TOOL_KEYS if k not in tools) + " missing (`. build/env.sh`; scripts/bootstrap.sh)"
    if require:
        def fail(cls):
            def set_up_class():
                raise AssertionError(f"CERASTES_REQUIRE_E2E=1 but {reason}")
            cls.setUpClass = staticmethod(set_up_class)
            return cls
        return fail
    return unittest.skip(reason)


def e2e_required() -> bool:
    return os.environ.get("CERASTES_REQUIRE_E2E") == "1"


TOOLS = pinned_tools()


class MapTests(unittest.TestCase):
    def test_a_map_line_is_read_and_a_marked_id_keeps_its_reason(self):
        rows = vm.parse_map("7\tassert.failed[insufficient.permission]\tassertion\tt.c\t3\t1\tmsg\n8\tassert.failed\tassertion\tt.c\t4\t1\tmsg\n")
        self.assertEqual((rows[0].viper_id, rows[0].reason, rows[0].line), ("assert.failed", "insufficient.permission", 3))
        self.assertEqual((rows[1].viper_id, rows[1].reason), ("assert.failed", ""))

    def test_a_header_path_of_the_map_is_read_normalized_as_the_expect_line_names_it(self):
        rows = vm.parse_map("4\tassert.failed\tpostcondition\ttests/scalar/negative/../headers/bad.h\t7\t1\tm\n5\tassert.failed\tcheck\t\t3\t1\tm\n")
        self.assertEqual([r.file for r in rows], ["tests/scalar/headers/bad.h", ""])
        err = rt.ReportedError("assert", "assertion.false", 4, "t.vpr", "Assert might fail. Assertion might not hold. (t.vpr@4.3)")
        exp = rt.parse_header("// expect: error postcondition @ tests/scalar/headers/bad.h:L7\n", ".c")
        self.assertEqual(vm.map_errors([err], rows), (vm.expected_mapped(exp, "tests/scalar/negative/t.c"), []))

    def test_a_malformed_map_is_refused(self):
        with self.assertRaises(ValueError):
            vm.parse_map("7\tassert.failed\tassertion\n")

    def test_the_three_marked_ids_are_read_and_every_other_bracket_is_refused(self):
        def one(vid):
            return vm.parse_map(f"7\t{vid}\tfold\tt.c\t3\t1\tmsg\n")[0]

        for vid, reason in sorted(vm.MARKED_IDS):
            row = one(f"{vid}[{reason}]")
            self.assertEqual((row.viper_id, row.reason), (vid, reason))
        for vid in ("fold.failed[assertion.false", "fold.failed[]", "fold.failed[timeout]", "assert.failed[assertion.false]",
                    "apply.failed[assertion.false]", "fold.failed[insufficient.permission]]", "[assertion.false]"):
            with self.subTest(vid=vid):
                with self.assertRaises(ValueError):
                    one(vid)
        self.assertEqual(vm.MARKED_IDS, frozenset({("assert.failed", "insufficient.permission"), ("fold.failed", "assertion.false"),
                                                   ("fold.failed", "insufficient.permission")}))

    def test_two_marked_rows_of_one_line_are_told_apart_by_the_reason_and_every_other_pair_is_refused(self):
        def rows(*pairs):
            return vm.parse_map("".join(f"5\t{vid}\t{cat}\tt.c\t{line}\t1\t{cat} msg\n" for vid, cat, line in pairs))

        def fold_error(reason):
            return rt.ReportedError("fold", reason, 5, "t.vpr", "Folding P(x) might fail. Assertion false might not hold. (t.vpr@5.3)")

        both = rows(("fold.failed[assertion.false]", "fold", 3), ("fold.failed[insufficient.permission]", "leak", 9))
        self.assertEqual(vm.map_errors([fold_error("assertion.false")], both), (vm.Counts([("fold", "t.c", 3)]), []))
        self.assertEqual(vm.map_errors([fold_error("insufficient.permission")], both), (vm.Counts([("leak", "t.c", 9)]), []))
        mapped, problems = vm.map_errors([fold_error("receiver.null")], both)
        self.assertEqual((mapped, len(problems)), (vm.Counts(), 1))
        # the same rows twice are one row
        self.assertEqual(vm.map_errors([fold_error("assertion.false")], both + both), (vm.Counts([("fold", "t.c", 3)]), []))
        # a marked and an unmarked row, two unmarked rows, two rows of one reason and three rows are refused
        for bad in (rows(("fold.failed[assertion.false]", "fold", 3), ("fold.failed", "leak", 9)),
                    rows(("fold.failed", "fold", 3), ("fold.failed", "leak", 9)),
                    rows(("fold.failed[assertion.false]", "fold", 3), ("fold.failed[assertion.false]", "fold", 4)),
                    both + rows(("fold.failed[assertion.false]", "fold", 4))):
            mapped, problems = vm.map_errors([fold_error("assertion.false")], bad)
            self.assertEqual((mapped, len(problems)), (vm.Counts(), 1), bad)
        # one row alone is mapped whatever the reason, as before (the driver asks its reason; the harness compares categories)
        alone = rows(("fold.failed", "fold", 3))
        self.assertEqual(vm.map_errors([fold_error("assertion.false")], alone), (vm.Counts([("fold", "t.c", 3)]), []))

    def test_the_viper_id_of_a_message_comes_from_its_fixed_text(self):
        self.assertEqual(vm.viper_id_of("Assert might fail. Assertion x > 1 might not hold. (t.vpr@4.3--4.14)"), "assert.failed")
        self.assertEqual(vm.viper_id_of("Postcondition of m might not hold. Assertion false might not hold. (t.vpr@2.3)"), "postcondition.violated")
        self.assertEqual(vm.viper_id_of("something else"), "unknown")

    def test_an_error_at_a_line_the_map_does_not_explain_is_a_problem_not_a_mapped_error(self):
        rows = vm.parse_map(SMALL_MAP)
        err = rt.ReportedError("assert", "assertion.false", 5, "t.vpr", "Assert might fail. Assertion false might not hold. (t.vpr@5.3)")
        wrong_id = rt.ReportedError("call", "assertion.false", 4, "t.vpr", "Method call might fail. Assertion false might not hold. (t.vpr@4.3)")
        self.assertEqual(vm.map_errors([err], rows)[0], vm.Counts([("assertion", "t.c", 7)]))
        mapped, problems = vm.map_errors([wrong_id], rows)
        self.assertEqual((mapped, len(problems)), (vm.Counts(), 1))


class InternalNoteTests(unittest.TestCase):
    """Record 0088 item 2c: a listed `internal-note` row is expected in the base run and is never a row to mutate."""

    HEADER = "// expect: error check @ L5\n// expect: internal-note the framing of a read @ L9\n"
    LINES = ["method f_g__0()", "{", "  assert a == b", "  assert c == d", "}"]
    MAP = "3\tassert.failed\tcheck\tt.c\t5\t1\tm\n4\tassert.failed\tinternal\tt.c\t9\t1\tthe framing of a read\n"

    def case(self, rows_map=MAP, header=HEADER, lines=None):
        exp = rt.parse_header(header, ".c")
        return vm.Case("t.c", "c23", lines or self.LINES, rows_map, vm.parse_map(rows_map), vm.expected_mapped(exp, "t.c"))

    def test_a_listed_note_is_an_internal_report_of_the_base_run(self):
        self.assertEqual(self.case().expected, vm.Counts([("check", "t.c", 5), ("internal", "t.c", 9)]))
        two = self.HEADER + "// expect: internal-note another row @ L9\n"
        self.assertEqual(self.case(header=two).expected[("internal", "t.c", 9)], 2)
        errs = [rt.ReportedError("assert", "assertion.false", n, "t.vpr", f"Assert might fail. Assertion might not hold. (t.vpr@{n}.3)") for n in (3, 4)]
        mapped, problems = vm.map_errors(errs, self.case().rows)
        self.assertEqual((mapped, problems), (self.case().expected, []))

    def test_the_note_s_row_is_never_a_target_and_its_line_makes_none(self):
        self.assertEqual(vm.row_targets(self.case(), frozenset(["assert-dropped"]), "expected")[0], [3])
        self.assertEqual(vm.row_targets(self.case(), frozenset(["assert-dropped"]), "all")[0], [3])
        # a user row at the note's line, where no error is expected: not a target for the note's sake
        other = "2\tassert.failed\tcheck\tt.c\t9\t1\tother\n"
        lines = ["method f_g__0()", "  assert e == f", "  assert a == b", "  assert c == d", "}"]
        self.assertEqual(vm.row_targets(self.case(rows_map=other + self.MAP, lines=lines), frozenset(["assert-dropped"]), "expected")[0], [3])


class FunctionTypeMapTests(unittest.TestCase):
    """Record 0076 item 5: the row's category is part of a `function-type` entry, as the harness compares it, so that a
    mutant that turns one row of an implementer into another at the same conversion is not a survivor."""

    MSG = "`f` does not satisfy `int (int)`: [{}] the row's message"

    def entry(self, row, vpr_line=4, c_line=18, viper_id="assert.failed"):
        return f"{vpr_line}\t{viper_id}\tfunction-type\tt.c\t{c_line}\t1\t{self.MSG.format(row)}\n"

    def test_the_category_of_an_entry_holds_its_row(self):
        rows = vm.parse_map(self.entry("leak") + self.entry("precondition", vpr_line=6))
        self.assertEqual([r.category for r in rows], ["function-type:leak", "function-type:precondition"])

    def test_an_entry_without_the_grammar_is_malformed(self):
        for message in ("the row's message", "`f` does not satisfy `K`: [function-type] m"):
            with self.subTest(message):
                with self.assertRaises(ValueError):
                    vm.parse_map(f"4\tassert.failed\tfunction-type\tt.c\t18\t1\t{message}\n")

    def test_the_expected_errors_hold_their_rows(self):
        exp = rt.parse_header("// expect: error function-type:leak @ L18\n// expect: error check @ L20\n", ".c")
        self.assertEqual(vm.expected_mapped(exp, "t.c"), vm.Counts([("function-type:leak", "t.c", 18), ("check", "t.c", 20)]))

    def test_a_mutant_that_changes_the_row_at_one_conversion_is_killed(self):
        rows = vm.parse_map(self.entry("leak", vpr_line=4) + self.entry("precondition", vpr_line=6))
        err = rt.ReportedError("assert", "assertion.false", 6, "t.vpr",
                               "Assert might fail. Assertion false might not hold. (t.vpr@6.3)")
        kind, detail = vm.judge({("function-type:leak", "t.c", 18)}, vm.Run(False, [err], None, 1.0, 1.0), rows)
        self.assertEqual(kind, "lost")
        self.assertIn("function-type:leak@L18", detail)


class VariantTests(unittest.TestCase):
    def kinds(self, body, kw="assert"):
        return {c: n for c, _d, n in reversed(vm.body_variants(body, "  ", kw))}

    def test_a_conjunct_is_dropped_first_and_last(self):
        v = [(d, n) for c, d, n in vm.body_variants("(A && B) && C", "  ", "assert") if c == "conjunct-dropped"]
        self.assertEqual([n for _d, n in v], ["  assert C", "  assert (A && B)"])

    def test_the_conjunct_chain_is_the_consequent_of_a_guarded_row(self):
        v = [n for c, _d, n in vm.body_variants("G ==> (A && B)", "  ", "ensures") if c == "conjunct-dropped"]
        self.assertEqual(v, ["  ensures G ==> B", "  ensures G ==> A"])

    def test_a_guard_becomes_true_and_a_true_guard_is_left(self):
        self.assertEqual([n for c, _d, n in vm.body_variants("G ==> C", "  ", "assert") if c == "guard-true"], ["  assert true ==> C"])
        self.assertEqual([n for c, _d, n in vm.body_variants("true ==> C", "  ", "assert") if c == "guard-true"], [])

    def test_the_guard_of_a_quantified_row_is_its_antecedent_not_the_header(self):
        v = [n for c, _d, n in vm.body_variants("forall k: Int :: { loc(b, k) } (0 <= k) ==> acc(loc(b, k).v_int)", "  ", "assert") if c == "guard-true"]
        self.assertEqual(v, ["  assert forall k: Int :: { loc(b, k) } true ==> acc(loc(b, k).v_int)"])

    def test_a_bound_is_widened_by_one_both_ways(self):
        v = [n for c, _d, n in vm.body_variants("0 <= k && k < n", "  ", "assert") if c == "bound-widened"]
        self.assertIn("  assert 0 <= (k + 1) && k < n", v)
        self.assertIn("  assert (0 - 1) <= k && k < n", v)
        self.assertIn("  assert 0 <= k && k < (n + 1)", v)

    def test_a_bound_under_a_guard_or_a_negation_makes_the_row_stronger_and_is_named_so(self):
        v = vm.body_variants("forall k: Int :: { loc(b, k) } 0 <= k && k < n ==> loc(b, k).v <= m", "  ", "assert")
        widened = [(c, d, t) for c, d, t in v if c.startswith("bound-")]
        # the first `<` and the first `<=` of the row, both in the guard: no mutant weakens this row
        self.assertEqual({c for c, _d, _t in widened}, {"bound-strengthened"})
        self.assertTrue(all("stronger" in d and "weaker" not in d for _c, d, _t in widened), widened)

        def classes(row):
            return {c for c, _d, _t in vm.body_variants(row, "  ", "assert") if c.startswith("bound-")}

        self.assertEqual(classes("G ==> a < b"), {"bound-widened"})
        self.assertEqual(classes("a < b ==> C"), {"bound-strengthened"})
        self.assertEqual(classes("!((x - y) < (-9) || 9 < (x - y))"), {"bound-strengthened"})
        self.assertEqual(classes("!(!(a < b))"), {"bound-widened"})
        self.assertEqual(classes("(a < b) == (c != 0)"), {"bound-moved"})
        self.assertEqual(classes("(((a <= b) ? 1 : 0) != 0)"), {"bound-widened"})
        self.assertEqual(classes("(((a <= b) ? 1 : 0) == 0)"), {"bound-strengthened"})

    def test_the_polarity_of_a_comparison_counts_every_guard_and_negation_around_it(self):
        def at(row):
            return vm.polarity(row, row.index("<"))

        self.assertEqual(at("x && (a < b ==> C) && D"), -1)
        self.assertEqual(at("(forall k: Int :: { f(k) } k < n ==> P(k))"), -1)
        self.assertEqual(at("(x && a < b) ==> C"), -1)
        self.assertEqual(at("P ==> (a < b) ==> C"), -1)
        self.assertEqual(at("(a < b ==> C) ==> D"), 1)
        self.assertEqual(at("x && (C ==> a < b)"), 1)
        self.assertEqual(at("(G ==> C) && a < b"), 1)
        self.assertEqual(at("a < b"), 1)
        self.assertEqual(at("old(a < b) && c"), 1)
        self.assertEqual(at("G ==> !(x || a < b)"), -1)
        self.assertEqual(at("b <==> a < c"), 0)
        self.assertEqual(at("(a < b) ? x : y"), 0)
        self.assertEqual(at("c ? a < b : y"), 1)
        self.assertEqual(at("c ? x : d ? a < b : y"), 1)
        self.assertEqual(at("f(a < b)"), 0)
        self.assertEqual(at("x == ((a < b) ? 2 : 3)"), 0)
        self.assertEqual(at("(((a < b) ? 1 : 0) != 0) && c"), 1)
        self.assertEqual(at("!(((a < b) ? 1 : 0) != 0)"), -1)

    def test_a_permission_comparison_is_not_widened(self):
        self.assertEqual([n for c, _d, n in vm.body_variants("perm(x.f) < write", "  ", "assert") if c == "bound-widened"], [])

    def test_an_explicit_amount_is_raised_to_write_and_write_is_left(self):
        self.assertEqual([n for c, _d, n in vm.body_variants("acc(x.f, p)", "  ", "requires") if c == "amount-raised"], ["  requires acc(x.f, write)"])
        self.assertEqual([n for c, _d, n in vm.body_variants("acc(x.f, write)", "  ", "requires") if c == "amount-raised"], [])
        self.assertEqual([n for c, _d, n in vm.body_variants("acc(x.f)", "  ", "requires") if c == "amount-raised"], [])

    def test_a_row_with_nothing_to_mutate_has_no_variant(self):
        self.assertEqual(vm.body_variants("x > 0 || y", "  ", "assert"), [])


class GenerateTests(unittest.TestCase):
    lines = SMALL.split("\n")
    rows = vm.parse_map(SMALL_MAP)

    def test_internal_rows_are_never_targets(self):
        self.assertEqual(vm.check_rows(self.lines, self.rows, None, "t.c"), [4, 5, 6])

    def test_expected_mode_keeps_the_rows_that_map_to_the_expected_line(self):
        self.assertEqual(vm.check_rows(self.lines, self.rows, {("t.c", 5)}, "t.c"), [4])
        self.assertEqual(vm.check_rows(self.lines, self.rows, {("t.c", 99)}, "t.c"), [])

    def test_the_classes_of_the_record_are_generated(self):
        muts = vm.generate(self.lines, [4, 5, 6])
        kinds = {m.cls for m in muts}
        self.assertTrue({"assert-dropped", "conjunct-dropped", "bound-widened"} <= kinds, kinds)
        dropped = [m for m in muts if m.cls == "assert-dropped"]
        self.assertEqual(sorted(next(iter(m.drops)) for m in dropped), [4, 5, 6])

    def test_an_exhale_statement_is_dropped_by_its_own_class_in_methods_that_hold_a_target(self):
        lines = ["method m(x: Ref)", "{", "  exhale acc(x.f)", "  assert true", "}", "method n(y: Ref)", "{", "  exhale acc(y.f)", "  assert true", "}"]
        self.assertEqual(vm.exhale_rows(lines, [4]), [3])
        self.assertEqual(vm.exhale_rows(lines, [4, 9]), [3, 8])
        self.assertEqual(vm.exhale_rows(lines, []), [])
        muts = vm.generate(lines, [4])
        self.assertEqual([(m.cls, sorted(m.drops)) for m in muts if m.cls == "exhale-dropped"], [("exhale-dropped", [3])])
        self.assertEqual([m for m in vm.generate(lines, [4], frozenset({"assert-dropped"})) if m.cls == "exhale-dropped"], [])

    def test_a_class_not_asked_for_is_not_generated(self):
        self.assertEqual({m.cls for m in vm.generate(self.lines, [4, 5, 6], frozenset({"assert-dropped"}))}, {"assert-dropped"})

    def test_sampling_keeps_one_per_class_and_is_seeded(self):
        muts = vm.generate(self.lines, [4, 5, 6])
        a = vm.sample(muts, 1, random.Random("1:t.c"))
        b = vm.sample(muts, 1, random.Random("1:t.c"))
        self.assertEqual([m.desc for m in a], [m.desc for m in b])
        self.assertEqual(len({m.cls for m in a}), len(a))

    def test_a_dropped_row_keeps_the_numbering_and_loses_its_map_entries(self):
        mut = next(m for m in vm.generate(self.lines, [4], frozenset({"assert-dropped"})))
        from lint_mutate import apply
        text, map_text = apply(self.lines, SMALL_MAP, mut)
        self.assertEqual(len(text.split("\n")), len(self.lines))
        self.assertTrue(text.split("\n")[3].lstrip().startswith("//"))
        self.assertNotIn("\n4\t", "\n" + map_text)
        self.assertIn("\n5\t", "\n" + map_text)

# record 0073 item 10: a method's `decreases` clause is a check row of its own (the error is reported at the call); `measure-dropped` drops it
REC = """method f_f__1(n: Int)
  requires n >= 0
  decreases n
{
  if (n > 0) {
    f_f__1(n)
  }
}
method f_g__2(n: Int)
  decreases n
{
  var i: Int := n
  while (i > 0)
    decreases i
  { i := i - 1 }
}
method f_h__3(n: Int)
  decreases _
{
  f_h__3(n)
}
"""
REC_MAP = "\n".join(["3\ttermination.failed\ttermination\tt.c\t3\t3\tthe measure of `f`",
                     "6\ttermination.failed\ttermination\tt.c\t9\t5\tthe call",
                     "12\ttermination.failed\ttermination\tt.c\t15\t3\tthe measure of `g`",
                     "19\ttermination.failed\ttermination\tt.c\t21\t3\tthe call in h", ""])


# record 0077 item 13: a kept walk in the emitted shapes, small: a walk that may be left by a `return` (`stop`) or a `break` (`brk`), a give-back on
# the normal path and one in the landing, and a use of the whole list behind the landing's
WALK = """field nx: Ref
predicate PL_n(p: Ref) { (p != null) ==> (acc(p.nx) && acc(PL_n(p.nx), write)) }
predicate PW_n(x: Ref) { acc(PL_n(x), write) }
method f_walk__1(p_h__0: Ref, stop: Bool, brk: Bool)
  requires acc(PL_n(p_h__0), write)
  ensures acc(PL_n(p_h__0), write)
{
  var v: Ref
  var w_h_0: Ref
  var w_p_0: Ref
  var w_c_0: Ref
  v := p_h__0
  w_c_0 := null
  w_h_0 := v
  package acc(PW_n(v), write) --* acc(PW_n(w_h_0), write)
  while (v != null)
    invariant acc(PL_n(v), write)
    invariant acc(PW_n(v), write) --* acc(PW_n(w_h_0), write)
  {
    w_p_0 := v
    unfold acc(PL_n(v), write)
    v := v.nx
    if (stop) {
      if (v != w_p_0) {
        assert (w_p_0 != null) && (v == w_p_0.nx)
        package acc(PW_n(v), write) --* acc(PW_n(w_h_0), write) {
          unfold acc(PW_n(v), write)
          fold acc(PL_n(w_p_0), write)
          fold acc(PW_n(w_p_0), write)
          apply acc(PW_n(w_p_0), write) --* acc(PW_n(w_h_0), write)
        }
      }
      w_c_0 := v
      goto l_ret__1
    }
    if (brk) {
      if (v != w_p_0) {
        assert (w_p_0 != null) && (v == w_p_0.nx)
        package acc(PW_n(v), write) --* acc(PW_n(w_h_0), write) {
          unfold acc(PW_n(v), write)
          fold acc(PL_n(w_p_0), write)
          fold acc(PW_n(w_p_0), write)
          apply acc(PW_n(w_p_0), write) --* acc(PW_n(w_h_0), write)
        }
      }
      w_c_0 := v
      goto l_brk__1
    }
    if (v != w_p_0) {
      assert (w_p_0 != null) && (v == w_p_0.nx)
      package acc(PW_n(v), write) --* acc(PW_n(w_h_0), write) {
        unfold acc(PW_n(v), write)
        fold acc(PL_n(w_p_0), write)
        fold acc(PW_n(w_p_0), write)
        apply acc(PW_n(w_p_0), write) --* acc(PW_n(w_h_0), write)
      }
    }
  }
  label l_brk__1
  w_c_0 := v
  if (perm(acc(PW_n(w_c_0), write) --* acc(PW_n(w_h_0), write)) > none) {
    fold acc(PW_n(w_c_0), write)
    apply acc(PW_n(w_c_0), write) --* acc(PW_n(w_h_0), write)
    unfold acc(PW_n(w_h_0), write)
  }
  goto l_end
  label l_ret__1
  if (w_r_0 && (perm(acc(PW_n(w_c_0), write) --* acc(PW_n(w_h_0), write)) > none)) {
    fold acc(PW_n(w_c_0), write)
    apply acc(PW_n(w_c_0), write) --* acc(PW_n(w_h_0), write)
    unfold acc(PW_n(w_h_0), write)
  }
  label l_end
  assert perm(PL_n(p_h__0)) == write
}
"""
# the same with the ghost that says the walk ran, declared and set, so that Silicon reads the landing's guard
WALK = WALK.replace("  var w_c_0: Ref\n", "  var w_c_0: Ref\n  var w_r_0: Bool\n").replace("  w_h_0 := v\n", "  w_h_0 := v\n  w_r_0 := true\n")




# the same of a walk over a user's predicate (record 0077 item 11): the wand carries the clause's conditions, the ghosts are written behind the step, the
# step's `else` packages the wand again where a ghost changed, and the give-back asks for the cursor's instance too; `assume v != w_p_0` stands for the
# liveness cells that keep the two apart in the emitted text
WALK_K2 = """field nx: Ref
predicate PL_n(p: Ref) { (p != null) ==> (acc(p.nx) && acc(PL_n(p.nx), write)) }
predicate PW_n(x: Ref) { acc(PL_n(x), write) }
function pg_len(x: Ref): Int
  requires acc(PL_n(x), wildcard)
  ensures result >= 0
{ unfolding acc(PL_n(x), wildcard) in (x == null ? 0 : 1 + pg_len(x.nx)) }
function pgw_len(x: Ref): Int
  requires acc(PW_n(x), wildcard)
  ensures result >= 0
{ unfolding acc(PW_n(x), wildcard) in pg_len(x) }
method f_walk__1(p_h__0: Ref, stop: Bool, brk: Bool)
  requires acc(PL_n(p_h__0), write)
  ensures acc(PL_n(p_h__0), write)
{
  var v: Ref
  var i: Int
  var w_h_0: Ref
  var w_p_0: Ref
  var w_c_0: Ref
  var w_r_0: Bool
  var w_g0_0: Int
  var w_n0_0: Int
  w_c_0 := null
  v := p_h__0
  i := 0
  w_h_0 := v
  w_r_0 := true
  w_g0_0 := i
  package (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(v)))))
  while (v != null)
    invariant acc(PL_n(v), write)
    invariant (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(v)))))
    invariant w_g0_0 == i
  {
    w_p_0 := v
    unfold acc(PL_n(v), write)
    v := v.nx
    assume v != w_p_0
    i := i + 1
    if (stop) {
      w_n0_0 := i
      if (v != w_p_0) {
        assert (w_p_0 != null) && (v == w_p_0.nx)
        package (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_n0_0 + old[lhs](pgw_len(v))))) {
          unfold acc(PW_n(v), write)
          fold acc(PL_n(w_p_0), write)
          fold acc(PW_n(w_p_0), write)
          apply (acc(PW_n(w_p_0), write) && (pgw_len(w_p_0) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(w_p_0)))))
        }
      } else {
        if (w_n0_0 != w_g0_0) {
          package (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_n0_0 + old[lhs](pgw_len(v))))) {
            apply (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(v)))))
          }
        }
      }
      w_g0_0 := w_n0_0
      w_c_0 := v
      goto l_ret__1
    }
    if (brk) {
      w_n0_0 := i
      if (v != w_p_0) {
        assert (w_p_0 != null) && (v == w_p_0.nx)
        package (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_n0_0 + old[lhs](pgw_len(v))))) {
          unfold acc(PW_n(v), write)
          fold acc(PL_n(w_p_0), write)
          fold acc(PW_n(w_p_0), write)
          apply (acc(PW_n(w_p_0), write) && (pgw_len(w_p_0) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(w_p_0)))))
        }
      } else {
        if (w_n0_0 != w_g0_0) {
          package (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_n0_0 + old[lhs](pgw_len(v))))) {
            apply (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(v)))))
          }
        }
      }
      w_g0_0 := w_n0_0
      w_c_0 := v
      goto l_brk__1
    }
    w_n0_0 := i
    if (v != w_p_0) {
      assert (w_p_0 != null) && (v == w_p_0.nx)
      package (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_n0_0 + old[lhs](pgw_len(v))))) {
        unfold acc(PW_n(v), write)
        fold acc(PL_n(w_p_0), write)
        fold acc(PW_n(w_p_0), write)
        apply (acc(PW_n(w_p_0), write) && (pgw_len(w_p_0) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(w_p_0)))))
      }
    } else {
      if (w_n0_0 != w_g0_0) {
        package (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_n0_0 + old[lhs](pgw_len(v))))) {
          apply (acc(PW_n(v), write) && (pgw_len(v) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(v)))))
        }
      }
    }
    w_g0_0 := w_n0_0
  }
  label l_brk__1
  w_c_0 := v
  if (w_r_0 && (perm((acc(PW_n(w_c_0), write) && (pgw_len(w_c_0) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(w_c_0)))))) > none) && (perm(PL_n(w_c_0)) >= write)) {
    fold acc(PW_n(w_c_0), write)
    apply (acc(PW_n(w_c_0), write) && (pgw_len(w_c_0) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(w_c_0)))))
    unfold acc(PW_n(w_h_0), write)
  }
  goto l_end
  label l_ret__1
  if (w_r_0 && (perm((acc(PW_n(w_c_0), write) && (pgw_len(w_c_0) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(w_c_0)))))) > none) && (perm(PL_n(w_c_0)) >= write)) {
    fold acc(PW_n(w_c_0), write)
    apply (acc(PW_n(w_c_0), write) && (pgw_len(w_c_0) >= 0)) --* (acc(PW_n(w_h_0), write) && (pgw_len(w_h_0) == (w_g0_0 + old[lhs](pgw_len(w_c_0)))))
    unfold acc(PW_n(w_h_0), write)
  }
  label l_end
  assert perm(PL_n(p_h__0)) == write
}

"""


def k2_line(text: str, which: int = 0) -> int:
    return [n for n, line in enumerate(WALK_K2.split("\n"), start=1) if line.strip() == text][which]


class WalkOfAPredicateTests(unittest.TestCase):
    lines = WALK_K2.split("\n")

    def muts(self, cls, positive=False):
        return [m for m in vm.walk_mutants(self.lines, frozenset({cls}), positive)]

    def test_the_walk_its_give_backs_and_its_steps_are_found(self):
        shapes = vm.walk_shapes(self.lines)
        self.assertEqual(shapes.walks, {"0"})
        self.assertEqual([n for n, _a, _b in shapes.givebacks], ["0", "0"])
        self.assertEqual(len(shapes.steps), 3)
        self.assertEqual(vm.unmutated_walks(self.lines, frozenset(vm.CLASSES)), [])

    def test_a_give_back_is_dropped_with_its_guard_and_a_step_with_its_else(self):
        drop = self.muts("walk-giveback-dropped")
        self.assertEqual([len(m.drops) for m in drop], [5, 5])
        steps = self.muts("walk-step-dropped")
        first = steps[0]
        end = max(first.drops)
        self.assertEqual(len(first.drops), end - first.line + 1)
        self.assertIn("} else {", [self.lines[n - 1].strip() for n in first.drops])

    def test_the_link_row_of_every_step_is_found(self):
        self.assertEqual(len(self.muts("walk-linkrow-dropped")), 3)
        self.assertEqual(self.muts("walk-linkrow-dropped", positive=True), [])

    def test_the_cursor_of_a_jump_is_found_behind_the_ghosts_of_the_step(self):
        # `w_g0_0 := w_n0_0` stands between the step and `w_c_0 := v`: the `return`'s jump is a mutant, the `break`'s label says it again
        muts = self.muts("walk-wc-dropped")
        self.assertEqual([sorted(m.drops) for m in muts], [[k2_line("w_c_0 := v")]])
        # the twin: a statement of another name between them is no ghost, so nothing is identified
        other = list(self.lines)
        other[other.index("      w_c_0 := v") - 1] = "      x := w_n0_0"
        self.assertEqual(vm.walk_mutants(other, frozenset({"walk-wc-dropped"}), False), [])

    def test_a_wand_of_other_walks_or_of_another_wrapper_is_no_give_back(self):
        text = WALK_K2.replace("apply (acc(PW_n(w_c_0), write) && (pgw_len(w_c_0) >= 0)) --* (acc(PW_n(w_h_0), write)", "apply (acc(PW_m(w_c_0), write) && (pgw_len(w_c_0) >= 0)) --* (acc(PW_m(w_h_0), write)")
        blind = text.replace("perm((acc(PW_n(w_c_0), write) && (pgw_len(w_c_0) >= 0)) --* (acc(PW_n(w_h_0)", "perm((acc(PW_n(w_c_0), write) && (pgw_len(w_c_0) >= 0)) --* (acc(PW_m(w_h_0)")
        self.assertEqual(vm.walk_shapes(blind.split("\n")).givebacks, [])


def walk_line(text: str, which: int = 0) -> int:
    return [n for n, line in enumerate(WALK.split("\n"), start=1) if line.strip() == text][which]


class WalkTests(unittest.TestCase):
    lines = WALK.split("\n")

    def muts(self, cls, positive=False):
        return [m for m in vm.walk_mutants(self.lines, frozenset({cls}), positive)]

    def test_every_give_back_is_dropped_as_a_whole_block(self):
        muts = self.muts("walk-giveback-dropped")
        first = walk_line("if (perm(acc(PW_n(w_c_0), write) --* acc(PW_n(w_h_0), write)) > none) {")
        second = walk_line("if (w_r_0 && (perm(acc(PW_n(w_c_0), write) --* acc(PW_n(w_h_0), write)) > none)) {")
        self.assertEqual([sorted(m.drops) for m in muts], [list(range(first, first + 5)), list(range(second, second + 5))])

    def test_a_give_back_is_moved_behind_the_next_statement_and_not_behind_a_goto(self):
        # the normal path's give-back stands before `goto l_end` (moved, it would be dead code: the dropped class); the landing's moves past
        # `label l_end`, which says nothing, and the row behind it
        muts = self.muts("walk-giveback-moved")
        second = walk_line("if (w_r_0 && (perm(acc(PW_n(w_c_0), write) --* acc(PW_n(w_h_0), write)) > none)) {")
        row = walk_line("assert perm(PL_n(p_h__0)) == write")
        self.assertEqual([m.move for m in muts], [(second, second + 4, row)])

    def test_a_moved_block_takes_its_map_entries_with_it(self):
        lines = ["method m()", "{", "  if (c) {", "    assert a", "  }", "  assert b", "}"]
        mp = "4\tassert.failed\tleak\tt.c\t1\t1\tin\n6\tassert.failed\tleak\tt.c\t2\t1\tout\n"
        mut = vm.MoveMutant("walk-giveback-moved", 3, "d", move=(3, 5, 6))
        text, map_text = vm.apply_mutant(lines, mp, mut)
        self.assertEqual(text.split("\n"), ["method m()", "{", "  assert b", "  if (c) {", "    assert a", "  }", "}"])
        self.assertEqual([(r.vpr_line, r.line) for r in vm.parse_map(map_text)], [(5, 1), (3, 2)])

    def test_a_block_is_moved_behind_the_whole_next_statement_and_out_of_the_block_it_closes(self):
        code = ["{", "  if (g) {", "  }", "  while (c)", "    invariant p", "  {", "    x := 1", "  }", "  if (d) {", "    if (g) {", "    }", "  } else {",
                "    y := 1", "  }", "  label l", "}"]
        self.assertEqual(vm.moved_behind(code, 2), 7)  # the loop, whole
        self.assertEqual(vm.moved_behind(code, 10), 13)  # out of the block it closes, `else` and all
        self.assertIsNone(vm.moved_behind(code, 13))  # only a label and the method's brace are left

    def test_a_give_back_moves_past_what_says_nothing_but_not_past_the_name_it_reads(self):
        code = ["{", "  if (g(w)) {", "  }", "  res := false", "  var t: Int", "  assert p", "}"]
        self.assertEqual(vm.moved_behind(code, 2, 1), 5)
        code[3] = "  w := null"
        self.assertEqual(vm.moved_behind(code, 2, 1), 3)
        code[3] = "  res := x.f"
        self.assertEqual(vm.moved_behind(code, 2, 1), 3)

    def test_a_step_that_no_advance_precedes_has_no_mutant(self):
        lines = list(self.lines)
        lines.insert(walk_line("if (stop) {") - 1, "    if (v == null) {")
        lines.insert(walk_line("if (stop) {"), "    }")
        self.assertEqual(len(vm.walk_mutants(lines, frozenset({"walk-step-dropped"}), False)), 3)
        lines = [x for x in self.lines if x.strip() != "v := v.nx"]
        self.assertEqual(vm.walk_mutants(lines, frozenset({"walk-step-dropped", "walk-linkrow-dropped"}), False), [])

    def test_a_step_in_a_landing_counts_the_advance_before_the_jump_and_not_before_the_step(self):
        # the `return`'s step taken out of its jump's block and put into the landing, which stands behind all of the loop's text
        def landing(*returns_before: str):
            lines = list(self.lines)
            first = lines.index("      if (v != w_p_0) {")
            step = lines[first:first + 9]
            del lines[first:first + 9]
            at = lines.index("  label l_ret__1") + 1
            lines[at:at] = step
            for before in returns_before:
                k = next(i for i, x in enumerate(lines) if x.strip() == before)
                lines[k:k] = ["    if (brk) {", "      goto l_ret__1", "    }"]
            return lines

        def count(lines):
            return len(vm.walk_mutants(lines, frozenset({"walk-step-dropped"}), False))

        def rows(lines):
            return len(vm.walk_mutants(lines, frozenset({"walk-linkrow-dropped"}), False))

        behind = landing()
        self.assertEqual((count(behind), rows(behind)), (3, 3))
        # the only jump to the landing stands before the advance: the step's guard is false there
        before = [x for x in behind if x.strip() != "goto l_ret__1"]
        k = before.index("    v := v.nx")
        before[k:k] = ["    if (stop) {", "      goto l_ret__1", "    }"]
        self.assertEqual((count(before), rows(before)), (2, 2))
        # a second jump before the advance takes nothing from the one behind it, and a jump from before the walk keeps the step too
        self.assertEqual(count(landing("v := v.nx")), 3)
        early = list(before)
        early[early.index("  v := p_h__0"):early.index("  v := p_h__0")] = ["  if (brk) {", "    goto l_ret__1", "  }"]
        self.assertEqual(count(early), 3)
        # another label between: no `return` landing, so the line of the step counts as before
        other = list(before)
        other[other.index("  label l_ret__1") + 1:other.index("  label l_ret__1") + 1] = ["  label l_other"]
        k = other.index("    v := v.nx")
        other[k:k] = ["    if (brk) {", "      goto l_other", "    }"]
        self.assertEqual(count(other), 3)

    def test_every_step_is_dropped_and_no_other_block(self):
        muts = self.muts("walk-step-dropped")
        heads = [walk_line("if (v != w_p_0) {", k) for k in range(3)]
        self.assertEqual([m.line for m in muts], heads)
        self.assertEqual([len(m.drops) for m in muts], [9, 9, 9])
        # an `if` over the same two names without a `package` is no step
        other = ["  if (v != w_p_0) {", "    assert true", "  }"]
        self.assertEqual(vm.walk_mutants(other, frozenset({"walk-step-dropped"}), False), [])

    def test_the_link_row_is_dropped_only_for_a_must_fail_test_and_no_other_row_of_a_step(self):
        muts = self.muts("walk-linkrow-dropped")
        self.assertEqual([sorted(m.drops) for m in muts], [[walk_line("assert (w_p_0 != null) && (v == w_p_0.nx)", k)] for k in range(3)])
        self.assertEqual(self.muts("walk-linkrow-dropped", positive=True), [])
        rows = list(self.lines)
        rows[walk_line("assert (w_p_0 != null) && (v == w_p_0.nx)") - 1] = "        assert (w_p_0 != null) ==> (v == w_p_0.nx)"
        self.assertEqual(len(vm.walk_mutants(rows, frozenset({"walk-linkrow-dropped"}), False)), 2)

    def test_the_cursor_of_a_jump_is_dropped_only_where_the_label_does_not_say_it_again(self):
        # the `return`'s jump: killable.  The `break`'s label states `w_c_0 := v` again: the mutant would be the same program.  The exit's own
        # assignment stands behind a label, not behind a step
        muts = self.muts("walk-wc-dropped")
        self.assertEqual([sorted(m.drops) for m in muts], [[walk_line("w_c_0 := v")]])

    def test_a_walk_with_no_give_back_or_no_step_identified_is_named(self):
        self.assertEqual(vm.unmutated_walks(self.lines, frozenset(vm.CLASSES)), [])
        blind = [x.replace("> none", ">= write") for x in self.lines]
        self.assertEqual(vm.unmutated_walks(blind, frozenset(vm.CLASSES)), ["walk 0: no walk-giveback-dropped mutant"])
        self.assertEqual(vm.unmutated_walks(blind, frozenset({"walk-step-dropped"})), [])

    def test_the_walk_classes_are_classes_of_the_tool_and_generate_runs_them_without_target_rows(self):
        self.assertTrue(set(vm.WALK_CLASSES) <= set(vm.CLASSES))
        self.assertEqual({m.cls for m in vm.generate(self.lines, [])}, set(vm.WALK_CLASSES))  # WALK holds no freeze
        self.assertNotIn("walk-linkrow-dropped", {m.cls for m in vm.generate(self.lines, [], positive=True)})

    def test_a_verified_case_keeps_a_mutant_that_verifies_as_its_survivor(self):
        self.assertEqual(vm.judge(set(), vm.Run(True, [], None, 1.0, 1.0), [])[0], "same")
        err = rt.ReportedError("assert", "assertion.false", 3, "t.vpr", "Assert might fail. Assertion false might not hold. (t.vpr@3.3)")
        self.assertEqual(vm.judge(set(), vm.Run(False, [err], None, 1.0, 1.0), [])[0], "new")

    def test_a_verified_test_is_a_case_only_for_the_walk_classes_and_only_with_a_walk(self):
        with tempfile.TemporaryDirectory(dir=os.environ.get("TMPDIR")) as tmp:
            test = Path(tmp) / "t.c"
            test.write_text("// expect: verified\nint x;\n")
            rel = rt.rel(test)
            vpr = Path(tmp) / "vpr"
            kept = vpr / f"{rel}.c23.vpr"  # as `load_case` looks for it (a test outside the repository keeps its absolute path)
            kept.parent.mkdir(parents=True, exist_ok=True)
            kept.write_text(WALK)
            Path(str(kept) + ".map").write_text("")
            case = vm.load_case(test, vpr)
            self.assertIsInstance(case, vm.Case, case)
            self.assertEqual(case.expected, vm.Counts())
            self.assertEqual(vm.row_targets(case, frozenset(vm.CLASSES), "all"), ([], None))
            self.assertEqual(vm.load_case(test, vpr, frozenset({"assert-dropped"})), "expect: verified")
            kept.write_text(SMALL)
            self.assertEqual(vm.load_case(test, vpr), "expect: verified, and its Viper holds no kept walk, no freeze and no chain condition")

    def test_the_summary_names_every_surviving_walk_mutant(self):
        rs = [vm.Result("a.c", "c23", "walk-giveback-dropped", 7, "line 7: x", "same", 1.0, 1.0),
              vm.Result("b.c", "c23", "walk-giveback-dropped", 9, "line 9: y", "new", 1.0, 1.0)]
        text = vm.summarize(rs)
        self.assertIn("walk survivor: a.c (c23) walk-giveback-dropped, line 7: x", text)
        self.assertNotIn("b.c", text)


# a method with the freezes of record 0078 item 2: a structure's scalar leaf stored through a temporary (line 4), an array member frozen through
# `fz__0` (line 8), a scalar local (line 12), the three exit rows, and decoys: the method `fz_arr_int` itself, a one-sided `exhale` at the half, a
# loan's `assert` at the half on a place that no freeze names
FREEZE = """method fz_arr_int(r: Ref, n: Int)
{
  t__2 := loc(member(v_q__2, 0), 0)
  t__2.v_int := 3
  t__2.d_int := true
  fz__0 := loc(member(v_q__2, 1), 0)
  exhale acc(loc(member(v_q__2, 0), 0).v_int, write / 2) && acc(loc(member(v_q__2, 0), 0).d_int, write / 2)
  fz_arr_int(fz__0, 2)
  t__4 := loc(member(v_q__2, 1), 1)
  t__4.v_int := 6
  v_k__1.v_int := 5
  exhale acc(v_k__1.v_int, write / 2) && acc(v_k__1.d_int, write / 2)
  exhale acc(v_j.v_int, write / 2)
  assert !(((perm(v_k__1.v_int) != (write / 2)) || (perm(v_k__1.d_int) != (write / 2))) || (perm(lvloc(block_of(v_k__1)).lv) != write))
  assert perm(loc(block_of(t__13), 0).v_int) == (write / 2)
  assert !((perm(loc(member(v_q__2, 0), 0).v_int) != (write / 2)) || (perm(loc(member(v_q__2, 0), 0).d_int) != (write / 2)))
  assert !((perm(v_j.v_int) != (write / 2)) || (perm(v_j.d_int) != (write / 2)))
}
"""


# the freeze of an array of structures with a `const` leaf (record 0078 item 10): the method, whose `ensures` name the leaves it halves (field 0), a local array and a
# member array through `fz__0`, stores into both leaves of an element before the call, the exit rows under a `forall`, and decoys: a `forall` row that states
# the permission of the share in an `acc` (the lifetime row), one over an array that no freeze names, and a method that stores into another array's element
ELEMENTS = """method fz_carr_struct_0_item(r: Ref, n: Int) // cerastes:const-leaves struct_0_item=0:int
  requires forall k: Int :: { loc(member(loc(block_of(r), k), 0), 0) } ((0 <= k) && (k < n)) ==> acc(loc(member(loc(block_of(r), k), 0), 0).v_int)
  ensures forall k: Int :: { loc(member(loc(block_of(r), k), 0), 0) } ((0 <= k) && (k < n)) ==> acc(loc(member(loc(block_of(r), k), 0), 0).v_int, write / 2)
  ensures forall k: Int :: { loc(member(loc(block_of(r), k), 0), 0) } ((0 <= k) && (k < n)) ==> (loc(member(loc(block_of(r), k), 0), 0).v_int == old(loc(member(loc(block_of(r), k), 0), 0).v_int))
{
}
method f_a()
{
  t__0 := loc(member(loc(block_of(v_a__0), offset_of(v_a__0) + 0), 0), 0)
  t__0.v_int := 1
  t__1 := loc(member(loc(block_of(v_a__0), offset_of(v_a__0) + 0), 1), 0)
  t__1.v_int := 2
  fz_carr_struct_0_item(v_a__0, 2)
  assert forall k: Int :: { loc(member(loc(block_of(v_a__0), k), 0), 0) } ((0 <= k) && (k < 2)) ==> acc(loc(member(loc(block_of(v_a__0), k), 0), 0).v_int, write / 2)
  assert forall k: Int :: { loc(member(loc(block_of(v_a__0), k), 0), 0) } ((0 <= k) && (k < 2)) ==> (perm(loc(member(loc(block_of(v_a__0), k), 0), 0).v_int) == (write / 2))
  assert forall k: Int :: { loc(member(loc(block_of(v_b__1), k), 0), 0) } ((0 <= k) && (k < 2)) ==> (perm(loc(member(loc(block_of(v_b__1), k), 0), 0).v_int) == (write / 2))
}
method f_s()
{
  fz__0 := loc(member(v_s__0, 0), 0)
  t__2 := loc(member(loc(member(v_s__0, 0), 1), 0), 0)
  t__2.v_int := 3
  fz_carr_struct_0_item(fz__0, 2)
  t__3 := loc(member(v_s__0, 0), 0)
  assert forall k: Int :: { loc(member(loc(block_of(t__3), k), 0), 0) } ((0 <= k) && (k < 2)) ==> (perm(loc(member(loc(block_of(t__3), k), 0), 0).v_int) == (write / 2))
}
"""


class ElementFreezeTests(unittest.TestCase):
    def setUp(self):
        self.lines = ELEMENTS.split("\n")

    def at(self, text):
        return next(i for i, x in enumerate(self.lines, 1) if x.strip().startswith(text))

    def test_the_store_of_a_freeze_of_structure_elements_is_one_into_a_frozen_leaf(self):
        shapes = vm.freeze_shapes(self.lines)
        # the local array: the store into field 1 (the mutable leaf) is nearer the call than the one into field 0, and only field 0 is frozen
        local = self.at("fz_carr_struct_0_item(v_a__0")
        member = self.at("fz_carr_struct_0_item(fz__0")
        self.assertEqual([(f.line, f.store) for f in shapes.freezes], [(local, self.at("t__0.v_int := 1")), (member, self.at("t__2.v_int := 3"))])

    def test_the_exit_rows_under_a_forall_are_the_permission_rows_of_a_frozen_array(self):
        shapes = vm.freeze_shapes(self.lines)
        local_row = next(i for i, x in enumerate(self.lines, 1) if "(perm(loc(member(loc(block_of(v_a__0)" in x)
        member_row = next(i for i, x in enumerate(self.lines, 1) if "(perm(loc(member(loc(block_of(t__3)" in x)
        self.assertEqual(shapes.exits, [local_row, member_row])
        muts = [m for m in vm.generate(self.lines, [], frozenset({"freeze-exit-write"}))]
        self.assertEqual([m.line for m in muts], [local_row, member_row])
        text, _ = vm.apply_mutant(self.lines, "", muts[0])
        self.assertNotIn("write / 2", text.split("\n")[local_row - 1])
        self.assertTrue(text.split("\n")[local_row - 1].endswith(".v_int) == write)"))


class FreezeTests(unittest.TestCase):
    def setUp(self):
        self.lines = FREEZE.split("\n")

    def test_the_freezes_and_exit_rows_are_identified_and_nothing_else(self):
        shapes = vm.freeze_shapes(self.lines)
        # line 7 is the structure leaf (no store of its own resolves to it here: the store at line 4 goes through `t__2`, whose place is the same),
        # line 8 the array call, line 12 the scalar; the one-sided `exhale` (13) and the unfrozen `v_j` (17) are neither
        self.assertEqual([(f.line, f.store) for f in shapes.freezes], [(7, 4), (8, None), (12, 11)])
        self.assertEqual(shapes.exits, [14, 15, 16])

    def test_an_exit_row_behind_a_jump_has_no_mutant_and_one_behind_a_label_or_a_block_does(self):
        lines = list(self.lines)
        lines.insert(13, "  goto l_end")
        self.assertEqual(vm.freeze_shapes(lines).exits, [])  # the three rows stand behind the jump
        lines.insert(14, "  label l_again")
        self.assertEqual(vm.freeze_shapes(lines).exits, [16, 17, 18])
        lines[14] = "  }"
        self.assertEqual(vm.freeze_shapes(lines).exits, [16, 17, 18])

    def test_an_array_element_store_belongs_to_the_array_of_the_call(self):
        lines = list(self.lines)
        lines.insert(7, "  t__6 := loc(member(v_q__2, 1), 0)")
        lines.insert(8, "  t__6.v_int := 4")
        self.assertIn((10, 9), [(f.line, f.store) for f in vm.freeze_shapes(lines).freezes])
        # the same call over a local array: its stores are below the array's own `block_of`
        small = ["method m()", "{", "  t__0 := loc(block_of(v_a__0), offset_of(v_a__0) + 0)", "  t__0.v_int := 1", "  fz_arr_int(v_a__0, 1)",
                 "  assert perm(loc(block_of(v_a__0), 0).v_int) == (write / 2)", "}"]
        shapes = vm.freeze_shapes(small)
        self.assertEqual([(f.line, f.store) for f in shapes.freezes], [(5, 4)])
        self.assertEqual(shapes.exits, [6])

    def test_each_class_mutates_each_freeze_or_exit_row(self):
        muts = vm.generate(self.lines, [], frozenset(vm.FREEZE_CLASSES))
        by = {c: [m for m in muts if m.cls == c] for c in vm.FREEZE_CLASSES}
        self.assertEqual([m.line for m in by["freeze-dropped"]], [7, 8, 12])
        self.assertEqual([m.line for m in by["freeze-doubled"]], [7, 8, 12])
        self.assertEqual([m.line for m in by["freeze-moved"]], [7, 12])  # line 8's call has no element store in its method
        self.assertEqual([m.line for m in by["freeze-exit-write"]], [14, 15, 16])
        text, _ = vm.apply_mutant(self.lines, "", by["freeze-doubled"][2])
        self.assertEqual(text.split("\n")[11], self.lines[11] + "; " + self.lines[11].strip())
        text, _ = vm.apply_mutant(self.lines, "", by["freeze-dropped"][1])
        self.assertNotIn("fz_arr_int(fz__0, 2)", text)
        text, _ = vm.apply_mutant(self.lines, "", by["freeze-exit-write"][0])
        self.assertNotIn("write / 2", text.split("\n")[13])
        self.assertIn("!= write)", text.split("\n")[13])

    def test_the_freeze_moves_in_front_of_the_store_and_the_map_moves_with_it(self):
        mut = [m for m in vm.generate(self.lines, [], frozenset({"freeze-moved"})) if m.line == 12][0]
        row = "\t".join(["11", "assignment.failed", "permission", "t.c", "3", "3", "m"])
        text, map2 = vm.apply_mutant(self.lines, row, mut)
        new = text.split("\n")
        self.assertEqual(new[10].strip(), self.lines[11].strip())  # the freeze now stands where the store was
        self.assertEqual(new[11].strip(), "v_k__1.v_int := 5")
        self.assertEqual(map2.split("\t")[0], "12")
        self.assertEqual(len(new), len(self.lines))

    def test_the_classes_are_classes_of_the_tool_and_need_no_target_rows(self):
        self.assertTrue(set(vm.FREEZE_CLASSES) <= set(vm.CLASSES))
        self.assertEqual({m.cls for m in vm.generate(self.lines, [], positive=True)}, set(vm.FREEZE_CLASSES))
        self.assertEqual(vm.generate(self.lines, [], frozenset({"assert-dropped"})), [])

    def test_a_verified_test_with_a_freeze_is_a_case_for_the_freeze_classes(self):
        with tempfile.TemporaryDirectory(dir=os.environ.get("TMPDIR")) as tmp:
            test = Path(tmp) / "t.c"
            test.write_text("// expect: verified\nint x;\n")
            vpr = Path(tmp) / "vpr"
            kept = vpr / f"{rt.rel(test)}.c23.vpr"
            kept.parent.mkdir(parents=True, exist_ok=True)
            kept.write_text(FREEZE)
            Path(str(kept) + ".map").write_text("")
            self.assertIsInstance(vm.load_case(test, vpr), vm.Case)
            self.assertEqual(vm.load_case(test, vpr, frozenset(vm.WALK_CLASSES)), "expect: verified, and its Viper holds no kept walk, no freeze and no chain condition")

    def test_the_summary_names_every_surviving_freeze_mutant(self):
        rs = [vm.Result("a.c", "c23", "freeze-dropped", 7, "line 7: x", "same", 1.0, 1.0),
              vm.Result("b.c", "c23", "freeze-dropped", 9, "line 9: y", "new", 1.0, 1.0)]
        text = vm.summarize(rs)
        self.assertIn("freeze survivor: a.c (c23) freeze-dropped, line 7: x", text)
        self.assertNotIn("b.c", text)


class ChainConditionTests(unittest.TestCase):
    """The classes of the condition of a chain's `unfold` (record 0073 item 19), over the lint's fixture (real output of the build)."""

    FIXTURE = (Path(__file__).resolve().parent / "testdata/predicates/chain_cond.vpr").read_text()
    lines = FIXTURE.split("\n")

    def merged(self) -> tuple[int, str]:
        """The fixture's one head whose condition merges two places."""
        found = [(n, c) for n, c, _b in vm.chain_conditions(self.lines) if " || " in c]
        self.assertEqual(found, [(found[0][0], "((v_have__1 != 0) || v_flag__2)")])
        return found[0]

    def test_every_condition_gives_one_mutant_of_each_class(self):
        conds = vm.chain_conditions(self.lines)
        self.assertEqual([c for _n, c, _b in conds][:2], ["(v_have__1 != 0)", "(!v_flag__2)"])
        muts = vm.chain_condition_mutants(self.lines, frozenset(vm.CHAIN_COND_CLASSES))
        by = {c: [m for m in muts if m.cls == c] for c in vm.CHAIN_COND_CLASSES}
        for c in ("chain-cond-false", "chain-cond-dropped", "chain-cond-negated"):
            self.assertEqual([m.line for m in by[c]], [n for n, _c, _b in conds])
        self.assertEqual([m.line for m in by["chain-cond-side"]], [self.merged()[0]] * 2)
        self.assertTrue(set(vm.CHAIN_COND_CLASSES) <= set(vm.CLASSES))
        self.assertEqual(vm.generate(self.lines, [], frozenset(vm.CHAIN_COND_CLASSES)), muts)

    def test_each_class_changes_the_condition_alone(self):
        n, cond, bare = vm.chain_conditions(self.lines)[0]
        by = {m.cls: m.edits[n] for m in vm.chain_condition_mutants(self.lines, frozenset(vm.CLASSES)) if m.line == n}
        head = self.lines[n - 1]
        self.assertEqual(by["chain-cond-false"], head.replace(cond, "false", 1))
        self.assertEqual(by["chain-cond-negated"], head.replace(cond, f"(!{cond})", 1))
        self.assertEqual(by["chain-cond-dropped"], bare)
        self.assertNotIn(cond, bare)
        self.assertIn("(v_n__0 != null)", bare)

    def test_each_side_of_a_merged_condition_is_dropped_alone(self):
        n, cond = self.merged()
        head = self.lines[n - 1]
        got = [m.edits[n] for m in vm.chain_condition_mutants(self.lines, frozenset({"chain-cond-side"})) if m.line == n]
        self.assertEqual(got, [head.replace(cond, "v_flag__2", 1), head.replace(cond, "(v_have__1 != 0)", 1)])

    def test_the_sides_of_a_condition(self):
        self.assertEqual(vm.merged_sides("(((v_a__1 != 0) || v_b__2) || (!v_c__3))"), ["(v_a__1 != 0)", "v_b__2", "(!v_c__3)"])
        self.assertEqual(vm.without_side(["p", "q", "r"], 1), "(p || r)")
        # a `||` under another operator is no side of a merge
        for one in ("(v_have__1 != 0)", "(!(v_a__1 || v_b__2))", "((v_a__1 || v_b__2) && v_c__3)", "v_flag__2"):
            self.assertEqual(vm.merged_sides(one), [one])

    def test_a_block_without_a_condition_has_none(self):
        lines = list(self.lines)
        for n, _c, bare in vm.chain_conditions(self.lines):
            lines[n - 1] = bare
        self.assertEqual(vm.chain_conditions(lines), [])
        self.assertEqual(vm.chain_condition_mutants(lines, frozenset(vm.CLASSES)), [])

    def test_a_verified_test_with_a_condition_is_a_case(self):
        with tempfile.TemporaryDirectory() as tmp:
            test = Path(tmp) / "t.c"
            test.write_text("// expect: verified\nint x;\n")
            vpr = Path(tmp) / "vpr"
            kept = vpr / f"{rt.rel(test)}.c23.vpr"
            kept.parent.mkdir(parents=True, exist_ok=True)
            kept.write_text(self.FIXTURE)
            Path(str(kept) + ".map").write_text("")
            self.assertIsInstance(vm.load_case(test, vpr, frozenset(vm.CHAIN_COND_CLASSES)), vm.Case)
            kept.write_text("\n".join(l for l in self.lines if "v_have__1" not in l and "unfold" not in l))
            self.assertEqual(vm.load_case(test, vpr, frozenset(vm.CHAIN_COND_CLASSES)),
                             "expect: verified, and its Viper holds no kept walk, no freeze and no chain condition")


class MeasureTests(unittest.TestCase):
    lines = REC.split("\n")
    rows = vm.parse_map(REC_MAP)

    def test_the_class_is_one_of_the_record_classes(self):
        self.assertIn("measure-dropped", vm.CLASSES)

    def test_only_the_head_clause_of_the_method_that_holds_the_expected_call_is_a_target(self):
        # the call of `f` (Viper line 6, C line 9) is expected: `f`'s own `decreases n` (line 3) is the target; `g`'s clause and its loop's, and `h`'s `decreases _`, are not
        self.assertEqual(vm.measure_rows(self.lines, self.rows, {("termination", "t.c", 9)}, "t.c"), [3])

    def test_all_rows_takes_every_method_with_a_termination_call_row_but_never_a_loop_decreases_or_a_decreases_underscore(self):
        # `g` holds a termination row at Viper line 12, which is a `var` line, not a call: not a target; its loop's `decreases i` (line 14) and `h`'s `decreases _` (line 18) are not either
        self.assertEqual(vm.measure_rows(self.lines, self.rows, None, "t.c"), [3])
        lines = list(self.lines)
        lines[11] = "  f_f__1(n)"  # the same row on a call: `g`'s head clause (line 10) is a target too
        self.assertEqual(vm.measure_rows(lines, self.rows, None, "t.c"), [3, 10])

    def test_a_row_that_is_not_an_expected_termination_error_selects_nothing(self):
        self.assertEqual(vm.measure_rows(self.lines, self.rows, {("assertion", "t.c", 9)}, "t.c"), [])
        self.assertEqual(vm.measure_rows(self.lines, self.rows, {("termination", "t.c", 99)}, "t.c"), [])

    def test_the_row_of_the_decreases_line_itself_does_not_select_its_method(self):
        only_measure = vm.parse_map("3\ttermination.failed\ttermination\tt.c\t3\t3\tthe measure of `f`\n")
        self.assertEqual(vm.measure_rows(self.lines, only_measure, None, "t.c"), [])

    def test_the_mutant_drops_the_whole_line_and_only_when_the_class_is_asked_for(self):
        muts = vm.generate(self.lines, [], measures=[3])
        self.assertEqual([(m.cls, sorted(m.drops)) for m in muts], [("measure-dropped", [3])])
        self.assertEqual(vm.generate(self.lines, [], frozenset({"assert-dropped"}), measures=[3]), [])
        from lint_mutate import apply
        text, _map = apply(self.lines, REC_MAP, muts[0])
        self.assertEqual(len(text.split("\n")), len(self.lines))
        self.assertTrue(text.split("\n")[2].lstrip().startswith("//"))

    # (a) only a CALL row selects a method: a loop's row (on its `while` or `decreases` line) never does, even in a method with a head measure
    LOOP = """method f_k__1(n: Int)
  decreases n
{
  var i: Int := n
  while (i > 0)
    decreases i
  { i := i - 1 }
}
"""
    LOOP_MAP = "\n".join(["5\ttermination.failed\ttermination\tt.c\t30\t3\tthe loop on its while line",
                          "6\ttermination.failed\ttermination\tt.c\t30\t3\tthe loop on its decreases line", ""])

    def test_a_loop_termination_row_never_selects_the_head_clause_of_its_method(self):
        lines = self.LOOP.split("\n")
        rows = vm.parse_map(self.LOOP_MAP)
        self.assertEqual(vm.measure_rows(lines, rows, {("termination", "t.c", 30)}, "t.c"), [])
        self.assertEqual(vm.measure_rows(lines, rows, None, "t.c"), [])

    def test_a_call_row_in_a_method_with_a_loop_still_selects_the_head_clause(self):
        lines = self.LOOP.split("\n")
        lines[3] = "  f_k__1(n)"  # a call in place of `var i`
        rows = vm.parse_map(self.LOOP_MAP + "4\ttermination.failed\ttermination\tt.c\t12\t3\tthe call\n")
        self.assertEqual(vm.measure_rows(lines, rows, {("termination", "t.c", 12)}, "t.c"), [2])
        self.assertEqual(vm.measure_rows(lines, rows, {("termination", "t.c", 30)}, "t.c"), [])

    # (b) killed = the expected `termination` error is lost
    def run_of(self, *categories):
        rows = vm.parse_map("6\ttermination.failed\ttermination\tt.c\t9\t3\tthe call\n7\tassert.failed\tpermission\tt.c\t10\t3\tthe row\n")
        text = {"termination": ("termination", "tuple.false", 6, "Method might not terminate. Termination measure might not decrease. (t.vpr@6.3)"),
                "permission": ("assert", "assertion.false", 7, "Assert might fail. Assertion false might not hold. (t.vpr@7.3)")}
        errs = [rt.ReportedError(text[c][0], text[c][1], text[c][2], "t.vpr", text[c][3]) for c in categories]
        return vm.Run(not errs, errs, None, 1.0, 1.0), rows

    def test_the_mutant_that_verifies_or_loses_the_termination_error_is_killed(self):
        base = {("termination", "t.c", 9), ("permission", "t.c", 10)}
        run, rows = self.run_of()
        self.assertEqual(vm.judge_measure(base, run, rows)[0], "verified")
        run, rows = self.run_of("permission")
        kind, detail = vm.judge_measure(base, run, rows)
        self.assertEqual(kind, "lost")
        self.assertIn("termination@L9", detail)

    def test_a_mutant_that_keeps_the_termination_error_is_a_survivor_whatever_else_changes(self):
        base = {("termination", "t.c", 9), ("permission", "t.c", 10)}
        run, rows = self.run_of("termination")  # the permission error is lost, the termination error kept
        kind, _detail = vm.judge_measure(base, run, rows)
        self.assertEqual((kind, vm.Result("t.c", "c23", "measure-dropped", 3, "", kind, 1.0, 1.0).verdict), ("same", "survivor"))
        self.assertNotEqual(vm.judge(base, run, rows)[0], "same")  # the general judge would have called it killed (lost): this class does not

    # (c) a termination twin that gets no mutant is named
    def test_a_test_that_expects_a_termination_at_a_call_and_gets_no_mutant_is_named(self):
        lines = ["method f_f__1(n: Int)", "{", "  f_f__1(n)", "}"]
        rows = vm.parse_map("3\ttermination.failed\ttermination\tt.c\t9\t3\tthe call\n")
        exp = {("termination", "t.c", 9)}
        self.assertEqual(vm.unselected_terminations(lines, rows, exp, "t.c", []), ["termination@L9"])
        self.assertEqual(vm.unselected_terminations(lines, rows, exp, "t.c", [2]), [])

    def test_a_termination_expected_at_a_loop_or_no_termination_is_not_named(self):
        lines = self.LOOP.split("\n")
        rows = vm.parse_map(self.LOOP_MAP)
        self.assertEqual(vm.unselected_terminations(lines, rows, {("termination", "t.c", 30)}, "t.c", []), [])
        self.assertEqual(vm.unselected_terminations(lines, rows, {("assertion", "t.c", 9)}, "t.c", []), [])

    def test_the_shape_of_a_measure_row_is_known_to_the_newness_check(self):
        self.assertEqual(vm.shape("decreases PL_tree__0(p_t__0)"), "decreases N(N)")
        self.assertTrue(vm.ROW_KEYWORD_RE.match("  decreases PL_tree__0(p_t__0)"))


class JudgeTests(unittest.TestCase):
    rows = vm.parse_map(SMALL_MAP)
    base = {("assertion", "t.c", 5)}

    def err(self, line):
        return rt.ReportedError("assert", "assertion.false", line, "t.vpr", f"Assert might fail. Assertion false might not hold. (t.vpr@{line}.3)")

    def run_of(self, verified=False, errors=(), problem=None):
        return vm.Run(verified, list(errors), problem, 1.0, 1.0)

    def test_the_same_errors_make_a_survivor(self):
        kind, _ = vm.judge(self.base, self.run_of(errors=[self.err(4)]), self.rows)
        self.assertEqual(kind, "same")
        self.assertEqual(vm.Result("t", "c23", "assert-dropped", 5, "", kind, 0, 0).verdict, "survivor")

    def test_a_lost_expected_error_is_killed(self):
        kind, detail = vm.judge(self.base, self.run_of(errors=[self.err(6)]), self.rows)
        self.assertEqual(kind, "lost")
        self.assertIn("assertion@L5", detail)
        self.assertEqual(vm.Result("t", "c23", "assert-dropped", 4, "", kind, 0, 0).verdict, "killed")

    def test_a_mutant_that_verifies_is_killed(self):
        kind, _ = vm.judge(self.base, self.run_of(verified=True), self.rows)
        self.assertEqual(kind, "verified")
        self.assertEqual(vm.Result("t", "c23", "x", 1, "", kind, 0, 0).verdict, "killed")

    def test_an_extra_error_is_killed(self):
        kind, detail = vm.judge(self.base, self.run_of(errors=[self.err(4), self.err(5)]), self.rows)
        self.assertEqual(kind, "new")
        self.assertIn("assertion@L7", detail)

    def test_no_verdict_is_invalid_and_never_a_survivor(self):
        kind, _ = vm.judge(self.base, self.run_of(problem="Silicon did not produce a verdict (exit status 1)"), self.rows)
        self.assertEqual(kind, "invalid")
        self.assertEqual(vm.Result("t", "c23", "x", 1, "", kind, 0, 0).verdict, "invalid")

    def test_an_error_the_map_does_not_explain_is_not_the_base(self):
        odd = rt.ReportedError("assert", "assertion.false", 3, "t.vpr", "Assert might fail. Assertion false might not hold. (t.vpr@3.3)")
        kind, _ = vm.judge(self.base, self.run_of(errors=[self.err(4), odd]), self.rows)
        self.assertEqual(kind, "new")

    def test_the_survivor_reading_has_one_place(self):
        self.assertEqual(vm.SURVIVOR_KINDS, frozenset({"same"}))


class NewnessTests(unittest.TestCase):
    """Record 0067 item 10: only a group whose row shape is NEW with the part and that no test kills is owed."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(dir=os.environ.get("TMPDIR"))
        self.addCleanup(self.tmp.cleanup)
        self.dir = Path(self.tmp.name)

    def result(self, test, cls, kind, row, line=4, mode="c23"):
        return vm.Result(test, mode, cls, line, f"line {line}: x", kind, 1.0, 1.0, "", row)

    def regen(self, name, text):
        d = self.dir / name
        (d / "tests").mkdir(parents=True)
        (d / "tests" / "old.c.c23.vpr").write_text(text)
        (d / "tests" / "old.c.c23.vpr.map").write_text("not a vpr file")  # never read as rows
        return d

    def test_the_shape_folds_generated_names_and_numbers(self):
        self.assertEqual(vm.shape("assert  x_a__12 < 7 && y__3 <= 40"), "assert N < 0 && N <= 0")

    def test_generated_leaf_and_index_names_fold_like_other_generated_names(self):
        self.assertEqual(vm.shape("assert res_m0_m0_e0 == null"), vm.shape("assert res_m0 == null"))
        self.assertEqual(vm.shape("assert res_m0_m0_e0 == null"), "assert N == null")
        for name in ("kv_v_s__2_m0__0", "hv_e0_post", "hv_0_m0_pre", "amt_0", "q1", "k0", "v_ptr_struct_0_S", "GB_global1__0", "lb_2__0", "eb_1"):
            self.assertEqual(vm.shape(f"assert {name} < 1"), "assert N < 0", name)

    def test_names_of_the_program_and_viper_words_are_not_folded(self):
        for name in ("v_x", "p_n", "offset_of", "block_of", "forall", "Int", "perm", "pf_lastof_", "loc"):
            self.assertEqual(vm.shape(f"assert {name} < 1"), f"assert {name} < 0", name)
        self.assertNotEqual(vm.shape("assert v_x < 0"), vm.shape("assert v_y < 0"))

    def test_the_default_shape_is_the_whole_row(self):
        self.assertEqual(vm.SHAPE_WIDTH, 0)
        a, b = "assert " + "a && " * 60 + "x__1 < 3", "assert " + "a && " * 60 + "x__1 <= 4"
        self.assertEqual(len(vm.groups_of([self.result("a", "assert-dropped", "same", a), self.result("a", "assert-dropped", "same", b, line=5)])), 2)

    def test_the_known_shapes_are_the_row_lines_of_every_vpr_file(self):
        d = self.regen("old", "method m(x__1: Int)\n  requires x__1 > 5\n{\n  assert x__1 < 9\n  exhale acc(p__2.f)\n  var y: Int := 3\n}\n")
        self.assertEqual(vm.known_shapes(d), {"requires N > 0", "assert N < 0", "exhale acc(N.f)"})

    def test_a_group_with_an_old_shape_is_not_owed_and_a_new_one_is(self):
        old = vm.known_shapes(self.regen("old", "  assert 1 <= 3\n"))
        rs = [self.result("a", "assert-dropped", "same", "assert 2 <= 9"), self.result("a", "assert-dropped", "same", "assert k__1 < n__2", line=5)]
        new, older = vm.owed_groups(rs, None, old)
        self.assertEqual([g.key for g in new], [("assert-dropped", "assert", "assert N < N")])
        self.assertEqual([g.key for g in older], [("assert-dropped", "assert", "assert 0 <= 0")])

    def test_a_group_that_any_test_kills_is_not_owed(self):
        rs = [self.result("a", "assert-dropped", "same", "assert x__1 < 3"), self.result("b", "assert-dropped", "lost", "assert x__2 < 4"),
              self.result("c", "guard-true", "same", "assert x__1 < 3")]
        new, _ = vm.owed_groups(rs, None, set())
        self.assertEqual([g.key[0] for g in new], ["guard-true"])  # the class is part of the group

    def test_the_kill_of_a_stronger_row_covers_no_group(self):
        for cls in ("guard-true", "amount-raised", "bound-strengthened", "bound-moved"):
            self.assertIn(cls, vm.STRENGTHENING)
            rs = [self.result("a", cls, "same", "assert x__1 < 3"), self.result("b", cls, "new", "assert x__2 < 4"), self.result("c", cls, "lost", "assert x__2 < 4")]
            new, _ = vm.owed_groups(rs, None, set())
            self.assertEqual([(g.key[0], g.survived, g.killed, g.stronger_killed) for g in new], [(cls, 1, 0, 2)])
        # a kill of a weakened or dropped row covers as before
        rs = [self.result("a", "bound-widened", "same", "assert x__1 < 3"), self.result("b", "bound-widened", "lost", "assert x__2 < 4")]
        self.assertEqual(vm.owed_groups(rs, None, set())[0], [])

    def bounds(self, test, row, kinds):
        """The bound mutants of `row` as the tool itself makes and describes them (the group key reads the comparison out of that description), each with
        the kind of `kinds` for the operator it changes."""
        classes = frozenset({"bound-widened", "bound-strengthened", "bound-moved"})
        out = []
        for m in vm.generate([f"  {row}"], [1], classes):
            op = "<=" if "<=" in m.desc.split("`")[1] else "<"
            out.append(vm.Result(test, "c23", m.cls, 1, m.desc, kinds[op], 1.0, 1.0, "", row))
        return out

    def test_the_kill_of_one_bound_of_a_row_covers_no_other_bound_of_it(self):
        row = "assert G ==> 0 <= k && k < n"
        rs = self.bounds("a", row, {"<=": "lost", "<": "same"})
        self.assertEqual({r.cls for r in rs}, {"bound-widened"})
        self.assertEqual([(g.key, g.survived) for g in vm.owed_groups(rs, None, None)[0]],
                         [(("bound-widened", "assert", "assert G ==> 0 <= k && k < n", "k < n"), 1)])
        # and the other way round, where the two variants of one `<=` are one comparison, so that one of them killed covers it
        rs = self.bounds("a", row, {"<=": "same", "<": "lost"})
        self.assertEqual([g.key[3] for g in vm.owed_groups(rs, None, None)[0]], ["0 <= k"])
        both = [r for r in rs if "<=" in r.desc.split("`")[1]]
        self.assertEqual(len(both), 2)
        both[0].kind = "lost"
        self.assertEqual(vm.owed_groups(rs, None, None)[0], [])
        # the comparison is folded as the row is: generated names of two tests do not part a group
        rs = self.bounds("a", "assert x__1 < y__2", {"<": "same"}) + self.bounds("b", "assert x__7 < y__9", {"<": "lost"})
        self.assertEqual(vm.owed_groups(rs, None, None)[0], [])
        self.assertIn("| `k < n` |", vm.owed_report("t", self.bounds("a", row, {"<=": "lost", "<": "same"}), None, None, None))

    def section(self, text, head):
        """The lines below the heading `head` (to the next heading of any level)."""
        lines = text.split("\n")
        at = lines.index(head) + 1
        end = next((i for i in range(at, len(lines)) if lines[i].startswith("#")), len(lines))
        return "\n".join(lines[at:end])

    STRONG = "## Rows made stronger (amount-raised, bound-moved, bound-strengthened, guard-true)"

    def test_the_strengthening_classes_have_a_section_of_their_own_and_the_main_one_holds_none(self):
        rs = [self.result("a", cls, "same", f"assert x__1 < v_{i}") for i, cls in enumerate(("guard-true", "amount-raised", "bound-strengthened", "bound-moved"))]
        rs += [self.result("b", "guard-true", "new", "assert x__2 < v_0", line=7)]
        text = vm.owed_report("t", rs, None, None, None)
        self.assertIn("**0 are NEW**", text)
        self.assertIn("4 of their groups have a survivor, 0 explained and **4 unexplained**.", text)
        self.assertIn("No new unkilled group is owed.", self.section(text, "## Unkilled groups of the covering classes"))
        self.assertNotIn("guard-true", self.section(text, "## Unkilled groups of the covering classes"))
        unexplained = self.section(text, "### Unexplained")
        for cls in ("guard-true", "amount-raised", "bound-strengthened", "bound-moved"):
            self.assertIn(f"| {cls} | assert | 1 |", unexplained)
        self.assertNotIn(self.STRONG, vm.owed_report("t", [self.result("a", "assert-dropped", "same", "assert 1 <= 3")], None, None, None))

    def test_a_strengthened_row_is_explained_only_by_a_kill_of_a_dropped_or_weakened_row_of_its_keyword_and_shape(self):
        row = "assert x__1 < v_a"
        strong = [self.result("a", "guard-true", "same", row)]

        def explained(*others):
            text = vm.owed_report("t", strong + list(others), None, None, None)
            self.assertEqual("**1 unexplained**" in text, "**0 unexplained**" not in text, text)
            return "**0 unexplained**" in text

        self.assertFalse(explained())
        for cls in ("assert-dropped", "conjunct-dropped", "bound-widened", "walk-linkrow-dropped"):
            self.assertIn(cls, vm.DROPS_OR_WEAKENS)
            self.assertTrue(explained(self.result("b", cls, "lost", "assert x__9 < v_a", line=9)), cls)
        # not by a survivor or a mutant without a verdict of such a class, a kill of another shape or keyword, or a kill that drops nothing
        self.assertFalse(explained(self.result("b", "assert-dropped", "same", row)))
        self.assertFalse(explained(self.result("b", "assert-dropped", "invalid", row)))
        self.assertFalse(explained(self.result("b", "assert-dropped", "lost", "assert x__1 < v_b")))
        self.assertFalse(explained(self.result("b", "clause-dropped", "lost", "requires x__1 < v_a")))
        for cls in ("guard-true", "amount-raised", "bound-strengthened", "bound-moved", "freeze-moved", "freeze-doubled", "walk-giveback-moved",
                    "chain-cond-negated"):
            self.assertNotIn(cls, vm.DROPS_OR_WEAKENS)
            self.assertFalse(explained(self.result("b", cls, "lost", row)), cls)
        self.assertFalse(vm.STRENGTHENING & vm.DROPS_OR_WEAKENS)
        # a clause of a contract is explained by the clause dropped
        clause = [self.result("a", "guard-true", "same", "requires x__1 < v_a"), self.result("b", "clause-dropped", "lost", "requires x__9 < v_a")]
        self.assertIn("**0 unexplained**", vm.owed_report("t", clause, None, None, None))
        text = vm.owed_report("t", strong + [self.result("b", "assert-dropped", "lost", row, line=9)], None, None, None)
        self.assertIn("| guard-true | assert | 1 | assert-dropped, b V9 |", self.section(text, "### Explained"))
        self.assertIn("None.", self.section(text, "### Unexplained"))

    def not_measured(self, text):
        return self.section(text, "## Not measured (unexplained)") if "## Not measured (unexplained)" in text else ""

    def test_a_group_of_which_no_mutant_has_a_verdict_is_listed_as_unexplained(self):
        row = "assert x__1 < v_a"
        lost = vm.Result("a", "c23", "assert-dropped", 4, "line 4: x", "invalid", 1.0, 1.0, "timed out\nafter 300s", row)
        text = vm.owed_report("t", [lost], None, None, None)
        self.assertIn("1 mutants have no verdict; **1 groups have none with one and are unexplained**", text)
        self.assertIn("| assert-dropped | assert | 1 | a V4 | timed out after 300s | `assert x__1 < v_a` |", self.not_measured(text))
        # a strengthening mutant's kill on the row does not hide it
        self.assertIn("assert-dropped", self.not_measured(vm.owed_report("t", [lost, self.result("b", "guard-true", "lost", row)], None, None, None)))
        # a mutant of the group with a verdict does
        self.assertEqual(self.not_measured(vm.owed_report("t", [lost, self.result("b", "assert-dropped", "lost", row)], None, None, None)), "")
        # nor does another comparison of the row
        bound = self.bounds("a", "assert 0 <= k && k < n", {"<=": "lost", "<": "invalid"})
        self.assertIn("| `k < n` |", self.not_measured(vm.owed_report("t", bound, None, None, None)))
        # a strengthened row without a verdict is listed unless a kill explains it, and then it is said so
        strong = vm.Result("a", "c23", "guard-true", 4, "line 4: x", "invalid", 1.0, 1.0, "timed out", row)
        self.assertIn("| guard-true |", self.not_measured(vm.owed_report("t", [strong], None, None, None)))
        text = vm.owed_report("t", [strong, self.result("b", "assert-dropped", "lost", row, line=9)], None, None, None)
        self.assertEqual(self.not_measured(text), "")
        self.assertIn("| guard-true | assert | not measured | assert-dropped, b V9 |", self.section(text, "### Explained"))

    def test_the_list_of_mutants_without_a_verdict_is_read_with_the_results_and_none_of_it_is_dropped(self):
        import dataclasses
        import json
        vd = self.dir / "vpr"
        (vd / "tests").mkdir(parents=True)
        (vd / "tests" / "t.c.c23.vpr").write_text("method m()\n  assert q__1 < v_a\n  assert q__1 < v_b\n  assert 0 <= k && k < n\n")
        res = self.dir / "r.jsonl"
        # the results hold the test (its mode), a measured mutant of line 3 and one of the two comparisons of line 4
        rows = [self.result("tests/t.c", "assert-dropped", "lost", "assert q__1 < v_b", line=3)] + self.bounds("tests/t.c", "assert 0 <= k && k < n", {"<=": "lost", "<": "lost"})[:1]
        rows[-1].line = 4
        res.write_text("".join(json.dumps(dataclasses.asdict(r)) + "\n" for r in rows))
        listed = self.dir / "not_measured.txt"
        listed.write_text("tests/t.c\tassert-dropped\t2\ttimed out after 300s\n"
                          "tests/t.c\tassert-dropped\t3\ttimed out, and measured since\n"
                          "tests/t.c\tbound-widened\t4\ttimed out\n"
                          "tests/gone.c\tassert-dropped\t2\tmemory limit\n")
        out = self.dir / "owed.md"
        argv = ["--vpr-dir", str(vd), "--from-results", str(res), "--owed", str(out)]
        self.assertEqual(vm.main(argv), 0)
        self.assertEqual(self.not_measured(out.read_text()), "")
        self.assertEqual(vm.main(argv + ["--not-measured", str(listed)]), 0)
        text = out.read_text()
        found = self.not_measured(text)
        self.assertIn("| assert-dropped | assert | 1 | tests/t.c V2 | timed out after 300s | `assert q__1 < v_a` |", found)
        # no file of the test at all: listed by test and line
        self.assertIn("| assert-dropped | ? | 1 | tests/gone.c V2 | memory limit |", found)
        # the comparison of a listed bound mutant is not known: it is not covered by the measured one of the same row
        self.assertIn("| bound-widened | assert | 1 | tests/t.c V4 |", found)
        self.assertNotIn("measured since", found)
        self.assertIn("3 groups have none with one and are unexplained", text)
        # an entry that the results hold as `invalid` already is counted once
        results = vm.load_results(res) + [vm.Result("tests/t.c", "c23", "assert-dropped", 2, "d", "invalid", 1.0, 1.0, "why", "assert q__1 < v_a")]
        self.assertEqual(len(vm.with_not_measured(results, vm.load_not_measured(listed)[:1], vd)), len(results))

    def test_a_list_of_mutants_without_a_verdict_that_cannot_be_read_is_refused(self):
        listed = self.dir / "n.txt"
        res = self.dir / "r.jsonl"
        res.write_text("")
        argv = ["--vpr-dir", str(self.dir), "--from-results", str(res)]
        for text in ("tests/t.c\tassert-dropped\n", "tests/t.c\tassert-droped\t3\tx\n", "tests/t.c\tassert-dropped\tV3\tx\n", "tests/t.c (base): boom\n"):
            listed.write_text(text)
            self.assertEqual(vm.main(argv + ["--owed", str(self.dir / "o.md"), "--not-measured", str(listed)]), 2, text)
        self.assertEqual(vm.main(argv + ["--owed", str(self.dir / "o.md"), "--not-measured", str(self.dir / "none")]), 2)
        listed.write_text("")
        self.assertEqual(vm.main(argv + ["--not-measured", str(listed)]), 2)  # nothing would read it

    def test_an_older_result_of_a_strengthened_bound_is_read_as_such_and_a_weakened_one_keeps_its_name(self):
        row = "assert 0 <= k && k < n ==> a__1 < b"
        old = "line 4: `0 <= k`: the right operand raised by one (a weaker row)"
        r = vm.Result("t", "c23", "bound-widened", 4, old, "lost", 1.0, 1.0, "", row)
        self.assertEqual(vm.effective_class(r, row), "bound-strengthened")
        # its kill no longer covers a group of the weakened rows of this shape
        rs = [r, self.result("a", "bound-widened", "same", row)]
        self.assertEqual(sorted(g.key[0] for g in vm.owed_groups(rs, None, set())[0]), ["bound-widened"])
        weak = "line 4: `0 <= k`: the right operand raised by one (a weaker row)"
        w = vm.Result("t", "c23", "bound-widened", 4, weak, "lost", 1.0, 1.0, "", "assert G ==> 0 <= k")
        self.assertEqual(vm.effective_class(w, w.row), "bound-widened")
        self.assertEqual(vm.effective_class(w, ""), "bound-widened")
        # the later older name of the same mutation in a guard: never a weakened row, whether or not the row can be read again
        g = vm.Result("t", "c23", "guard-widened", 4, "line 4: `0 <= k`: the right operand raised by one (a stronger row: in a guard)", "lost", 1.0, 1.0, "", row)
        self.assertEqual([vm.effective_class(g, t) for t in (row, "")], ["bound-strengthened", "bound-strengthened"])
        moved = "assert (0 <= k) <==> b"
        self.assertEqual(vm.effective_class(g, moved), "bound-moved")
        self.assertEqual(sorted(k.key[0] for k in vm.owed_groups([g, self.result("a", "bound-widened", "same", row)], None, set())[0]), ["bound-widened"])

    def test_without_new_vs_every_unkilled_group_is_new(self):
        new, older = vm.owed_groups([self.result("a", "assert-dropped", "same", "assert 1 <= 3")], None, None)
        self.assertEqual((len(new), len(older)), (1, 0))

    def test_invalid_mutants_and_base_runs_belong_to_no_group(self):
        rs = [self.result("a", "assert-dropped", "invalid", "assert 1 <= 3"), self.result("a", "base", "same", "")]
        self.assertEqual(vm.groups_of(rs), {})

    def test_the_shape_width_cuts_the_row_and_zero_keeps_it_whole(self):
        long_a, long_b = "assert " + "a && " * 50 + "x__1 < 3", "assert " + "a && " * 50 + "x__1 <= 4"
        rs = [self.result("a", "assert-dropped", "same", long_a), self.result("a", "assert-dropped", "same", long_b, line=5)]
        self.assertEqual(len(vm.groups_of(rs, width=80)), 1)
        self.assertEqual(len(vm.groups_of(rs, width=0)), 2)
        old = vm.known_shapes(self.regen("w", long_a + "\n"), 80)
        self.assertEqual((len(vm.owed_groups(rs, None, old, 80)[0]), len(vm.owed_groups(rs, None, old, 80)[1])), (0, 1))
        old0 = vm.known_shapes(self.regen("w0", long_a + "\n"), 0)
        self.assertEqual((len(vm.owed_groups(rs, None, old0, 0)[0]), len(vm.owed_groups(rs, None, old0, 0)[1])), (1, 1))

    def test_a_result_without_a_row_reads_it_from_the_kept_viper(self):
        vd = self.dir / "vpr"
        (vd / "tests").mkdir(parents=True)
        (vd / "tests" / "t.c.c23.vpr").write_text("method m()\n  assert q__1 < 8\n")
        (vd / "tests" / "t.c.c23.vpr.map").write_text("2\tassert.failed\tassertion\ttests/t.c\t5\t3\tm\n")
        r = vm.Result("tests/t.c", "c23", "assert-dropped", 2, "", "same", 1.0, 1.0)
        self.assertEqual(vm.row_of(r, vd), "assert q__1 < 8")
        self.assertEqual(vm.c_line_of(r, vd), "tests/t.c:5")

    def test_the_owed_file_lists_new_groups_only_with_an_example_and_cli_reads_results(self):
        old = self.regen("old", "  assert 1 <= 3\n")
        res = self.dir / "r.jsonl"
        rows = [self.result("tests/t.c", "assert-dropped", "same", "assert 2 <= 9"), self.result("tests/t.c", "bound-widened", "same", "assert k__1 < n__2", line=5),
                self.result("tests/t.c", "clause-dropped", "lost", "requires 0 < 1", line=6)]
        import dataclasses
        import json
        res.write_text("\n".join(json.dumps(dataclasses.asdict(r)) for r in rows) + "\n")
        out = self.dir / "owed.md"
        self.assertEqual(vm.main(["--vpr-dir", str(self.dir), "--from-results", str(res), "--new-vs", str(old), "--owed", str(out)]), 0)
        text = out.read_text()
        self.assertIn("**1 are NEW**", text)
        self.assertIn("| bound-widened | assert | 1 | 1 | tests/t.c V5 |", text)
        self.assertNotIn("| clause-dropped", text)  # killed
        self.assertIn("## Old shapes", text)

    def test_the_command_line_needs_tests_or_results_and_a_regen_directory(self):
        self.assertEqual(vm.main(["--vpr-dir", str(self.dir)]), 2)
        self.assertEqual(vm.main(["--vpr-dir", str(self.dir), "--from-results", "x.jsonl", "t.c"]), 2)
        self.assertEqual(vm.main(["--vpr-dir", str(self.dir), "--from-results", "x.jsonl", "--new-vs", str(self.dir / "nope")]), 2)


class SummaryTests(unittest.TestCase):
    def test_the_summary_counts_survivors_killed_and_invalid_per_class(self):
        rs = [vm.Result("t", "m", "assert-dropped", 4, "", "lost", 2.0, 1.0), vm.Result("t", "m", "assert-dropped", 5, "", "same", 4.0, 1.0),
              vm.Result("t", "m", "assert-dropped", 6, "", "invalid", 0.0, 1.0), vm.Result("t", "m", "base", 0, "", "same", 9.0, 1.0)]
        self.assertIn("| assert-dropped | 3 | 1 | 1 | 1 | 2.00 |", vm.summarize(rs))


# ----------------------------------------------------------------------------------------------------------------------
# the comparison is by COUNT of the driver's reports per (category, file, C line)
# ----------------------------------------------------------------------------------------------------------------------

# Viper lines 3, 4 and 5 are rows of C line 9 (two different reports; line 5 says what line 3 says, so the driver prints it once), line 6 is a
# row of C line 12 and line 7 one more of C line 9 that says a third thing
COUNT_VPR = ["method m()", "{", "  assert a", "  assert b", "  assert a2", "  assert c", "  assert d", "}", ""]
COUNT_MAP = "\n".join(["3\tassert.failed\tpermission\tt.c\t9\t1\tthe first place",
                       "4\tassert.failed\tpermission\tt.c\t9\t1\tthe second place",
                       "5\tassert.failed\tpermission\tt.c\t9\t1\tthe first place",
                       "6\tassert.failed\tpermission\tt.c\t12\t1\tanother line",
                       "7\tassert.failed\tpermission\tt.c\t9\t1\tthe third place", ""])
K9 = ("permission", "t.c", 9)
K12 = ("permission", "t.c", 12)


def assert_error(line):
    return rt.ReportedError("assert", "assertion.false", line, "t.vpr", f"Assert might fail. Assertion x might not hold. (t.vpr@{line}.3)")


def canned(*lines, verified=False, problem=None):
    return vm.Run(verified, [assert_error(n) for n in lines], problem, 1.0, 1.0)


class CountTests(unittest.TestCase):
    rows = vm.parse_map(COUNT_MAP)

    def test_reports_are_counted_as_the_driver_prints_them(self):
        self.assertEqual(vm.map_errors(canned(3, 4).errors, self.rows), (vm.Counts({K9: 2}), []))
        self.assertEqual(vm.map_errors(canned(3, 4, 7, 6).errors, self.rows)[0], vm.Counts({K9: 3, K12: 1}))
        # two rows that say the same thing, at two Viper lines, and one row failing twice, are one report
        self.assertEqual(vm.map_errors(canned(3, 5).errors, self.rows)[0], vm.Counts({K9: 1}))
        self.assertEqual(vm.map_errors(canned(3, 3).errors, self.rows)[0], vm.Counts({K9: 1}))

    def test_two_rows_that_differ_in_the_note_alone_are_two_reports(self):
        rows = vm.parse_map("3\tassert.failed\tpermission\tt.c\t9\t1\tm\th.h:1:one\n4\tassert.failed\tpermission\tt.c\t9\t1\tm\th.h:2:two\n"
                            "5\tassert.failed\tpermission\tt.c\t9\t1\tm\th.h:1:one\n")
        self.assertEqual([r.note for r in rows], ["h.h:1:one", "h.h:2:two", "h.h:1:one"])
        self.assertEqual(vm.map_errors(canned(3, 4).errors, rows)[0], vm.Counts({K9: 2}))
        self.assertEqual(vm.map_errors(canned(3, 5).errors, rows)[0], vm.Counts({K9: 1}))

    def test_one_of_two_errors_at_a_line_gone_is_lost(self):
        base = vm.Counts({K9: 2})
        kind, detail = vm.judge(base, canned(3), self.rows)
        self.assertEqual((kind, detail), ("lost", "lost permission@L9 (2 -> 1)"))
        self.assertEqual(vm.Result("t", "c23", "assert-dropped", 4, "", kind, 0, 0).verdict, "killed")

    def test_a_third_error_at_a_line_that_expects_two_is_new(self):
        kind, detail = vm.judge(vm.Counts({K9: 2}), canned(3, 4, 7), self.rows)
        self.assertEqual((kind, detail), ("new", "new permission@L9 (2 -> 3)"))
        # and a new key is new, as before
        kind, detail = vm.judge(vm.Counts({K9: 2}), canned(3, 4, 6), self.rows)
        self.assertEqual((kind, detail), ("new", "new permission@L12"))

    def test_equal_counts_are_a_survivor_whichever_rows_fail(self):
        for lines in ((3, 4), (4, 7), (5, 7), (3, 4, 5)):
            with self.subTest(lines=lines):
                self.assertEqual(vm.judge(vm.Counts({K9: 2}), canned(*lines), self.rows), ("same", ""))

    def test_one_key_down_and_another_up_is_lost(self):
        kind, detail = vm.judge(vm.Counts({K9: 2, K12: 1}), canned(3, 6, 6), self.rows)
        self.assertEqual((kind, detail), ("lost", "lost permission@L9 (2 -> 1)"))
        rows = vm.parse_map(COUNT_MAP + "8\tassert.failed\tpermission\tt.c\t12\t1\tmore there\n")
        kind, detail = vm.judge(vm.Counts({K9: 2, K12: 1}), canned(3, 6, 8), rows)  # line 9: 2 -> 1; line 12: 1 -> 2
        self.assertEqual((kind, detail), ("lost", "lost permission@L9 (2 -> 1)"))

    def test_an_unmapped_error_beside_the_same_counts_is_new(self):
        kind, detail = vm.judge(vm.Counts({K9: 2}), canned(3, 4, 2), self.rows)
        self.assertEqual((kind, detail), ("new", "new unmapped@L0"))

    def test_two_expect_lines_at_one_line_are_two(self):
        exp = rt.parse_header("// expect: error permission @ L9\n// expect: error permission @ L9\n// expect: error check @ L12\n", ".c")
        self.assertEqual(vm.expected_mapped(exp, "t.c"), vm.Counts({K9: 2, ("check", "t.c", 12): 1}))


class MeasureCountTests(unittest.TestCase):
    KEY = ("termination", "t.c", 9)
    OTHER = ("permission", "t.c", 10)
    rows = vm.parse_map("6\ttermination.failed\ttermination\tt.c\t9\t3\tthe first call\n8\ttermination.failed\ttermination\tt.c\t9\t3\tthe second call\n"
                        "7\tassert.failed\tpermission\tt.c\t10\t3\tthe row\n9\tassert.failed\tpermission\tt.c\t10\t3\tthe other row\n"
                        "10\ttermination.failed\ttermination\tt.c\t9\t3\tthe third call\n")

    def run_of(self, *lines):
        errors = [rt.ReportedError("termination", "tuple.false", n, "t.vpr", f"Method might not terminate. Termination measure might not decrease. (t.vpr@{n}.3)")
                  if n in (6, 8, 10) else assert_error(n) for n in lines]
        return vm.Run(False, errors, None, 1.0, 1.0)

    def test_one_of_two_termination_errors_at_a_line_lost_is_lost(self):
        base = vm.Counts({self.KEY: 2, self.OTHER: 1})
        kind, detail = vm.judge_measure(base, self.run_of(6, 7), self.rows)
        self.assertEqual((kind, detail), ("lost", "lost termination@L9 (2 -> 1)"))

    def test_both_kept_is_a_survivor_whatever_else_changes(self):
        base = vm.Counts({self.KEY: 2, self.OTHER: 2})
        for lines in ((6, 8, 7, 9), (6, 8, 7), (6, 8), (6, 8, 10, 7, 9)):
            with self.subTest(lines=lines):
                self.assertEqual(vm.judge_measure(base, self.run_of(*lines), self.rows)[0], "same")


class CountedCaseTests(unittest.TestCase):
    """`mutate_case` with a canned Silicon: the fake reports an error for every `assert` row that is still in the file."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory(dir=os.environ.get("TMPDIR"))
        self.addCleanup(self.tmp.cleanup)
        self.runs = []
        self.failing = {3, 4}
        self.base_run = None  # in place of the fake's own for the unmutated file
        patcher = mock.patch.object(vm, "run_silicon", self.fake)
        patcher.start()
        self.addCleanup(patcher.stop)

    def fake(self, path, env, timeout=300, jvm_opts=None):
        self.runs.append(path.name)
        if path.name == "base.vpr" and self.base_run is not None:
            return self.base_run
        lines = path.read_text().split("\n")
        failing = [n for n in sorted(self.failing) if lines[n - 1].lstrip().startswith("assert ")]
        return canned(*failing, verified=not failing)

    def case(self, expected):
        return vm.Case("t.c", "c23", list(COUNT_VPR), COUNT_MAP, vm.parse_map(COUNT_MAP), expected)

    def mutate(self, expected):
        return vm.mutate_case(self.case(expected), {}, Path(self.tmp.name), frozenset({"assert-dropped"}), "expected", 0, 1, 1)

    def test_dropping_one_of_two_rows_of_one_line_is_killed(self):
        results, bad = self.mutate(vm.Counts({K9: 2}))
        self.assertIsNone(bad)
        self.assertEqual([(r.line, r.kind, r.verdict) for r in results if r.cls != "base" and r.line in (3, 4)],
                         [(3, "lost", "killed"), (4, "lost", "killed")])
        # a row the twin is not about: nothing changes
        self.assertEqual({r.kind for r in results if r.line == 7}, {"same"})

    def test_a_base_with_fewer_or_more_reports_than_the_expect_lines_is_invalid_and_no_mutant_runs(self):
        for failing, expected, base_shows, wanted in (({3}, {K9: 2}, 1, 2), ({3, 4}, {K9: 1}, 2, 1), ({3, 5}, {K9: 2}, 1, 2)):
            with self.subTest(failing=failing, expected=expected):
                self.failing, self.runs = failing, []
                results, bad = self.mutate(vm.Counts(expected))
                self.assertEqual((results, bad.cls, bad.kind, self.runs), ([], "base", "invalid", ["base.vpr"]))
                self.assertEqual(bad.detail, f"base {[K9] * base_shows} != expected {[K9] * wanted}")

    def test_a_verified_case_runs_its_mutants_only_when_the_unmutated_viper_verifies(self):
        walk = vm.Case("t.c", "c23", WALK.split("\n"), "", [], vm.Counts())
        for base_run, ran, why in ((canned(verified=True), True, ""),
                                   (canned(3), False, "unmapped assert.failed at Viper line 3"),
                                   (canned(), False, "expect: verified, and the unmutated Viper does not verify")):
            with self.subTest(why=why):
                self.base_run, self.runs, self.failing = base_run, [], set()
                results, bad = vm.mutate_case(walk, {}, Path(self.tmp.name), frozenset(vm.CLASSES), "all", 0, 1, 1)
                self.assertEqual(len(self.runs) > 1, ran)
                if ran:
                    self.assertIsNone(bad)
                    self.assertEqual({r.verdict for r in results if r.cls != "base"}, {"survivor"})
                else:
                    self.assertEqual((results, bad.kind, bad.detail), ([], "invalid", why))

    def test_a_test_file_with_two_expect_lines_at_one_line_gives_a_case_that_counts_two(self):
        test = Path(self.tmp.name) / "t.c"
        test.write_text("// expect: error permission @ L9\n// expect: error permission @ L9\nint x;\n")
        vpr = Path(self.tmp.name) / "vpr"
        kept = vpr / f"{rt.rel(test)}.c23.vpr"
        kept.parent.mkdir(parents=True, exist_ok=True)
        kept.write_text("\n".join(COUNT_VPR))
        Path(str(kept) + ".map").write_text(COUNT_MAP)
        case = vm.load_case(test, vpr)
        self.assertIsInstance(case, vm.Case, case)
        self.assertEqual(case.expected, vm.Counts({("permission", rt.rel(test), 9): 2}))


class OldResultTests(unittest.TestCase):
    def test_a_result_line_of_an_older_run_still_loads_and_groups(self):
        with tempfile.TemporaryDirectory(dir=os.environ.get("TMPDIR")) as tmp:
            path = Path(tmp) / "r.jsonl"
            path.write_text('{"test": "t.c", "mode": "c23", "cls": "assert-dropped", "line": 3, "desc": "d", "kind": "same", "cpu": 1.0, "wall": 1.0}\n'
                            '{"test": "t.c", "mode": "c23", "cls": "assert-dropped", "line": 4, "desc": "d", "kind": "lost", "cpu": 1.0, "wall": 1.0, '
                            '"detail": "lost permission@L9", "row": "assert b", "gone": 1}\n')
            old, newer = vm.load_results(path)
            self.assertEqual((old.detail, old.row, old.verdict, newer.verdict, newer.row), ("", "", "survivor", "killed", "assert b"))
            self.assertEqual(sum(g.survived + g.killed for g in vm.groups_of([old, newer]).values()), 2)


class GateTests(unittest.TestCase):
    """The twin of the gate: it must fail, not skip, when CERASTES_REQUIRE_E2E=1 and a pinned tool is missing."""

    def gated(self, tools, require):
        @silicon_gate(tools, require)
        class Inner(unittest.TestCase):
            def test_x(self):
                pass
        result = unittest.TestResult()
        unittest.defaultTestLoader.loadTestsFromTestCase(Inner).run(result)
        return result

    def test_present_tools_run_the_tests(self):
        r = self.gated({k: "x" for k in TOOL_KEYS}, True)
        self.assertEqual((r.testsRun, len(r.skipped), len(r.errors), len(r.failures)), (1, 0, 0, 0))

    def test_missing_tools_skip_without_the_switch_and_say_which(self):
        r = self.gated({"CERASTES_JAVA": "x"}, False)
        self.assertEqual((len(r.skipped), len(r.errors)), (1, 0))
        self.assertIn("SILICON_JAR, Z3_EXE missing", r.skipped[0][1])

    def test_missing_tools_fail_with_the_switch(self):
        r = self.gated({"CERASTES_JAVA": "x"}, True)
        self.assertEqual((len(r.skipped), len(r.errors) + len(r.failures)), (0, 1))
        self.assertIn("CERASTES_REQUIRE_E2E=1", (r.errors + r.failures)[0][1])

    def test_a_tool_path_that_is_not_a_file_is_missing(self):
        self.assertEqual(pinned_tools({"CERASTES_JAVA": "/nonexistent/java", "Z3_EXE": __file__}), {"Z3_EXE": __file__})

    def test_build_env_sh_is_read_when_the_environment_names_nothing(self):
        self.assertEqual(set(pinned_tools(load=lambda: {})), set())
        self.assertEqual(set(pinned_tools(load=lambda: {k: __file__ for k in TOOL_KEYS})), set(TOOL_KEYS))

    def test_the_real_tools_exist_under_the_switch(self):
        if e2e_required():
            self.assertEqual(set(TOOLS), set(TOOL_KEYS), "the pinned tools are missing: scripts/bootstrap.sh")


class ExhaleModeTests(unittest.TestCase):
    """Record 0071 item 13 (Part T): `run_silicon` of the mutation tool passes `--exhaleMode=2` right after `--numberOfParallelVerifiers 1` exactly when the file
    it runs (a mutant included) declares a predicate, as the harness's `silicon_command` does.  A fake `java` records its arguments (no Silicon is needed)."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        tmp = Path(self.tmp.name)
        self.log = tmp / "args.log"
        java = tmp / "java"
        java.write_text(f'#!/bin/sh\nprintf \'%s\\n\' "$@" > {self.log}\n')
        java.chmod(0o755)
        self.env = {"CERASTES_JAVA": str(java), "SILICON_JAR": "s.jar", "Z3_EXE": "z3"}

    def args_for(self, text):
        path = Path(self.tmp.name) / "t.vpr"
        path.write_text(text)
        vm.run_silicon(path, self.env, jvm_opts=[])
        return self.log.read_text().split("\n")[:-1], str(path)

    def test_a_file_with_a_predicate_is_run_with_the_option_before_the_file(self):
        args, path = self.args_for("predicate P_t(x: Ref) {\n  true\n}\nmethod m() {}\n")
        self.assertEqual(args[-3:], ["1", "--exhaleMode=2", path])
        self.assertEqual(args[args.index("--numberOfParallelVerifiers") + 1:], ["1", "--exhaleMode=2", path])

    def test_a_file_without_one_is_run_as_before(self):
        args, path = self.args_for("// predicate P(x: Ref) {}\nmethod m() {}\n")
        self.assertEqual(args[args.index("--numberOfParallelVerifiers") + 1:], ["1", path])

    def test_a_mutant_that_keeps_the_declaration_keeps_the_option(self):
        # every mutation class works on a row of a method or a predicate body (assert, exhale, requires, ensures, invariant, a chain, a bound, an amount, a guard):
        # none deletes a line that starts with `predicate `
        text = "predicate P_t(x: Ref) {\n  true\n}\nmethod m(x: Int)\n  requires x > 0\n{\n  assert x > 0\n}\n"
        lines = text.split("\n")[:-1]
        targets = [n for n, line in enumerate(lines, 1) if line.lstrip().startswith(("assert", "requires"))]
        muts = vm.generate(lines, targets)
        self.assertTrue(muts)
        for m in muts:
            with self.subTest(m.desc):
                mutant, _ = vm.lm.apply(lines, None, m)
                path = Path(self.tmp.name) / "mutant.vpr"
                path.write_text(mutant)
                self.assertTrue(rt.vpr_declares_predicate(path), mutant)
                self.assertIn("--exhaleMode=2", rt.silicon_exhale_args(path))


@silicon_gate(TOOLS, e2e_required())
class SiliconTests(unittest.TestCase):
    """Real Silicon runs on SMALL (about 3 s each)."""

    @classmethod
    def setUpClass(cls):
        patcher = mock.patch.dict(os.environ, TOOLS)
        patcher.start()
        cls.addClassCleanup(patcher.stop)
        cls.tmp = tempfile.TemporaryDirectory(dir=os.environ.get("TMPDIR"))
        cls.env = vm.silicon_env()
        case = vm.Case("t.c", "c23", SMALL.split("\n"), SMALL_MAP, vm.parse_map(SMALL_MAP), {("assertion", "t.c", 5)})
        cls.results, cls.bad = vm.mutate_case(case, cls.env, Path(cls.tmp.name), frozenset(vm.CLASSES), "all", 0, 1, 4)

    @classmethod
    def tearDownClass(cls):
        cls.tmp.cleanup()

    def of(self, cls, line):
        return [r for r in self.results if r.cls == cls and r.line == line]

    def test_the_base_reproduces_the_expected_error(self):
        self.assertIsNone(self.bad)
        self.assertEqual(self.of("base", 0)[0].kind, "same")

    def test_dropping_the_row_that_fails_is_killed_the_twin_exercises_it(self):
        r = self.of("assert-dropped", 4)[0]
        self.assertEqual((r.kind, r.verdict), ("verified", "killed"))

    def test_dropping_a_row_the_twin_is_not_about_survives(self):
        r = self.of("assert-dropped", 5)[0]
        self.assertEqual((r.kind, r.verdict), ("same", "survivor"))

    def test_a_weakened_conjunct_row_survives_where_the_twin_does_not_read_it(self):
        rs = self.of("conjunct-dropped", 6)
        self.assertTrue(rs and all(r.verdict == "survivor" for r in rs), rs)

    def test_a_row_without_a_less_than_has_no_bound_mutant(self):
        self.assertEqual(self.of("bound-widened", 4), [])

    def test_dropping_an_exhale_that_fails_is_killed_and_an_unrelated_assert_survives(self):
        lines = ["field f: Int", "method m(x: Ref)", "{", "  exhale acc(x.f)", "  assert true", "}", ""]
        # here the exhale itself fails (and has a map entry); the exhale of a method that holds a target row is dropped either way
        mp = "4\texhale.failed\tleak\tt.c\t9\t1\tleak\n5\tassert.failed\tassertion\tt.c\t9\t1\tcheck\n"
        case = vm.Case("t.c", "c23", lines, mp, vm.parse_map(mp), {("leak", "t.c", 9)})
        results, bad = vm.mutate_case(case, self.env, Path(self.tmp.name) / "exh", frozenset(vm.CLASSES), "all", 0, 1, 2)
        self.assertIsNone(bad)
        ex = [r for r in results if r.cls == "exhale-dropped"]
        self.assertEqual([(r.line, r.verdict) for r in ex], [(4, "killed")])
        asserts = [r for r in results if r.cls == "assert-dropped"]
        self.assertEqual([(r.line, r.verdict) for r in asserts], [(5, "survivor")])

    def test_dropping_the_measure_of_a_non_decreasing_recursion_is_killed(self):
        # f(n) calls itself on n with `decreases n`: the termination error at the call; without the clause the method is not checked and verifies
        case = vm.Case("t.c", "c23", REC.split("\n")[:8] + [""], REC_MAP, vm.parse_map(REC_MAP), {("termination", "t.c", 9)})
        results, bad = vm.mutate_case(case, self.env, Path(self.tmp.name) / "meas", frozenset({"measure-dropped"}), "expected", 0, 1, 2)
        self.assertIsNone(bad)
        ms = [r for r in results if r.cls == "measure-dropped"]
        self.assertEqual([(r.line, r.kind, r.verdict) for r in ms], [(3, "verified", "killed")])

    def test_every_walk_mutant_of_a_verifying_walk_is_killed_and_the_break_and_link_row_have_none(self):
        case = vm.Case("t.c", "c23", WALK.split("\n"), "", [], set())
        results, bad = vm.mutate_case(case, self.env, Path(self.tmp.name) / "walk", frozenset(vm.CLASSES), "all", 0, 1, 4)
        self.assertIsNone(bad)
        walk = [r for r in results if r.cls != "base"]
        self.assertEqual(sorted({r.cls for r in walk}), ["walk-giveback-dropped", "walk-giveback-moved", "walk-step-dropped", "walk-wc-dropped"])
        self.assertEqual([(r.cls, r.line, r.kind, r.detail) for r in walk if r.verdict != "killed"], [])

    def test_every_walk_mutant_of_a_verifying_walk_over_a_predicate_is_killed(self):
        case = vm.Case("t.c", "c23", WALK_K2.split("\n"), "", [], set())
        results, bad = vm.mutate_case(case, self.env, Path(self.tmp.name) / "walk_k2", frozenset(vm.CLASSES), "all", 0, 1, 4)
        self.assertIsNone(bad)
        walk = [r for r in results if r.cls != "base"]
        self.assertEqual(sorted({r.cls for r in walk}), ["walk-giveback-dropped", "walk-giveback-moved", "walk-step-dropped", "walk-wc-dropped"])
        self.assertEqual([(r.cls, r.line, r.kind, r.detail) for r in walk if r.verdict != "killed"], [])

    def test_a_result_carries_the_row_it_changed(self):
        self.assertEqual(self.of("assert-dropped", 4)[0].row, "assert x > 1")

    def test_every_run_has_a_cpu_time(self):
        self.assertTrue(all(r.cpu > 0 for r in self.results))

    def test_a_mutation_silicon_cannot_read_is_invalid_not_a_survivor(self):
        path = Path(self.tmp.name) / "broken.vpr"
        path.write_text("method m(x: Int)\n{\n  assert x >\n}\n")
        run = vm.run_silicon(path, self.env)
        self.assertEqual(vm.judge({("assertion", "t.c", 5)}, run, vm.parse_map(SMALL_MAP))[0], "invalid")


if __name__ == "__main__":
    unittest.main()
