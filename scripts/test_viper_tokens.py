#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for the token-level check of scripts/lint_viper.py (record 0067, item 17;
scripts/viper_tokens/).

The tool runs Silicon's own parser; the check compares its leaves with the lint's code view.
Every LEXICAL repro of the audits A5r, A5r2 and A5r3 (a string, an annotation, a block comment
that hides code, a lone carriage return, a digit glued to a keyword, `define`) must be refused
by the token check ALONE: the tests below run it with the lint's item 15 gates and row rules
taken out (`lint_vpr` is mocked to find nothing).  Each check has a twin: a weakened check
(a check_records that compares less) must fail a test here.

Needs build/tools/viper-tokens.jar (scripts/bootstrap.sh builds it) and the pinned Silicon.
"""

import os
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import lint_viper as lv  # noqa: E402
from viper_tokens import token_check as tc  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent

GOOD = """method m(x: Int) returns (r: Int)
  requires 0 <= x
  ensures r == x
{
  r := x
}
"""

# The pieces of the audits' repros: a Viper file that Silicon verifies and the lint's text reading takes for something else.
# The base of the audits was the line after 154 of array_literal_decay.c.c23.vpr; any statement position does.
GOOD_LINES = GOOD.split("\n")


def with_body(*lines: str) -> str:
    """GOOD with `lines` as statements before `r := x`."""
    out = GOOD_LINES[:4] + list(lines) + GOOD_LINES[4:]
    return "\n".join(out)


class Case(unittest.TestCase):
    def setUp(self) -> None:
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.dir = Path(self.tmp.name)

    def write(self, text: str, name: str = "t.vpr") -> Path:
        path = self.dir / name
        with path.open("w", encoding="utf-8", newline="") as f:
            f.write(text)
        return path

    def token_problems(self, text: str, name: str = "t.vpr") -> list[str]:
        """The problems of the token check alone, through `lint_file` with the lint's own rules taken out."""
        path = self.write(text, name)
        with mock.patch.object(lv, "lint_vpr", return_value=[]):
            return lv.lint_file(path)

    def assertRefused(self, text: str, *fragments: str) -> list[str]:
        problems = self.token_problems(text)
        self.assertTrue(problems, f"the token check passed:\n{text}")
        for f in fragments:
            self.assertTrue(any(f in p for p in problems), f"no problem with {f!r} in {problems}")
        return problems

    def assertClean(self, text: str) -> None:
        self.assertEqual(self.token_problems(text), [], text)


class DefaultsTests(Case):
    def test_on_by_default(self) -> None:
        self.assertIs(lv.TOKEN_CHECK, True)

    def test_a_good_file_passes(self) -> None:
        self.assertClean(GOOD)

    def test_what_the_lint_reads_is_clean_with_the_real_rules_too(self) -> None:
        # the whole lint, on a file with no map: the token check adds nothing to a plain file
        problems = [p for p in lv.lint_file(self.write(GOOD)) if "record 0067 item 17" in p]
        self.assertEqual(problems, [])

    def test_a_missing_jar_is_a_refusal(self) -> None:
        path = self.write(GOOD)
        with mock.patch.object(tc, "JAR", self.dir / "viper-tokens.jar"):
            problems = lv.lint_file(path)
        self.assertTrue(any("viper-tokens.jar" in p and "missing" in p and "refuses" in p for p in problems), problems)

    def test_a_missing_silicon_jar_is_a_refusal(self) -> None:
        path = self.write(GOOD)
        with mock.patch.dict(os.environ, {"SILICON_JAR": str(self.dir / "nope.jar")}), \
                mock.patch("run_tests.load_env", return_value={"CERASTES_JAVA": os.environ.get("CERASTES_JAVA", "java"),
                                                                 "SILICON_JAR": str(self.dir / "nope.jar")}):
            problems = lv.lint_file(path)
        self.assertTrue(any("nope.jar" in p and "missing" in p for p in problems), problems)

    def test_a_tool_that_gives_no_result_is_a_refusal(self) -> None:
        path = self.write(GOOD)
        with mock.patch.object(lv, "lint_vpr", return_value=[]), \
                mock.patch.object(tc, "check_files", return_value={}):
            problems = lv.lint_file(path)
        self.assertTrue(any("no token-level result" in p for p in problems), problems)

    def test_a_directory_reports_a_missing_tool_once(self) -> None:
        for n in range(3):
            self.write(GOOD, f"f{n}.vpr")
        with mock.patch.object(tc, "JAR", self.dir / "viper-tokens.jar"), mock.patch.object(lv, "lint_vpr", return_value=[]):
            problems, n, _note, _run = lv.lint_directory(self.dir, lambda: False)
        refusals = [p for p in problems if "viper-tokens.jar" in p]
        self.assertEqual(len(refusals), 1, problems)
        self.assertEqual(n, 3)

    def test_check_sh_runs_both_lint_commands_without_a_switch(self) -> None:
        check = (ROOT / "scripts" / "check.sh").read_text(encoding="utf-8")
        for line in ("python3 scripts/lint_viper.py\n", "python3 scripts/lint_viper.py build/vir-selftest/*.vpr\n"):
            self.assertIn(line, check)
        # this suite runs in the harness self-test stage: check.sh runs the self-tests' runner (decision 0016 item 16), and
        # the runner's table holds it
        import run_selftests as rs

        def runs_this_suite(text: str, suites: tuple) -> bool:
            return bool(re.search(r"(?m)^ *python3 scripts/run_selftests\.py$", text)) and "test_viper_tokens" in suites

        self.assertTrue(runs_this_suite(check, rs.SUITES))
        line = "  python3 scripts/run_selftests.py\n"
        self.assertFalse(runs_this_suite(check.replace(line, ""), rs.SUITES))
        self.assertFalse(runs_this_suite(check.replace(line, "# " + line), rs.SUITES))
        self.assertFalse(runs_this_suite(check, tuple(s for s in rs.SUITES if s != "test_viper_tokens")))
        # there is no command-line switch for the check to be run with off
        self.assertNotIn("token", lv.main.__doc__ or "")
        out = subprocess.run([sys.executable, str(ROOT / "scripts" / "lint_viper.py"), "--help"], capture_output=True, text=True)
        self.assertNotIn("token", out.stdout.lower())


class ReproTests(Case):
    """The lexical repros of A5r, A5r2 and A5r3, each refused by the token check alone."""

    # A5r issue 1: a string hides `[A, B]` from the comment-stripped text
    def test_a5r_string_hides_inhale_exhale_pair(self) -> None:
        self.assertRefused(with_body('  assert @a("x /*") true && [false, true] && @b("*/ y") true'), "a string literal or an annotation")

    def test_a5r_multi_line_string(self) -> None:
        self.assertRefused(with_body('  assert @a("x', '/*', '") true && [false, true] && @b("*/ y") true'), "a string literal or an annotation")

    # A5r issue 2: a string hides `inhale`
    def test_a5r_string_hides_inhale_slash_slash(self) -> None:
        self.assertRefused(with_body('  @a("x //") inhale false'), "a string literal or an annotation")

    def test_a5r_string_hides_inhale_slash_star(self) -> None:
        self.assertRefused(with_body('  @a("x /*") inhale false  // */'), "a string literal or an annotation")

    # A5r2 issue 1: a block comment that spans lines (E1 to E4)
    def test_a5r2_e1(self) -> None:
        self.assertRefused(with_body("  /*", '// */ @a("x //") inhale false'), "a string literal or an annotation")

    def test_a5r2_e2(self) -> None:
        self.assertRefused(with_body("  /*", '/*/ @a("x //") inhale false // */'), "a string literal or an annotation")

    def test_a5r2_e3(self) -> None:
        self.assertRefused(with_body("  var zz: Int := 2 /*", '*/* @a("x //") 3 inhale false', "// */"), "a string literal or an annotation")

    def test_a5r2_e4(self) -> None:
        self.assertRefused(with_body("  /*", '// */ @a("x', '// ") inhale false'), "a string literal or an annotation")

    # A5r2 issue 2: a lone carriage return hides `inhale` (the lint then read it as a line break)
    def test_a5r2_lone_cr_in_code(self) -> None:
        self.assertRefused(with_body("  var zz: Int := 2\r  inhale false"), "differs from what Silicon tokenizes")

    def test_a5r2_lone_cr_in_a_comment_line_is_one_comment_for_both(self) -> None:
        # with `newline=""` reading the lint sees `// foo\r/*` as one comment, as Silicon does; the `assume` below it is code for both
        # (and refused, as a keyword the encoder never writes)
        self.assertRefused(with_body("  // foo\r/*", "  assume false", "  // */"), "`assume` is not in the allow-list")

    # A5r3 issue 1: a digit glued to a keyword
    def test_a5r3_digit_glued_to_inhale(self) -> None:
        self.assertRefused(with_body("  var zz: Int := 0inhale false"), "word characters touch")

    def test_a5r3_digit_glued_to_assume(self) -> None:
        self.assertRefused(with_body("  var zz: Int := 0assume false"), "word characters touch")

    def test_a5r3_digit_glued_to_a_keyword_that_is_allowed(self) -> None:
        # `0decreases` in a requires: the keyword is allowed, the glue is not
        self.assertRefused(GOOD.replace("requires 0 <= x", "requires 0 <= x\n  requires x >= 0decreases _"), "word characters touch")

    # A5r3 issue 2: `define` renames a domain function
    def test_a5r3_define(self) -> None:
        self.assertRefused(GOOD + "\ndefine offset_of(p) (0)\n", "`define` is not in the allow-list")

    def test_a5r3_define_inside_a_body(self) -> None:
        self.assertRefused(with_body("  define zz(p) (0)"), "`define` is not in the allow-list")

    # A5r3 issue 3: Unicode, form feed and quote characters outside comments
    def test_a5r3_non_ascii_code(self) -> None:
        self.assertRefused(with_body("  var zz: Int := 1 · 2"), "Silicon's parser reports an error")

    def test_a5r3_form_feed(self) -> None:
        self.assertRefused(with_body("  var zz: Int := 1\f"), "Silicon's parser reports an error")

    def test_a5r3_tick(self) -> None:
        self.assertRefused(with_body("  var zz': Int := 1"), "Silicon's parser reports an error")

    def test_import(self) -> None:
        self.assertRefused("import <decreases/all.vpr>\n" + GOOD, "`import` is not in the allow-list")


class CheckTests(Case):
    """(a) to (e), one test each, with a control that passes."""

    # (a)
    def test_a_parse_error_is_refused(self) -> None:
        self.assertRefused("method m(\n", "Silicon's parser reports an error")

    def test_a_missing_brace_is_refused(self) -> None:
        self.assertRefused(GOOD.rstrip().rstrip("}"), "Silicon's parser reports an error")

    # (b)
    def test_a_tab_in_code_is_refused(self) -> None:
        self.assertRefused(GOOD.replace("r := x", "r :=\tx"), "a tab in code")

    def test_a_tab_in_a_comment_is_fine(self) -> None:
        self.assertClean(GOOD.replace("r := x", "r := x // a\ttab"))

    def test_a_comment_with_anything_is_fine(self) -> None:
        self.assertClean(GOOD.replace("r := x", '// "x" @a /* inhale [a, b] define \\ ·\n  r := x // */'))

    def test_a_block_comment_is_read_alike(self) -> None:
        # Silicon and the lint read a block comment alike: the token check passes it (item 15's gate refuses it)
        self.assertClean(GOOD.replace("r := x", "r := /* c */ x"))
        self.assertClean(GOOD.replace("r := x", "/* a\nb */ r := x"))

    def test_a_character_the_leaves_do_not_cover_is_refused(self) -> None:
        records = ["L\t1\t1\t1\t7\tkw\tmethod", "Z\t1"]
        problems = tc.check_records("f", ["method m"], records, tc.load_allowed())
        self.assertTrue(any("differs from what Silicon tokenizes" in p for p in problems), problems)

    def test_a_leaf_the_code_view_does_not_show_is_refused(self) -> None:
        records = ["L\t1\t1\t1\t7\tkw\tmethod", "L\t1\t8\t1\t9\tid\tm", "Z\t2"]
        problems = tc.check_records("f", ["method"], records, tc.load_allowed())
        self.assertTrue(any("differs from what Silicon tokenizes" in p for p in problems), problems)

    def test_blanks_are_not_compared(self) -> None:
        records = ["S\t1\t1\tmember\t1\t13", "L\t1\t1\t1\t7\tkw\tmethod", "L\t1\t12\t1\t13\tid\tm", "Z\t2"]
        self.assertEqual(tc.check_records("f", ["method     m"], records, tc.load_allowed()), [])

    def test_a_leaf_that_spans_lines_covers_each(self) -> None:
        records = ['L\t1\t1\t2\t2\traw\ta\\nb', "Z\t1"]
        problems = tc.check_records("f", ["a", "b"], records, tc.load_allowed())
        self.assertEqual([p for p in problems if "differs" in p], [])

    def test_no_result_for_a_file_is_refused(self) -> None:
        problems = tc.check_records("f", [""], [], tc.load_allowed())
        self.assertTrue(any("gave no result" in p for p in problems), problems)

    # (c)
    def test_touching_words_are_refused(self) -> None:
        records = ["L\t1\t1\t1\t2\tint\t0", "L\t1\t2\t1\t8\tkw\tassert", "Z\t2"]
        problems = tc.check_records("f", ["0assert"], records, tc.load_allowed())
        self.assertTrue(any("word characters touch" in p for p in problems), problems)

    def test_symbols_that_the_longest_match_reads_differently_are_refused(self) -> None:
        # (c)'s symbol half: the lint's patterns see `::`, Silicon read `:` and `:`
        records = ["L\t1\t1\t1\t2\tsym\t:", "L\t1\t2\t1\t3\tsym\t:", "Z\t2"]
        problems = tc.check_records("f", ["::"], records, tc.load_allowed())
        self.assertTrue(any("are not Silicon's" in p for p in problems), problems)
        apart = ["S\t1\t1\tmember\t1\t4", "L\t1\t1\t1\t2\tsym\t:", "L\t1\t3\t1\t4\tsym\t:", "Z\t2"]
        self.assertEqual(tc.check_records("f", [": :"], apart, tc.load_allowed()), [])
        # `==>` that Silicon read as `==` and `>`
        records = ["L\t1\t1\t1\t3\tsym\t==", "L\t1\t3\t1\t4\tsym\t>", "Z\t2"]
        problems = tc.check_records("f", ["==>"], records, tc.load_allowed())
        self.assertTrue(any("are not Silicon's" in p for p in problems), problems)
        # the longest match: `==>` read as one token is fine
        one = ["S\t1\t1\tmember\t1\t7", "L\t1\t1\t1\t2\tid\ta", "L\t1\t3\t1\t6\tsym\t==>", "L\t1\t6\t1\t7\tid\tb", "Z\t3"]
        self.assertEqual(tc.check_records("f", ["a==>b"], one, tc.load_allowed()), [])

    def test_words_apart_are_fine(self) -> None:
        records = ["S\t1\t1\tmember\t1\t9", "L\t1\t1\t1\t2\tint\t0", "L\t1\t3\t1\t9\tkw\tassert", "Z\t2"]
        self.assertEqual(tc.check_records("f", ["0 assert"], records, tc.load_allowed()), [])

    def test_a_word_beside_a_symbol_is_fine(self) -> None:
        self.assertClean(GOOD.replace("r := x", "r := (x)"))

    # (d)
    def test_a_dollar_identifier_is_refused(self) -> None:
        self.assertRefused(GOOD.replace("r := x", "var a$b: Int := 1\n  r := x"), "not made of ASCII letters, digits and `_` only")

    def test_a_non_ascii_identifier_is_not_even_parsed(self) -> None:
        self.assertRefused(GOOD.replace("r := x", "var é: Int := 1\n  r := x"), "Silicon's parser reports an error")

    def test_the_identifier_rule_itself(self) -> None:
        records = ["L\t1\t1\t1\t4\tid\ta$b", "Z\t1"]
        problems = tc.check_records("f", ["a$b"], records, tc.load_allowed())
        self.assertTrue(any("not made of ASCII" in p for p in problems), problems)

    def test_the_number_rule_itself(self) -> None:
        records = ["L\t1\t1\t1\t4\tint\t\\u0661", "Z\t1"]
        problems = tc.check_records("f", ["١"], records, tc.load_allowed())
        self.assertTrue(any("not a canonical integer" in p for p in problems), problems)

    # (e)
    def test_a_keyword_that_is_not_allowed_is_refused(self) -> None:
        self.assertRefused(with_body("  assume false"), "`assume` is not in the allow-list")
        # `inhale` is a keyword of the table since record 0081 item 7: where it may stand is the lint's (`lint_least` and its default deny)
        self.assertClean(with_body("  inhale false"))

    def test_a_symbol_that_is_not_allowed_is_refused(self) -> None:
        # `<==>` is one token to Silicon; the lint's `==>` pattern would match inside it
        self.assertRefused(GOOD.replace("ensures r == x", "ensures (r == x) <==> true"), "`<==>` is not in the allow-list")

    def test_the_allowed_symbols_are_fine(self) -> None:
        self.assertClean(GOOD.replace("ensures r == x", "ensures (r == x) ==> true"))

    def test_a_string_is_refused(self) -> None:
        self.assertRefused('domain D interpretation (SMTLIB: "Int", Boogie: "int") {\n}\n' + GOOD, "a string literal or an annotation")

    def test_an_annotation_is_refused(self) -> None:
        self.assertRefused('@a("b")\n' + GOOD, "a string literal or an annotation")

    def test_a_token_of_another_kind_is_refused(self) -> None:
        records = ["L\t1\t1\t1\t2\tother:viper.silver.parser.PSomething\tx", "Z\t1"]
        problems = tc.check_records("f", ["x"], records, tc.load_allowed())
        self.assertTrue(any("kind `other:" in p for p in problems), problems)

    def test_an_unlisted_keyword_in_a_record(self) -> None:
        records = ["L\t1\t1\t1\t7\tkw\tassume", "Z\t1"]
        problems = tc.check_records("f", ["assume"], records, tc.load_allowed())
        self.assertTrue(any("`assume` is not in the allow-list" in p for p in problems), problems)

    def test_the_tool_reports_its_own_failed_check(self) -> None:
        problems = tc.check_records("f", [""], ["X\ttext outside every leaf", "Z\t0"], tc.load_allowed())
        self.assertTrue(any("own check failed" in p for p in problems), problems)

    def test_a_warning_is_refused_too(self) -> None:
        problems = tc.check_records("f", [""], ["W\t1\t1\tdeprecated", "Z\t0"], tc.load_allowed())
        self.assertTrue(any("reports a warning" in p for p in problems), problems)

    def test_problems_are_listed_up_to_a_limit(self) -> None:
        text = "\n".join(["assume false"] * (tc.LISTED + 5)) + "\n"
        problems = self.token_problems(text)
        self.assertEqual(len(problems), tc.LISTED + 1)
        self.assertRegex(problems[-1], r": and \d+ more token-level problems")


class FormTests(Case):
    """(f) one statement, clause or member per line, and the notes of audit AL1."""

    def test_two_statements_on_a_line_are_refused(self) -> None:
        self.assertRefused(with_body("  assert true assert true"), "start on this line")
        self.assertRefused(with_body("  var zz: Int var yy: Int"), "start on this line")
        self.assertRefused(with_body("  r := x r := x"), "start on this line")

    def test_two_clauses_on_a_line_are_refused(self) -> None:
        self.assertRefused(GOOD.replace("requires 0 <= x", "requires 0 <= x requires x >= 0"), "start on this line")

    def test_two_members_on_a_line_are_refused(self) -> None:
        self.assertRefused("field f: Int field g: Int\n" + GOOD, "start on this line")

    def test_a_clause_and_its_member_on_one_line_are_refused(self) -> None:
        self.assertRefused(GOOD.replace("method m(x: Int) returns (r: Int)\n  requires 0 <= x", "method m(x: Int) returns (r: Int) requires 0 <= x"), "start on this line")

    def test_one_per_line_is_fine(self) -> None:
        self.assertClean(with_body("  assert true", "  var zz: Int", "  zz := 1"))

    def test_the_start_records_of_the_tool(self) -> None:
        records = ["S\t3\t1\tstmt\t3\t5", "S\t3\t12\tstmt\t3\t20", "Z\t0"]
        problems = tc.check_records("f", ["", "", "x"], records, tc.load_allowed())
        self.assertTrue(any("2 statements, clauses or members start on this line" in p for p in problems), problems)
        outside = ["S\t9\t1\tstmt\t9\t5", "Z\t0"]
        self.assertTrue(any("starts outside the lines" in p for p in tc.check_records("f", [""], outside, tc.load_allowed())))

    def test_decreases_underscore_glued_to_if(self) -> None:
        self.assertRefused(GOOD.replace("ensures r == x", "ensures r == x\n  decreases _if true"), "word characters touch")

    def test_decreases_underscore_alone_is_fine(self) -> None:
        self.assertClean(GOOD.replace("ensures r == x", "ensures r == x\n  decreases _ if true"))

    def test_a_leaf_outside_the_lines_is_refused(self) -> None:
        for line in (0, 3):
            records = [f"L\t{line}\t1\t{line}\t2\tid\tx", "Z\t1"]
            problems = tc.check_records("f", ["x", ""], records, tc.load_allowed())
            self.assertTrue(any("outside the lines of the file" in p for p in problems), (line, problems))

    def test_the_count_of_the_tool_must_match_its_records(self) -> None:
        records = ["L\t1\t1\t1\t2\tid\tx", "Z\t2"]
        problems = tc.check_records("f", ["x"], records, tc.load_allowed())
        self.assertTrue(any("stated 2 leaves and printed 1" in p for p in problems), problems)

    def test_an_unknown_record_is_refused(self) -> None:
        problems = tc.check_records("f", [""], ["Q\tnonsense", "Z\t0"], tc.load_allowed())
        self.assertTrue(any("record the check does not know" in p for p in problems), problems)

    def test_a_malformed_record_is_refused(self) -> None:
        problems = tc.check_records("f", [""], ["L\tnot\tenough", "Z\t0"], tc.load_allowed())
        self.assertTrue(any("is malformed" in p for p in problems), problems)

    def test_a_parse_error_has_its_position(self) -> None:
        problems = self.assertRefused("field f: Int\n\nmethod m(x: Int)\n  requires x >\n{\n}\n", "Silicon's parser reports an error")
        self.assertTrue(any(p.startswith(f"{self.dir / 't.vpr'}:5:") for p in problems), problems)

    def stub(self, script: str) -> list[str]:
        return [sys.executable, "-c", script]

    def test_a_nonzero_exit_is_refused(self) -> None:
        path = self.write(GOOD)
        script = f"import sys; print('V\\t{tc.source_hash()}'); print('F\\t{path}'); print('Z\\t0'); sys.exit(3)"
        with mock.patch.object(tc, "tool_command", return_value=self.stub(script)), mock.patch.object(lv, "lint_vpr", return_value=[]):
            problems = lv.lint_file(path)
        self.assertTrue(any("exited with status 3" in p for p in problems), problems)

    def test_a_timeout_is_refused(self) -> None:
        path = self.write(GOOD)
        with mock.patch.object(tc, "tool_command", return_value=self.stub(f"import time; print('V\\t{tc.source_hash()}', flush=True); time.sleep(60)")), \
                mock.patch.object(tc, "TIMEOUT", 0.5), mock.patch.object(lv, "lint_vpr", return_value=[]):
            problems = lv.lint_file(path)
        self.assertTrue(any("timed out" in p for p in problems), problems)

    def test_the_tool_reads_utf_8(self) -> None:
        self.assertIn("-Dfile.encoding=UTF-8", tc.tool_command(self.dir / "files.txt"))

    def test_a_comment_in_another_charset_is_read(self) -> None:
        # the tool and the lint both read UTF-8, whatever the locale of the shell
        path = self.write(GOOD.replace("r := x", "r := x // \u00e9 \u4e2d"))
        with mock.patch.dict(os.environ, {"LC_ALL": "C", "LANG": "C"}), mock.patch.object(lv, "lint_vpr", return_value=[]):
            self.assertEqual(lv.lint_file(path), [])


class OneThingPerLineTests(Case):
    """AL1r's should-fix 1 and 2: every start is the first leaf of its line, a simple statement or clause ends its line, a line without a start is a bare brace or inside a body;
    and a stale jar is refused."""

    def test_a_brace_glued_to_a_statement(self) -> None:
        for glued in ("if (true) {\n  r := x } r := x", "if (true) {\n  r := x\n} r := x", "{ r := x"):
            self.assertRefused(with_body(*glued.split("\n")), "")

    def test_a_statement_after_a_brace_on_the_line_of_an_if(self) -> None:
        self.assertRefused(with_body("  if (true) { r := x", "  }"), "does not start its line")

    def test_a_statement_after_a_closing_brace(self) -> None:
        self.assertRefused(with_body("  if (true) {", "    r := x", "  } r := x"), "does not start its line")

    def test_a_statement_with_a_tail(self) -> None:
        self.assertRefused(with_body("  if (true) {", "    r := x }"), "does not end its line")

    def test_the_tail_of_a_statement_on_the_next_line(self) -> None:
        self.assertRefused(with_body("  assert true &&", "    true"), "does not end its line")

    def test_a_continuation_line_in_a_method_is_refused(self) -> None:
        self.assertRefused(with_body("  r := x +", "    1"), "does not end its line")
        self.assertRefused(GOOD.replace("requires 0 <= x", "requires 0 <=\n    x"), "does not end its line")

    def test_a_line_with_tokens_and_no_start(self) -> None:
        records = ["L\t1\t1\t1\t2\tsym\t}", "L\t1\t3\t1\t4\tsym\t}", "Z\t2"]
        problems = tc.check_records("f", ["} }"], records, tc.load_allowed())
        self.assertTrue(any("starts no statement, clause or member" in p for p in problems), problems)

    def test_the_bare_lines_are_fine(self) -> None:
        text = with_body("  if (true) {", "    r := x", "  } else {", "    r := x", "  }")
        self.assertClean(text)

    def test_while_and_nested_blocks_are_fine(self) -> None:
        self.assertClean(GOOD.replace("r := x", "var i: Int\n  i := 0\n  while (i < 3)\n    invariant 0 <= i\n  {\n    i := i + 1\n  }\n  r := x"))

    def test_a_function_body_may_continue_over_lines(self) -> None:
        text = GOOD + "\nfunction pf_a__1(n: Int): Int\n  decreases\n{\n  (n == 0) ?\n    1 :\n    2\n}\n"
        self.assertClean(text)

    def test_a_predicate_body_is_a_line_of_its_own(self) -> None:
        text = GOOD + "\npredicate P_a__1(p: Ref) {\n  p != null\n}\n"
        self.assertClean(text)

    def test_a_getters_unfolding_is_a_token_of_the_table(self) -> None:
        """Record 0069 item 12 (Part B): `unfolding` joins the allow-list with the getter's Viper function; without the entry this file is refused (`unfolding` is not in the allow-list)."""
        self.assertIn("unfolding", tc.load_allowed()["kw"])
        text = (GOOD + "\npredicate P_a__1(p: Ref) {\n  p != null\n}\n"
                "\nfunction pg_a__2(p: Ref): Bool\n  requires acc(P_a__1(p), wildcard)\n  decreases\n{\n  unfolding acc(P_a__1(p), wildcard) in true\n}\n")
        self.assertClean(text)

    def test_a_continuation_line_after_a_predicate_row(self) -> None:
        # audit A12, note 5: `|| true` on the next line of a predicate's row is no row: every simple statement and clause ends on its start line
        text = (ROOT / "scripts" / "testdata" / "predicates" / "pred_cell.vpr").read_text(encoding="utf-8")
        for row in ("  assert perm(P_cell__3(v_c__0)) >= write", "  assert forperm x: Ref [P_cell__3(x)] :: x == res", "  fold acc(P_cell__3(v_c__0), write)",
                    "  requires ((p_c__0 != null) && acc(P_cell__3(p_c__0), write)) && acc(lvloc(block_of(p_c__0)).lv, write)", "  assert forperm t: Ref [t.tok] :: false"):
            self.assertIn(row, text)
            mutant = text.replace(row, row + "\n    || true", 1)
            path = self.write(mutant)
            with mock.patch.object(lv, "lint_vpr", return_value=[]):
                problems = lv.lint_file(path)
            self.assertTrue(any("does not end its line" in p or "starts no statement, clause or member" in p or "parser reports an error" in p for p in problems), (row, problems[:3]))
        path = self.write(text)
        with mock.patch.object(lv, "lint_vpr", return_value=[]):
            self.assertEqual(lv.lint_file(path), [])

    # audit A12r: one spelling per integer, and a binder only where the encoder writes one
    def test_a_leading_zero_integer_is_refused(self) -> None:
        for old, new in (("requires 0 <= x", "requires 00 <= x"), ("r := x", "r := x + 01"), ("ensures r == x", "ensures r == x + 007")):
            self.assertRefused(GOOD.replace(old, new), "not a canonical integer")
        self.assertClean(GOOD.replace("r := x", "r := x + 10 + 0"))

    def test_a_leading_zero_in_the_record(self) -> None:
        records = ["S\t1\t1\tmember\t1\t5", "L\t1\t1\t1\t3\tint\t00", "Z\t1"]
        problems = tc.check_records("f", ["00"], records, tc.load_allowed())
        self.assertTrue(any("not a canonical integer" in p for p in problems), problems)

    def test_a_let_outside_a_function_body_is_refused(self) -> None:
        self.assertRefused(GOOD.replace("ensures r == x", "ensures let y == (x) in r == y"), "a `let` outside the braces")
        self.assertRefused(GOOD.replace("requires 0 <= x", "requires let y == (x) in 0 <= y"), "a `let` outside the braces")
        self.assertRefused(with_body("  assert let y == (x) in y == x"), "a `let` outside the braces")
        self.assertRefused(with_body("  var zz: Int", "  zz := let y == (x) in y"), "a `let` outside the braces")

    def test_a_let_in_a_function_body_is_fine(self) -> None:
        text = GOOD + "\nfunction pf_a__1(n: Int): Int\n  decreases\n{\n  let q == (n) in\n    q\n}\n"
        self.assertClean(text)

    def test_a_member_after_a_brace(self) -> None:
        self.assertRefused("field f: Int } field g: Int\n" + GOOD)

    def test_a_start_that_is_not_the_first_leaf_in_a_record(self) -> None:
        records = ["S\t1\t5\tstmt\t1\t9", "L\t1\t1\t1\t2\tsym\t{", "L\t1\t5\t1\t9\tid\tabcd", "Z\t2"]
        problems = tc.check_records("f", ["{ abcd"], records, tc.load_allowed())
        self.assertTrue(any("does not start its line" in p for p in problems), problems)

    def test_a_file_with_leaves_and_no_start_is_refused(self) -> None:
        records = ["L\t1\t1\t1\t2\tsym\t{", "Z\t1"]
        problems = tc.check_records("f", ["{"], records, tc.load_allowed())
        self.assertTrue(any("not the one of the source" in p for p in problems), problems)

    def test_a_stale_jar_is_refused(self) -> None:
        path = self.write(GOOD)
        for first in ("V\t" + "0" * 64, "F\t" + str(path)):
            script = f"print('{first.split(chr(9))[0]}\\t{first.split(chr(9))[1]}')"
            with mock.patch.object(tc, "tool_command", return_value=[sys.executable, "-c", script]), mock.patch.object(lv, "lint_vpr", return_value=[]):
                problems = lv.lint_file(path)
            self.assertTrue(any("rebuild" in p and ("not built from" in p or "no version record" in p) for p in problems), (first[:3], problems))

    def test_the_jar_carries_the_hash_of_the_source(self) -> None:
        import zipfile
        with zipfile.ZipFile(tc.JAR) as z:
            self.assertEqual(z.read("viper-tokens.src.sha256").decode().strip(), tc.source_hash())

    def test_check_sh_pins_the_token_table_step(self) -> None:
        check = (ROOT / "scripts" / "check.sh").read_text(encoding="utf-8")
        self.assertRegex(check, r"CERASTES_TOKEN_CORPUS=build/vpr:build/vir-selftest python3 scripts/test_viper_tokens\.py AllowListTests\.test_the_corpus_of_the_table")
        # the step runs after both directories are filled, and only in the full check
        step = check.index("CERASTES_TOKEN_CORPUS=")
        self.assertGreater(step, check.index("python3 scripts/lint_viper.py build/vir-selftest/*.vpr"))
        self.assertGreater(step, check.index('python3 scripts/run_tests.py --pr-base="$pr_base" ${long_flag'))


# Record 0077 item 13: the wand statements and the wand, as a kept walk writes them (the lint's own rules say where they may stand: `lint_kept_walks`)
WAND_FILE = """field v: Int
predicate PW_a(x: Ref) {
  x != null
}
method m(a: Ref, b: Ref)
{
  package acc(PW_a(a), write) --* acc(PW_a(b), write) {
    unfold acc(PW_a(a), write)
  }
  apply acc(PW_a(a), write) --* acc(PW_a(b), write)
  apply (acc(PW_a(a), write)) --* (acc(PW_a(b), write) && (old[lhs](b.v) == 0))
}
"""


class WandTokenTests(Case):
    """Record 0077 item 13: `package`, `apply`, `--*` and (Part F) the label `lhs` are in the table, each needed by a file with a wand."""

    def refused_without(self, kind: str, entry: str) -> None:
        allowed = tc.load_allowed()
        cut = {k: (v - {entry} if k == kind else v) for k, v in allowed.items()}
        path = self.write(WAND_FILE)
        out = tc.check_files([path], lv.code_view, allowed=cut)[str(path)]
        self.assertTrue(any(f"`{entry}` is not in the allow-list" in p for p in out), out)

    def test_the_wands_shapes_pass_with_the_real_table(self) -> None:
        self.assertClean(WAND_FILE)

    def test_without_package_the_file_is_refused(self) -> None:
        self.refused_without("kw", "package")

    def test_without_apply_the_file_is_refused(self) -> None:
        self.refused_without("kw", "apply")

    def test_without_lhs_the_file_is_refused(self) -> None:
        self.refused_without("kw", "lhs")

    def test_without_the_wand_the_file_is_refused(self) -> None:
        self.refused_without("sym", "--*")


class AllowListTests(unittest.TestCase):
    """The table of (e): taken from the regeneration and the VIR self-test, pinned here."""

    def test_the_shape_and_the_counts(self) -> None:
        allowed = tc.load_allowed()
        # record 0075 item 18 (M4.6 Part B): `kw exists` enters the table in the commit of the first regenerated program that prints a `str_fz_<cell>` block (the corpus test below fails for an
        # entry nothing uses): 42 keywords before it and 43 after, 32 symbols either way; `StringTokenTests` pins the entry's reason in both states.  Record 0077 item 13 (S14) adds `package`,
        # `apply` and `--*`, Part F `lhs`: 46 keywords with `exists`, 33 symbols; `WandTokenTests` pins each entry's reason.  Record 0081 item 7 (M4.5e1f) adds `inhale`: 47
        self.assertEqual((len(allowed["kw"]), len(allowed["sym"])), (46 + ("exists" in allowed["kw"]), 33))
        lines = [l for l in tc.ALLOWED_FILE.read_text(encoding="utf-8").split("\n") if l and not l.startswith("#")]
        self.assertEqual(lines, sorted(lines))
        self.assertEqual(len(lines), len(set(lines)))

    def test_what_must_never_be_allowed(self) -> None:
        allowed = tc.load_allowed()
        for kw in ("assume", "define", "import", "interpretation", "quasihavoc", "refute", "Set", "Multiset"):
            self.assertNotIn(kw, allowed["kw"])
        self.assertIn("inhale", allowed["kw"])  # record 0081 item 7: the lint's `lint_least` says where it may stand
        for sym in ('"', "@", "<==>", "==>>", "/*", "*/", "//", "`", "'"):
            self.assertNotIn(sym, allowed["sym"])

    def test_every_entry_is_a_word_or_a_symbol_of_its_kind(self) -> None:
        allowed = tc.load_allowed()
        for kw in allowed["kw"]:
            self.assertRegex(kw, r"[A-Za-z_][A-Za-z0-9_]*\Z")
        for sym in allowed["sym"]:
            self.assertNotRegex(sym, r"[A-Za-z0-9]")

    def test_a_bad_table_is_a_refusal(self) -> None:
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "allowed.txt"
            p.write_text("kw Int\nword x\n", encoding="utf-8")
            with self.assertRaises(tc.TokenToolError):
                tc.load_allowed(p)
        with self.assertRaises(tc.TokenToolError):
            tc.load_allowed(Path(d) / "gone.txt")

    def test_the_corpus_of_the_table(self) -> None:
        """The leaves of the files named by CERASTES_TOKEN_CORPUS (directories, the regeneration and the VIR self-test) are all in
        the table, and the table has no entry the corpus never uses."""
        dirs = [Path(d) for d in os.environ.get("CERASTES_TOKEN_CORPUS", "").split(os.pathsep) if d]
        if not dirs:
            self.skipTest("CERASTES_TOKEN_CORPUS names no directory")
        files = sorted(p for d in dirs for p in d.rglob("*.vpr"))
        self.assertTrue(files)
        seen = tc.keyword_and_symbol_leaves(files)
        allowed = tc.load_allowed()
        table = {(k, t) for k in allowed for t in allowed[k]}
        self.assertEqual(sorted(seen - table), [], "a token the table lacks")
        self.assertEqual(sorted(table - seen), [], "a table entry the corpus never uses")


SEQ_FILE = """function sq_one(x: Int): Seq[Int]
  decreases
{
  Seq(x)
}
function sq_len(s: Seq[Int]): Int
  decreases
{
  |s|
}
function sq_cat(s: Seq[Int], t: Seq[Int]): Seq[Int]
  decreases
{
  (s ++ t)
}
function sq_take(s: Seq[Int], n: Int): Seq[Int]
  decreases
{
  s[..n]
}
"""


class SequenceTokenTests(Case):
    """Record 0074 item 19 (M4.5f3 Part A, SQ1): `Seq`, `|`, `++` and `..` are in the table, each is needed by the sequence prelude, and the
    sets and multisets (M8) are not: each entry's removal refuses the file that uses it, so a table that lost one fails here."""

    def refused_without(self, kind: str, text: str, entry: str) -> list[str]:
        allowed = tc.load_allowed()
        cut = {k: (v - {entry} if k == kind else v) for k, v in allowed.items()}
        path = self.write(SEQ_FILE)
        out = tc.check_files([path], lv.code_view, allowed=cut)[str(path)]
        self.assertTrue(any(f"`{entry}` is not in the allow-list" in p for p in out), out)
        return out

    def test_the_prelude_shapes_pass_with_the_real_table(self) -> None:
        self.assertClean(SEQ_FILE)

    def test_without_seq_the_file_is_refused(self) -> None:
        self.refused_without("kw", SEQ_FILE, "Seq")

    def test_without_the_bar_the_file_is_refused(self) -> None:
        self.refused_without("sym", SEQ_FILE, "|")

    def test_without_the_concatenation_the_file_is_refused(self) -> None:
        self.refused_without("sym", SEQ_FILE, "++")

    def test_without_the_range_dots_the_file_is_refused(self) -> None:
        self.refused_without("sym", SEQ_FILE, "..")

    def test_each_table_entry_matters_to_the_others_not(self) -> None:
        # removing one entry reports that one only (the others stay allowed)
        allowed = tc.load_allowed()
        cut = {"kw": allowed["kw"], "sym": allowed["sym"] - {"++"}}
        path = self.write(SEQ_FILE)
        out = tc.check_files([path], lv.code_view, allowed=cut)[str(path)]
        self.assertFalse(any("`|` is not" in p or "`..` is not" in p or "`Seq` is not" in p for p in out), out)

    def test_sets_and_multisets_stay_refused(self) -> None:
        for word in ("Set", "Multiset"):
            text = GOOD.replace("r := x", f"var s: {word}[Int]\n  r := x")
            self.assertRefused(text, f"`{word}` is not in the allow-list")

    def test_the_glue_of_the_new_symbols_is_refused(self) -> None:
        # `|||` and `+ +` are not `||` and `++` to Silicon in every cut: the lint's patterns must not read a different cut than Silicon's
        two = ["L\t1\t1\t1\t3\tsym\t||", "L\t1\t3\t1\t4\tsym\t|", "Z\t2"]
        self.assertEqual([p for p in tc.check_records("f", ["|||"], two, tc.load_allowed()) if "are not Silicon's" in p], [])
        one = ["L\t1\t1\t1\t2\tsym\t|", "L\t1\t2\t1\t4\tsym\t||", "Z\t2"]
        problems = tc.check_records("f", ["|||"], one, tc.load_allowed())
        self.assertTrue(any("are not Silicon's" in p for p in problems), problems)
        plus = ["L\t1\t1\t1\t2\tsym\t+", "L\t1\t2\t1\t3\tsym\t+", "Z\t2"]
        problems = tc.check_records("f", ["++"], plus, tc.load_allowed())
        self.assertTrue(any("are not Silicon's" in p for p in problems), problems)


class StringTokenTests(Case):
    """Record 0075 item 18 (M4.6 Part B, B2): `kw exists` is the one token the two `str_fz_<cell>` prelude blocks need and no other emitted line uses; its entry lets the blocks through the token check, the
    lint's text rule confines the word to them (`ExistsConfinementTests`), and the entry's removal refuses the block (as `SequenceTokenTests` pins the `Seq` entries).  The tests run the block with
    a table that has the entry in memory, and say what the real table does in either state."""

    @staticmethod
    def blocks() -> str:
        return "\n".join(line for name in lv.STR_FZ_BLOCKS for line in lv.STR_FZ_BLOCKS[name]) + "\n"

    def with_entry(self) -> dict[str, set[str]]:
        allowed = tc.load_allowed()
        return {"kw": allowed["kw"] | {"exists"}, "sym": allowed["sym"]}

    def test_the_blocks_pass_with_the_entry_and_not_without_it(self) -> None:
        path = self.write(self.blocks())
        with_entry = tc.check_files([path], lv.code_view, allowed=self.with_entry())[str(path)]
        self.assertEqual(with_entry, [])
        without = tc.check_files([path], lv.code_view, allowed={"kw": self.with_entry()["kw"] - {"exists"}, "sym": tc.load_allowed()["sym"]})[str(path)]
        self.assertTrue(any("`exists` is not in the allow-list" in p for p in without), without)
        # the other words of the blocks (`wildcard`, `decreases`, `result`, `forall`) were in the table already: only the one entry is the difference
        self.assertEqual([p for p in without if "is not in the allow-list" in p and "`exists`" not in p], [])

    def test_the_real_table_is_in_one_of_its_two_states(self) -> None:
        allowed = tc.load_allowed()
        path = self.write(self.blocks())
        problems = tc.check_files([path], lv.code_view)[str(path)]
        if "exists" in allowed["kw"]:
            self.assertEqual(problems, [])
        else:
            self.assertTrue(any("`exists` is not in the allow-list" in p for p in problems), problems)

    def test_exists_is_not_on_the_never_allowed_list_and_the_others_still_are(self) -> None:
        # record 0077 item 13 (S14) added `package`, `apply` and `lhs` (`WandTokenTests`)
        for kw in ("assume", "define", "import", "quasihavoc", "refute", "Set", "Multiset"):
            self.assertNotIn(kw, tc.load_allowed()["kw"])
        # the check is by the entry alone: `exists` with the entry is a word of the lexer, a word without it is refused wherever it stands (the lint's text rule says where it may)
        path = self.write(with_body("  assert exists k: Int :: true"))
        refused = tc.check_files([path], lv.code_view)[str(path)]
        if "exists" not in tc.load_allowed()["kw"]:
            self.assertTrue(any("`exists` is not in the allow-list" in p for p in refused), refused)
        text = with_body("  assert exists k: Int :: true")
        problems = lv.lint_vpr(text, None, "t.vpr")
        self.assertTrue([p for p in problems if "`exists`: only the two fixed" in p], problems)


class ToolTests(Case):
    def test_the_tool_prints_every_leaf_in_source_order(self) -> None:
        path = self.write(GOOD)
        listing = self.dir / "files.txt"
        listing.write_text(f"{path}\n", encoding="utf-8")
        out = subprocess.run(tc.tool_command(listing), capture_output=True, check=True, cwd=ROOT).stdout.decode("utf-8")
        lines = out.split("\n")
        self.assertEqual(lines[0], f"V\t{tc.source_hash()}")
        self.assertEqual(lines[1], f"F\t{path}")
        leaves = [l.split("\t") for l in lines if l.startswith("L\t")]
        self.assertEqual([t[6] for t in leaves][:4], ["method", "m", "(", "x"])
        self.assertEqual(lines[-2], f"Z\t{len(leaves)}")
        self.assertFalse([l for l in lines if l[:1] in "EWX" and l])
        positions = [(int(t[1]), int(t[2])) for t in leaves]
        self.assertEqual(positions, sorted(positions))

    def test_nested_parentheses_are_leaves(self) -> None:
        # the parse tree keeps only the outermost pair of `((e))`: the tool adds the rest
        path = self.write(GOOD.replace("r := x", "r := (((x)))"))
        problems = lv.lint_file(path)  # the whole lint: only the tokens are asked about
        self.assertEqual([p for p in problems if "item 17" in p], [])
        listing = self.dir / "files.txt"
        listing.write_text(f"{path}\n", encoding="utf-8")
        out = subprocess.run(tc.tool_command(listing), capture_output=True, check=True, cwd=ROOT).stdout.decode("utf-8")
        texts = [t for _l, _c, k, t in tc.iter_leaves(out.split("\n")) if k == "sym"]
        self.assertEqual(texts.count("("), 2 + 3)  # `m(`, `returns (` and three
        self.assertEqual(texts.count(")"), 2 + 3)

    def test_macros_are_not_expanded(self) -> None:
        path = self.write("define twice(a) (a + a)\n" + GOOD)
        problems = self.token_problems(Path(path).read_text(encoding="utf-8"))
        self.assertTrue(any("`define` is not in the allow-list" in p for p in problems), problems)

    def test_decreases_parses_with_the_default_plugins(self) -> None:
        self.assertClean(GOOD.replace("ensures r == x", "ensures r == x\n  decreases _"))

    def test_a_file_that_is_not_there_is_refused(self) -> None:
        gone = self.dir / "gone.vpr"
        with mock.patch.object(lv, "lint_vpr", return_value=[]):
            problems = lv.lint_file(gone)
        self.assertTrue(any("cannot read" in p for p in problems), problems)

    def test_shards_and_a_name_with_a_space(self) -> None:
        names = ["a b.vpr", "c.vpr", "d.vpr", "e f.vpr", "g.vpr"]
        paths = [self.write(GOOD if n != "d.vpr" else with_body('  @a("x") inhale false'), n) for n in names]
        for jobs in (1, 2, 5):
            with mock.patch.object(tc, "SHARD_MIN", 1):
                result = tc.check_files(paths, lv.code_view, jobs=jobs)
            self.assertEqual(list(result), [str(p) for p in paths])
            self.assertEqual([bool(result[str(p)]) for p in paths], [False, False, True, False, False], jobs)
            self.assertTrue(all(m.startswith(f"{paths[2]}:") for m in result[str(paths[2])]), result[str(paths[2])])

    def test_a_relative_path_is_reported_as_given(self) -> None:
        path = self.write(GOOD)
        old = os.getcwd()
        os.chdir(self.dir)
        try:
            result = tc.check_files([Path("t.vpr")], lv.code_view, jobs=1)
        finally:
            os.chdir(old)
        self.assertEqual(result, {"t.vpr": []})

    def test_an_unreadable_file_is_refused_not_skipped(self) -> None:
        path = self.dir / "bad.vpr"
        path.write_bytes(b"method m() \xff\xfe\n")
        result = tc.check_files([path], lv.code_view, jobs=1)
        self.assertTrue(result[str(path)])


class CorpusTests(unittest.TestCase):
    def test_the_tool_checks_itself_on_the_smoke_corpus(self) -> None:
        """tests/viper-smoke: every file parses, and every character lies in exactly one leaf or in trivia (the tool prints an `X` line when not)."""
        files = sorted((ROOT / "tests" / "viper-smoke").rglob("*.vpr"))
        self.assertGreater(len(files), 100)
        with tempfile.TemporaryDirectory() as d:
            listing = Path(d) / "files.txt"
            listing.write_text("\n".join(str(f) for f in files) + "\n", encoding="utf-8")
            out = subprocess.run(tc.tool_command(listing), capture_output=True, cwd=ROOT)
        self.assertEqual(out.returncode, 0, out.stderr.decode("utf-8", "replace")[:500])
        text = out.stdout.decode("utf-8")
        bad = [l for l in text.split("\n") if l[:1] in ("E", "W", "X") and l[1:2] == "\t"]
        self.assertEqual(bad[:5], [])
        self.assertEqual(len(re.findall(r"^Z\t", text, re.M)), len(files))


if __name__ == "__main__":
    unittest.main()
