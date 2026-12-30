#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for scripts/mutate.py.

The lexer and the mutant generator are checked against exact expected ids; every
rule of the generator has a twin that must not be mutated (a comment, a string,
a macro body, a declaration, `->`, `<<`, a hex literal, a check).  The run is
checked against a fake `cerastes verify` (a small script that exits with the
status a rule table gives for the mutant's text), so that killed, surviving,
stillborn and failing mutants, the equivalence list, per-mode outcomes and the
exit statuses are all exercised without the real driver.
"""

import concurrent.futures
import contextlib
import hashlib
import io
import json
import os
import re
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import mutate as mu  # noqa: E402
import run_tests as rt  # noqa: E402

SAMPLE = """\
#include <cerastes.h>
#define X(a) a < 3
int f(int x, int y) CERASTES_REQUIRES(x > 0 && y >= 1) CERASTES_ENSURES(r, r <= 100)
{
  int i = 0; // comment x < 5
  CERASTES_INVARIANT(i <= x && 0 <= i)
  while (i < x) { i++; }
  y = y + 10u;
  if (x == 3 || y != 4) return 1;
  CERASTES_CHECK(y > 0);
  return i << 2;
}
"""


def ids(src, path="t.c", op=None):
    return [m.id for m in mu.mutants_of(src, path) if op is None or m.op == op]


def body(statements, decl="int f(int x, int y)"):
    return f"{decl}\n{{\n{statements}\n}}\n"


class LexTests(unittest.TestCase):
    def texts(self, src):
        return [t.text for t in mu.lex(src)]

    def test_comments_strings_and_preprocessor_lines_produce_no_tokens(self):
        src = ('#include <x.h>\n#define M(a) \\\n   a < 3\nint x; // y < 2\n'
               '/* z */ char *s = "a < b"; char c = \'<\';\n')
        self.assertEqual(self.texts(src), ["int", "x", ";", "char", "*", "s", "=", '"a < b"', ";",
                                           "char", "c", "=", "'<'", ";"])

    def test_a_hash_that_is_not_at_the_start_of_a_line_is_an_operator(self):
        self.assertEqual(self.texts("a # b"), ["a", "#", "b"])
        self.assertEqual(self.texts("  # define X 1\nint y;"), ["int", "y", ";"])

    def test_longest_operator_wins(self):
        self.assertEqual(self.texts("a<<=b>>c<=d->e++&&f||g!=h"),
                         ["a", "<<=", "b", ">>", "c", "<=", "d", "->", "e", "++", "&&", "f", "||",
                          "g", "!=", "h"])

    def test_numbers(self):
        self.assertEqual(self.texts("10u 0x1F 1.5e+3 0777 1'000 .5"),
                         ["10u", "0x1F", "1.5e+3", "0777", "1'000", ".5"])

    def test_a_string_with_escapes_and_a_prefix(self):
        self.assertEqual(self.texts(r'u8"a\"b" L\'x\'' .replace("\\'", "'")),
                         [r'"a\"b"', "'x'"])

    def test_a_continued_line_comment(self):
        self.assertEqual(self.texts("a // x \\\n y < 3\nb"), ["a", "b"])

    def test_errors(self):
        for src in ("/* never closed", 'char *s = "open;\n', "int x = 'a;\n", 'R"(raw)"', "a @ b"):
            with self.subTest(src), self.assertRaises(mu.LexError):
                mu.lex(src)

    def test_brackets_must_balance(self):
        for src in ("int f( {", "int f() }", "int f(] {", "{ ( }"):
            with self.subTest(src), self.assertRaises(mu.LexError):
                mu.matching(mu.lex(src))
        pair = mu.matching(mu.lex("f(a[1]){}"))
        self.assertEqual(sorted(pair.items()), [(1, 6), (3, 5), (7, 8)])


class TargetTests(unittest.TestCase):
    """Where mutants are, and are not."""

    def test_the_sample_exactly(self):
        self.assertEqual(ids(SAMPLE), [
            "t.c:3:39:drop-conjunct:x > 0 &&->",
            "t.c:3:41:relop:>->>=",
            "t.c:3:43:literal:0->1",
            "t.c:3:45:drop-conjunct:&& y >= 1->",
            "t.c:3:45:swap-logic:&&->||",
            "t.c:3:50:relop:>=->>",
            "t.c:3:53:literal:1->0",
            "t.c:3:53:literal:1->2",
            "t.c:3:78:relop:<=-><",
            "t.c:3:81:literal:100->101",
            "t.c:3:81:literal:100->99",
            "t.c:5:11:literal:0->1",
            "t.c:6:22:drop-conjunct:i <= x &&->",
            "t.c:6:24:relop:<=-><",
            "t.c:6:29:drop-conjunct:&& 0 <= i->",
            "t.c:6:29:swap-logic:&&->||",
            "t.c:6:32:literal:0->1",
            "t.c:6:34:relop:<=-><",
            "t.c:7:12:relop:<-><=",
            "t.c:7:19:delete-stmt:i++;->;",
            "t.c:8:3:delete-stmt:y = y + 10u;->;",
            "t.c:8:11:literal:10u->11u",
            "t.c:8:11:literal:10u->9u",
            "t.c:9:9:relop:==->!=",
            "t.c:9:12:literal:3->2",
            "t.c:9:12:literal:3->4",
            "t.c:9:14:swap-logic:||->&&",
            "t.c:9:19:relop:!=->==",
            "t.c:9:22:literal:4->3",
            "t.c:9:22:literal:4->5",
            "t.c:9:32:literal:1->0",
            "t.c:9:32:literal:1->2",
            "t.c:10:20:relop:>->>=",
            "t.c:10:22:literal:0->1",
            "t.c:11:3:delete-stmt:return i << 2;->;",
            "t.c:11:15:literal:2->1",
            "t.c:11:15:literal:2->3",
        ])

    def test_every_mutant_is_real_and_well_formed(self):
        for m in mu.mutants_of(SAMPLE, "t.c"):
            mutated = m.apply(SAMPLE)
            self.assertNotEqual(mutated, SAMPLE, m.id)
            mu.matching(mu.lex(mutated))  # still lexes, brackets still balance
            self.assertTrue(m.id.startswith("t.c:"))
            self.assertNotIn("\n", m.id)
            self.assertNotIn("\t", m.id)
            self.assertRegex(m.id, mu.ID_RE)

    def test_the_position_is_the_first_changed_character(self):
        lines = SAMPLE.split("\n")
        for m in mu.mutants_of(SAMPLE, "t.c"):
            shown = lines[m.line - 1][m.column - 1:]
            if m.op in ("relop", "literal", "swap-logic"):
                self.assertTrue(shown.startswith(m.original), m.id)
            elif m.op == "drop-conjunct":
                self.assertTrue(shown.startswith(m.original.split()[0]), m.id)
            elif m.op == "delete-stmt":
                self.assertTrue(shown.startswith(m.original.split()[0]), m.id)

    def test_the_ids_are_unique_and_sorted_by_position(self):
        found = mu.mutants_of(SAMPLE, "t.c")
        self.assertEqual(len({m.id for m in found}), len(found))
        self.assertEqual([m.start for m in found], sorted(m.start for m in found))

    def test_the_path_is_part_of_the_id(self):
        self.assertTrue(all(i.startswith("tests/scalar/a.c:")
                            for i in ids(SAMPLE, "tests/scalar/a.c")))

    # -- where nothing is mutated ------------------------------------------------

    def test_nothing_outside_function_bodies_and_contracts(self):
        for src in ("int a = 3 < 4 && 5 > 2;\n", "int f(int x);\n", "int g(int x = 1 + 2);\n",
                    "struct s { int a[3]; };\n", "enum { A = 1 < 2 };\n",
                    "static_assert(1 < 2, \"x\");\n", "int h(void) { return 0; } int a[2 + 1];\n"
                    .replace("return 0;", "")):
            with self.subTest(src):
                self.assertEqual(ids(src), [], src)

    def test_a_contract_on_a_declaration_is_mutated(self):
        got = ids("int f(int x) CERASTES_REQUIRES(x > 0);\n")
        self.assertEqual(got, ["t.c:1:34:relop:>->>=", "t.c:1:36:literal:0->1"])

    def test_the_attribute_spelling_of_a_contract_is_mutated(self):
        got = ids("[[cerastes::requires(x > 0)]] int f(int x);\n")
        self.assertEqual([i.split(":", 3)[3] for i in got], ["relop:>->>=", "literal:0->1"])
        self.assertEqual(ids("[[other::requires(x > 0)]] int f(int x);\n"), [])
        self.assertEqual(ids("[[cerastes::predicate]] int f(int x);\n"), [])

    def test_other_macros_are_not_contracts(self):
        self.assertEqual(ids("int f(int x) MY_REQUIRES(x > 0);\n"), [])
        self.assertEqual(ids("int g = CERASTES_X(1 < 2);\n"), [i for i in ids(
            "int g = CERASTES_X(1 < 2);\n")])  # a CERASTES_ macro anywhere counts
        self.assertTrue(ids("int g = CERASTES_X(1 < 2);\n"))

    def test_comments_strings_and_macro_bodies_inside_a_body_are_not_mutated(self):
        src = body('  // x < 3\n  /* y > 4 */\n  char *s = "a < b && 1";\n'
                   "#define Q(a) (a < 7)\n  return 0;")
        self.assertEqual(ids(src, op="relop"), [])
        self.assertEqual(ids(src, op="swap-logic"), [])
        self.assertEqual([i for i in ids(src) if ":literal:" in i], [i for i in ids(src)
                         if ":literal:" in i and i.endswith(("0->1",))])  # only `return 0`

    def test_these_operators_are_not_relational(self):
        for operator in ("<<", ">>", "->", "<<=", ">>=", "<=>"):
            src = body(f"  return a {operator} b;")
            with self.subTest(operator):
                self.assertEqual(ids(src, op="relop"), [])

    def test_only_plain_decimal_integers_are_literals(self):
        for lit in ("0x10", "010", "1.5", "1e3", "0b11", "'a'", '"s"', "1'000", "2.f"):
            with self.subTest(lit):
                self.assertEqual(ids(body(f"  return {lit};"), op="literal"), [], lit)

    def test_literals_keep_their_suffix_and_zero_has_one_neighbour(self):
        got = ids(body("  return 7ul + 0u;"), op="literal")
        self.assertEqual([i.split(":", 4)[4] for i in got], ["7ul->6ul", "7ul->8ul", "0u->1u"])

    def test_a_negative_literal_is_the_literal_after_the_minus(self):
        got = ids(body("  return -1;"), op="literal")
        self.assertEqual([i.split(":", 4)[4] for i in got], ["1->0", "1->2"])

    # -- the operators -------------------------------------------------------------

    def test_relops(self):
        table = {"<": "<=", "<=": "<", ">": ">=", ">=": ">", "==": "!=", "!=": "=="}
        for op, flipped in table.items():
            got = ids(body(f"  return x {op} y;"), op="relop")
            self.assertEqual([i.split(":", 4)[4] for i in got], [f"{op}->{flipped}"], op)
        for op in ("+", "-", "*", "/", "%", "=", "&", "|", "^", "&&", "||", "!", "~"):
            self.assertEqual(ids(body(f"  y = x {op} y;"), op="relop"), [], op)

    def test_swap_logic_both_ways(self):
        got = ids(body("  return x && y || y && x;"), op="swap-logic")
        self.assertEqual([i.split(":", 4)[4] for i in got], ["&&->||", "||->&&", "&&->||"])

    def test_drop_conjunct_drops_each_side(self):
        got = ids(body("  return x > 0 && y > 0;"), op="drop-conjunct")
        self.assertEqual([i.split(":", 4)[4] for i in got], ["x > 0 &&->", "&& y > 0->"])
        self.assertEqual(self.returns("return x > 0 && y > 0;"), ["x>0", "y>0"])
    def test_a_chain_of_conjuncts_loses_one_at_a_time(self):
        # `a && b && c`: each `&&` loses its left and its right operand
        self.assertEqual(self.returns("return a && b && c;"),
                         ["a&&b", "a&&c", "a&&c", "b&&c"])
    def test_conjuncts_end_at_the_right_boundaries(self):
        cases = {
            "return a == 1 && f(b, c) || d;": ["a==1||d", "f(b,c)||d"],
            "return (a || b) && c ? d : e;": ["(a||b)?d:e", "c?d:e"],
            "return x[i + 1] > 0 && !y;": ["!y", "x[i+1]>0"],
            "z = a && b;": ["z=a", "z=b"],
        }
        for stmt, expected in cases.items():
            with self.subTest(stmt):
                self.assertEqual(self.returns(stmt, whole=True), sorted(expected))
    def test_a_conjunct_inside_a_call_or_group_stops_at_the_bracket(self):
        self.assertEqual(self.returns("return f(a && b, c);"), ["f(a,c)", "f(b,c)"])
    def returns(self, stmt, whole=False):
        """The statement `stmt` after each drop-conjunct mutation, spaces removed, sorted
        (only the expression of a `return` unless `whole`)."""
        src = body("  " + stmt)
        out = []
        for m in mu.mutants_of(src, "t.c"):
            if m.op == "drop-conjunct":
                line = m.apply(src).split("\n")[2].strip()
                if line.startswith("return "):
                    line = line[len("return "):]
                out.append("".join(line.rstrip(";").split()))
        return sorted(out)

    def statements(self, stmts, decl="int f(int x, int y)"):
        src = body(stmts, decl)
        return [m.original for m in mu.mutants_of(src, "t.c") if m.op == "delete-stmt"]

    def test_expression_statements_and_returns_are_deleted(self):
        got = self.statements("  y = x;\n  y += 2;\n  x++;\n  --y;\n  g(x);\n  (void)g(y);\n"
                              "  return y;")
        self.assertEqual(got, ["y = x;", "y += 2;", "x++;", "--y;", "g(x);", "(void)g(y);",
                               "return y;"])

    def test_what_is_never_deleted(self):
        for stmt in ("int a = 1;", "unsigned char c = 2;", "const int k = 3;", "static int s = 4;",
                     "uint8_t u = 5;", "struct p q = {1};", "CERASTES_CHECK(x > 0);",
                     "CERASTES_FOLD(p);", "static_assert(1, \"m\");", "_Static_assert(1, \"m\");",
                     ";", "if (x) y = 1;", "while (x) x--;", "for (;;) y = 1;",
                     "switch (x) { }", "goto *p;", "typedef int T;",
                     "do { } while (x);", "switch (x) { case 1: ; default: ; }"):
            with self.subTest(stmt):
                self.assertEqual(self.statements("  " + stmt), [], stmt)

    def test_statements_in_nested_blocks_are_found(self):
        got = self.statements("  if (x) {\n    y = 1;\n    { y = 2; }\n  }\n"
                              "  while (y) { y--; }\n  for (int i = 0; i < x; i++) { y += i; }")
        self.assertEqual(got, ["y = 1;", "y = 2;", "y--;", "y += i;"])

    def test_the_body_of_an_else_or_a_do_is_a_statement(self):
        self.assertEqual(self.statements("  if (x) { } else y = 2;"), ["y = 2;"])
        self.assertEqual(self.statements("  do x--; while (x);"), ["x--;"])

    def test_the_header_of_a_for_loop_is_not_three_statements(self):
        self.assertEqual(self.statements("  for (y = 0; y < x; y++) { }"), [])

    def test_a_deleted_statement_becomes_an_empty_one(self):
        src = body("  y = x;\n  return y;")
        m = [m for m in mu.mutants_of(src, "t.c") if m.op == "delete-stmt"][0]
        self.assertEqual(m.replacement, ";")
        self.assertEqual(m.apply(src), body("  ;\n  return y;"))
        self.assertEqual(m.new, ";")

    def test_a_long_statement_is_shortened_in_its_id(self):
        long_stmt = "  y = " + " + ".join(["x"] * 30) + ";"
        (got,) = self.statements(long_stmt)
        self.assertEqual(len(got), mu.STATEMENT_ID_CHARS)
        self.assertTrue(got.endswith("..."))

    def test_a_statement_spread_over_lines_has_one_line_ids(self):
        got = self.statements("  y =\n      x +\n      1;")
        self.assertEqual(got, ["y = x + 1;"])

    def test_statements_after_else_and_do(self):
        self.assertEqual(self.statements("  if (x) { y = 1; } else { y = 2; }"),
                         ["y = 1;", "y = 2;"])

    def test_function_bodies_only(self):
        src = "struct s { int a; };\nint g(void) { return 1; }\nint h = 3;\nint f(int x) { x = 1; }\n"
        got = [m.original for m in mu.mutants_of(src, "t.c") if m.op == "delete-stmt"]
        self.assertEqual(got, ["return 1;", "x = 1;"])

    def test_a_function_with_a_contract_between_parameters_and_body(self):
        src = "int f(int x) CERASTES_ENSURES(r, r > 0) { return x; }\n"
        self.assertEqual([m.original for m in mu.mutants_of(src, "t.c")
                          if m.op == "delete-stmt"], ["return x;"])

    # -- break, continue and the statements after case labels (decision 0014 item 9) --

    def test_break_and_continue_are_deleted(self):
        got = self.statements("  while (x) {\n    if (y) {\n      break;\n    }\n"
                              "    continue;\n  }")
        self.assertEqual(got, ["break;", "continue;"])

    def test_a_deleted_break_becomes_an_empty_statement_and_nothing_else_changes(self):
        src = body("  while (x) {\n    if (y) {\n      break;\n    }\n    x--;\n  }")
        (m,) = [m for m in mu.mutants_of(src, "t.c") if m.original == "break;"]
        self.assertEqual(m.apply(src), src.replace("break;", ";"))
        self.assertEqual((m.line, m.column), (5, 7))
        self.assertEqual(m.id, "t.c:5:7:delete-stmt:break;->;")

    def test_the_jump_that_is_the_body_of_a_head_is_deleted_but_no_other_body(self):
        # `if (x) break;` and its kin: the jump goes, the head stays.  Other bodies of a
        # head stay as M3 left them (their ids are in tests/mutants-equivalent.txt).
        got = self.statements("  while (x) {\n    if (y) break;\n    if (x) continue;\n"
                              "    for (;;) break;\n    if (x) if (y) continue;\n"
                              "    if (y) x = 1;\n    while (y) y--;\n  }")
        self.assertEqual(got, ["break;", "continue;", "break;", "continue;"])
        src = body("  while (x) {\n    if (y) break;\n  }")
        (m,) = [m for m in mu.mutants_of(src, "t.c") if m.op == "delete-stmt"]
        self.assertEqual(m.apply(src), src.replace("break;", ";"))
        self.assertEqual((m.line, m.column), (4, 12))

    def test_the_jump_after_else_and_do_is_deleted(self):
        got = self.statements("  while (x) {\n    if (y) { } else break;\n    do continue; while (y);\n  }")
        self.assertEqual(got, ["break;", "continue;"])

    def test_the_statement_after_a_case_or_default_label_is_deleted(self):
        got = self.statements("  switch (x) {\n  case 1: y = 1; break;\n  case 2: case 3: y = 2;\n"
                              "  default: return y;\n  }")
        self.assertEqual(got, ["y = 1;", "break;", "y = 2;", "return y;"])

    def test_a_label_is_never_deleted_only_the_statement_after_it(self):
        src = body("  switch (x) {\n  case 1: break;\n  default: y = 1;\n  }")
        mutants = [m for m in mu.mutants_of(src, "t.c") if m.op == "delete-stmt"]
        self.assertEqual([m.original for m in mutants], ["break;", "y = 1;"])
        self.assertEqual([m.apply(src).split("\n")[3:5] for m in mutants],
                         [["  case 1: ;", "  default: y = 1;"], ["  case 1: break;", "  default: ;"]])
        self.assertEqual([(m.line, m.column) for m in mutants], [(4, 11), (5, 12)])

    def test_case_labels_followed_by_no_deletable_statement_give_no_mutant(self):
        for stmt in ("switch (x) { case 1: ; default: ; }",
                     "switch (x) { case 1: int z = 1; break; }",
                     "switch (x) { case 1: CERASTES_CHECK(x > 0); }",
                     "switch (x) { case 1: if (y) { } }",
                     "switch (x) { case 1: while (y) y--; }",
                     "switch (x) { case 1: { } default: { } }"):
            with self.subTest(stmt):
                got = [m.original for m in mu.mutants_of(body("  " + stmt), "t.c")
                       if m.op == "delete-stmt"]
                self.assertEqual(got, ["break;"] if "break" in stmt else [], stmt)

    def test_case_values_with_colons_brackets_and_ternaries_end_at_the_right_colon(self):
        for label in ("case 1 ? 2 : 3:", "case (1 ? 2 : 3):", "case 'a':", "case ':':",
                      "case A::b:", "case 1 ? (2 ? 3 : 4) : 5:", "default:"):
            with self.subTest(label):
                self.assertEqual(self.statements(f"  switch (x) {{\n  {label} y = 1;\n  }}"),
                                 ["y = 1;"])

    def test_labels_chain_before_one_statement(self):
        self.assertEqual(self.statements("  switch (x) { case 1: case 2: default: y = 1; }"),
                         ["y = 1;"])

    def test_a_malformed_label_gives_no_mutant(self):
        # `case` with no colon in its statement: the label is not skipped, `case` is a keyword
        src = body("  switch (x) { case 1 y = 1; }")
        self.assertEqual([m for m in mu.mutants_of(src, "t.c") if m.op == "delete-stmt"], [])

    def test_a_switch_head_and_a_do_head_are_not_deleted_and_bodies_are(self):
        self.assertEqual(self.statements("  switch (x) { }"), [])
        self.assertEqual(self.statements("  do { y = 1; } while (x);"), ["y = 1;"])
        self.assertEqual(self.statements("  do { } while (x);"), [])
        self.assertEqual(self.statements("  while (x) ;"), [])

    def test_jump_statements_with_other_tokens_are_not_deleted(self):
        self.assertEqual(self.statements("  goto *p;"), [])  # a computed goto has no label to keep
        self.assertEqual(self.statements("  goto l, m;"), [])
        self.assertEqual(self.statements("  breaker = 1;"), ["breaker = 1;"])
        self.assertEqual(self.statements("  gotox l;"), [])  # a declaration-shaped statement
        self.assertEqual(self.statements("  goto_l = 1;"), ["goto_l = 1;"])

    # -- goto, labels, noreturn calls and assert (decision 0015) --

    def test_a_goto_is_deleted(self):
        got = self.statements("  if (y) {\n    goto done;\n  }\n  y = 1;\n  done: return y;")
        self.assertEqual(got, ["goto done;", "y = 1;", "return y;"])

    def test_a_deleted_goto_becomes_an_empty_statement_and_nothing_else_changes(self):
        src = body("  if (y) {\n    goto done;\n  }\n  y = 1;\n  done: return y;")
        (m,) = [m for m in mu.mutants_of(src, "t.c") if m.original == "goto done;"]
        self.assertEqual(m.apply(src), src.replace("goto done;", ";"))
        self.assertEqual((m.line, m.column), (4, 5))
        self.assertEqual(m.id, "t.c:4:5:delete-stmt:goto done;->;")

    def test_the_goto_that_is_the_body_of_a_head_is_deleted_but_no_other_body(self):
        got = self.statements("  if (y) goto out;\n  while (x) if (y) goto out;\n"
                              "  for (;;) goto out;\n  if (x) y = 1;\n  out: ;")
        self.assertEqual(got, ["goto out;", "goto out;", "goto out;"])
        src = body("  if (y) goto out;\n  out: ;")
        (m,) = [m for m in mu.mutants_of(src, "t.c") if m.op == "delete-stmt"]
        self.assertEqual(m.apply(src), src.replace("goto out;", ";"))
        self.assertEqual((m.line, m.column), (3, 10))

    def test_the_goto_after_else_and_a_label_is_deleted(self):
        got = self.statements("  if (y) { } else goto out;\n  out: goto out2;\n  out2: ;")
        self.assertEqual(got, ["goto out;", "goto out2;"])

    def test_a_user_label_is_never_deleted_only_the_statement_after_it(self):
        src = body("  if (y) goto done;\n  done: y = 1;")
        mutants = [m for m in mu.mutants_of(src, "t.c") if m.op == "delete-stmt"]
        self.assertEqual([m.original for m in mutants], ["goto done;", "y = 1;"])
        self.assertEqual(mutants[1].apply(src).split("\n")[3], "  done: ;")
        self.assertEqual((mutants[1].line, mutants[1].column), (4, 9))

    def test_labels_followed_by_no_deletable_statement_give_no_mutant(self):
        for stmt in ("l: ;", "l: int z = 1;", "l: CERASTES_CHECK(x > 0);", "l: { }",
                     "l: if (y) { }", "l: m: ;", "l: while (y) y--;"):
            with self.subTest(stmt):
                got = [m.original for m in mu.mutants_of(body("  " + stmt), "t.c")
                       if m.op == "delete-stmt"]
                self.assertEqual(got, [], stmt)

    def test_labels_chain_before_one_statement_with_case_labels(self):
        self.assertEqual(self.statements("  switch (x) { case 1: l: m: y = 1; }"), ["y = 1;"])

    def test_a_statement_that_merely_contains_a_colon_is_still_one_statement(self):
        # not a label: the `:` is not the second token, or is part of `::`
        self.assertEqual(self.statements("  x ? y : z;"), ["x ? y : z;"])
        self.assertEqual(self.statements("  y = x ? 1 : 2;"), ["y = x ? 1 : 2;"])
        self.assertEqual(self.statements("  ns::f(y);"), ["ns::f(y);"])

    def test_a_call_of_a_noreturn_function_is_deleted_like_any_call(self):
        got = self.statements("  if (x == 0) abort();\n  if (y == 0) {\n    exit(1);\n  }\n"
                              "  _Exit(2);\n  fail();\n  die(y);\n  return 0;")
        self.assertEqual(got, ["exit(1);", "_Exit(2);", "fail();", "die(y);", "return 0;"])
        # (the body of an `if` that is a call stays: only a jump is the body of a head)

    def test_an_assert_statement_is_deleted(self):
        got = self.statements("  assert(x > 0);\n  assert(x > 0 && y < 3);\n  return x;")
        self.assertEqual(got, ["assert(x > 0);", "assert(x > 0 && y < 3);", "return x;"])

    def test_an_assert_is_not_a_check_and_a_static_assert_is_never_deleted(self):
        self.assertEqual(self.statements("  static_assert(1, \"m\");\n  CERASTES_CHECK(x > 0);"), [])


def re_return(text):
    """The expression of the `return` of a one-function source."""
    return text.split("return ")[1].split(";")[0].strip()


class FunctionBodyTests(unittest.TestCase):
    """Which `{` start a function (auditor round 2, item 13)."""

    def names(self, src):
        return [n for n, _l, _s, _e in mu.function_spans(src)]

    def test_shapes_after_the_parameter_list(self):
        for what, src, name in (
                ("plain", "int f(int x) { return x; }", "f"),
                ("void parameters", "int f(void) { return 1; }", "f"),
                ("noexcept", "int f(int x) noexcept { return x; }", "f"),
                ("noexcept(true)", "int f(int x) noexcept(true) { return x; }", "f"),
                ("an attribute after the parameters", "int f(int x) [[maybe_unused]] { return x; }", "f"),
                ("a contract", "int f(int x) CERASTES_REQUIRES(x > 0) { return x; }", "f"),
                ("two contracts", "int f(int x) CERASTES_REQUIRES(x > 0)\n  CERASTES_ENSURES(r, r > 0)\n{ return x; }", "f"),
                ("a trailing return type", "auto f(int x) -> int { return x; }", "f"),
                ("a trailing return type and noexcept", "auto f(int x) noexcept -> int { return x; }", "f"),
                ("const and a reference", "int f(int x) const & { return x; }", "f"),
                ("a struct return type", "struct s { int a; };\nstruct s f(int x) { struct s v = {x}; return v; }", "f"),
                ("static inline", "static inline int f(int x) { return x; }", "f"),
                ("a pointer return type", "int *f(int x) { return 0; }", "f")):
            with self.subTest(what):
                self.assertEqual(self.names(src), [name], src)

    def test_what_is_not_a_function(self):
        for src in ("struct s { int a; };", "enum e { A, B };", "union u { int a; };",
                    "int a[] = {1, 2};", "int a[2] = { 1, 2 };", "auto l = [](int x) { return x; };",
                    "typedef struct { int a; } t;", "int x = (1 + 2);", "class c { int a; };",
                    "int a[] = { f(1), f(2) };"):
            with self.subTest(src):
                self.assertEqual(self.names(src), [], src)

    def test_several_functions_in_order(self):
        src = "int a(void) { return 1; }\nstruct s { int x; };\nint b(void) { return 2; }\n"
        self.assertEqual(self.names(src), ["a", "b"])

    def test_namespace_and_extern_c_blocks_are_entered(self):
        self.assertEqual(self.names("namespace n { int f(int x) { return x; } }"), ["f"])
        self.assertEqual(self.names('extern "C" { int f(int x) { return x; } }'), ["f"])
        self.assertEqual(self.names('extern "C" {\nint f(int x) { return x; }\nint g(int x) { return x; }\n}\nint h(void) { return 0; }'),
                         ["f", "g", "h"])

    def test_spans_and_lines(self):
        src = "int a(void)\n{\n  return 1;\n}\n"
        ((name, line, start, end),) = mu.function_spans(src)
        self.assertEqual((name, line), ("a", 2))
        self.assertEqual(src[start:end], "{\n  return 1;\n}")

    def test_nested_braces_do_not_end_a_function(self):
        src = "int f(int x)\n{\n  if (x) {\n    x++;\n  }\n  return x;\n}\nint g(void) { return 0; }\n"
        self.assertEqual(self.names(src), ["f", "g"])


class EquivalentsTests(unittest.TestCase):
    ID = "tests/scalar/a.c:5:9:relop:<-><="

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.path = Path(tmp.name) / "eq.txt"

    def read(self, text):
        self.path.write_text(text)
        return mu.read_equivalents(self.path)

    def test_a_good_file(self):
        eq = self.read(f"# the reviewed equivalents\n# reviewed: Matt, 2026-10-16\n\n"
                       f"{self.ID}\tthe loop is never entered with x == 0\n")
        self.assertEqual(eq.problems, [])
        self.assertEqual(eq.entries, {self.ID: "the loop is never entered with x == 0"})
        self.assertEqual(eq.reviewed, "Matt, 2026-10-16")

    def test_a_missing_file_is_empty(self):
        eq = mu.read_equivalents(self.path.with_name("nowhere.txt"))
        self.assertEqual((eq.entries, eq.problems), ({}, []))

    def test_an_empty_file_and_comments_only_need_no_review(self):
        self.assertEqual(self.read("").problems, [])
        self.assertEqual(self.read("# nothing yet\n").problems, [])

    def test_entries_need_a_review_line(self):
        eq = self.read(f"{self.ID}\treason\n")
        self.assertEqual(len(eq.problems), 1)
        self.assertIn("no `# reviewed:", eq.problems[0])

    def test_bad_lines(self):
        for what, text in (("no tab", f"{self.ID} reason\n"),
                           ("no reason", f"{self.ID}\t\n"),
                           ("blank reason", f"{self.ID}\t   \n"),
                           ("three fields", f"{self.ID}\treason\textra\n"),
                           ("not an id", "something\treason\n"),
                           ("empty id", "\treason\n")):
            with self.subTest(what):
                eq = self.read("# reviewed: me\n" + text)
                self.assertEqual(eq.entries, {}, what)
                self.assertEqual(len(eq.problems), 1, (what, eq.problems))
                self.assertIn("eq.txt:2:", eq.problems[0].replace("/", "").replace(
                    str(self.path.parent).replace("/", ""), "") or "eq.txt:2:")

    def test_a_duplicate_entry(self):
        eq = self.read(f"# reviewed: me\n{self.ID}\ta\n{self.ID}\tb\n")
        self.assertEqual(len(eq.problems), 1)
        self.assertIn("listed twice", eq.problems[0])

    def test_staleness(self):
        eq = mu.Equivalents({self.ID: "r"}, "me", [])
        self.assertEqual(mu.check_equivalents(eq, {self.ID}, None), [])
        self.assertEqual(mu.check_equivalents(eq, {self.ID}, {self.ID: mu.SURVIVED}), [])
        gone = mu.check_equivalents(eq, set(), None)
        self.assertEqual(len(gone), 1)
        self.assertIn("no such mutant is generated", gone[0])
        for outcome in (mu.KILLED, mu.STILLBORN):
            stale = mu.check_equivalents(eq, {self.ID}, {self.ID: outcome})
            self.assertEqual(len(stale), 1, outcome)
            self.assertIn(f"the mutant is {outcome}, not a survivor", stale[0])
        self.assertIn("not run", mu.check_equivalents(eq, {self.ID}, {})[0])

    def test_format_problems_are_passed_on(self):
        eq = mu.Equivalents({}, None, ["bad line"])
        self.assertEqual(mu.check_equivalents(eq, set(), None), ["bad line"])


# A stand-in for `build/cerastes`: it exits with the status of the first rule whose
# text occurs in the file (and whose mode, if any, is the run's), else 0.  Rules are
# JSON `[[text, status, mode-or-null], ...]` in $FAKE_MUTATE_RULES; the arguments of
# every call are appended to $FAKE_MUTATE_LOG.  Status -9 kills the process, 99
# sleeps (for timeouts).
FAKE = r'''#!@PYTHON@
import json, os, sys, time
args = sys.argv[1:]
with open(os.environ["FAKE_MUTATE_LOG"], "a") as f:
    f.write(json.dumps(args) + "\n")
assert args[0] == "verify", args
src = open(args[1]).read()
std = [a for a in args[2:] if a.startswith("--std=")][0][len("--std="):]
status = 0
for rule in json.load(open(os.environ["FAKE_MUTATE_RULES"])):
    text, code, mode = rule[:3]
    if text in src and mode in (None, std):
        status = code
        # a fourth element is what the driver prints on stdout
        if len(rule) > 3 and rule[3] is not None:
            print(rule[3], flush=True)
        # a fifth element is what it prints on stderr
        if len(rule) > 4:
            print(rule[4], file=sys.stderr, flush=True)
        break
if status == -9:
    os.kill(os.getpid(), 9)
if status == 99:
    time.sleep(30)
sys.exit(status)
'''

GOOD = """\
// expect: verified
int f(int x)
{
  return x < 5;
}
"""


class RunCase(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.base = Path(tmp.name).resolve()
        self.dir = self.base / "t"
        self.dir.mkdir()
        fake = self.base / "fake_verify"
        fake.write_text(FAKE.replace("@PYTHON@", sys.executable))
        fake.chmod(0o755)
        self.log = self.base / "calls.log"
        self.rules_file = self.base / "rules.json"
        self.equivalents = self.base / "mutants-equivalent.txt"
        self.set_rules([])
        env_file = self.base / "env.sh"
        env_file.write_text("")
        # hermetic: nothing that `. build/env.sh` put in the shell may reach these tests
        inherited = mock.patch.dict(os.environ)
        inherited.start()
        self.addCleanup(inherited.stop)
        for name in [n for n in os.environ if n.startswith(("CERASTES_", "EDG_")) or n in ("SILICON_JAR", "Z3_EXE", "CPFE")]:
            del os.environ[name]
        for patcher in (mock.patch.object(rt, "VERIFY_COMMAND", [str(fake)]),
                        mock.patch.object(rt, "ENV_SH", env_file),
                        mock.patch.dict(os.environ, {"FAKE_MUTATE_LOG": str(self.log),
                                                     "FAKE_MUTATE_RULES": str(self.rules_file)})):
            patcher.start()
            self.addCleanup(patcher.stop)

    def set_rules(self, rules):
        self.rules_file.write_text(json.dumps(rules))

    def put(self, name, text=GOOD):
        path = self.dir / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
        return path

    def mid(self, name, line, col, op, change):
        return f"{rt.rel(self.dir / name)}:{line}:{col}:{op}:{change}"

    def run_main(self, *args, equivalents=True):
        out, err = io.StringIO(), io.StringIO()
        extra = ["--equivalents", str(self.equivalents)] if equivalents else []
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            status = mu.main([*extra, *map(str, args)])
        return status, out.getvalue(), err.getvalue()

    def calls(self):
        if not self.log.exists():
            return []
        return [json.loads(l) for l in self.log.read_text().splitlines()]


# the mutants of GOOD: `x < 5` -> `x <= 5`, `5` -> `6`/`4`, `return x < 5;` deleted
GOOD_MUTANTS = ["4:12:relop:<-><=", "4:14:literal:5->6", "4:14:literal:5->4", "4:3:delete-stmt:return x < 5;->;"]


class RunTests(RunCase):
    def all_killed(self):
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])

    def test_every_mutant_killed_is_clean(self):
        self.all_killed()
        t = self.put("a.c")
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 0, out)
        self.assertIn("1 tests, 4 mutants: 4 killed, 0 equivalent (reviewed), 0 safe-direction, 0 unexplained "
                      "survivors, 0 stillborn, 0 tool failures", out)
        self.assertNotIn("SURVIVED", out)

    def test_the_command_line_of_a_run(self):
        self.all_killed()
        t = self.put("a.c")
        self.run_main(t)
        calls = self.calls()
        self.assertEqual(len(calls), 5)  # the original, then four mutants
        for call in calls:
            self.assertEqual((call[0], call[2]), ("verify", "--std=c23"))
            self.assertEqual(Path(call[1]).name, "a.c")
            self.assertNotEqual(Path(call[1]).parent, self.dir)  # a copy, never the test itself
            self.assertEqual(len(call), 4)
            # relative includes of the test resolve from the copy: -I<the test's directory>
            self.assertEqual(call[3], f"-I{self.dir}")

    def test_the_verify_options_of_a_test_reach_its_original_and_every_mutant(self):
        # `// verify-options: --strict-init` (decision 0042): a mutant of such a test is judged under the same
        # option as its original, or a mutant would be accepted or rejected for the wrong language; a test without
        # the line gets no option, and the command stays the four-word one above
        self.all_killed()
        with_option = self.put("a.c", GOOD.replace("// expect: verified\n",
                                                   "// expect: verified\n// verify-options: --strict-init\n"))
        without = self.put("b.c")
        self.assertEqual(self.run_main(with_option, without)[0], 0)
        by_name = {}
        for call in self.calls():
            by_name.setdefault(Path(call[1]).name, []).append(call)
        self.assertEqual(len(by_name["a.c"]), 5)  # the original and its four mutants
        self.assertEqual(len(by_name["b.c"]), 5)
        for call in by_name["a.c"]:
            self.assertEqual(call[-1], "--strict-init", call)
            self.assertEqual(call.count("--strict-init"), 1, call)
            self.assertEqual(call[3], f"-I{self.dir}")
        for call in by_name["b.c"]:
            self.assertNotIn("--strict-init", call)
            self.assertEqual(len(call), 4)

    def test_a_test_tied_to_a_library_that_is_not_installed_is_skipped_by_name(self):
        # record 0083 item 9: the driver would end every run of it with exit status 2; a library the host has is run
        self.all_killed()
        (self.base / "env.sh").write_text('export CERASTES_CXX_LIBRARIES="libc++"\n')
        tied = self.put("a.cpp", GOOD.replace("// expect: verified\n",
                                              "// expect: verified\n// verify-options: --stdlib=libstdc++-15\n"))
        here = self.put("b.cpp", GOOD.replace("// expect: verified\n",
                                              "// expect: verified\n// verify-options: --stdlib=libc++\n"))
        # an equivalence entry of the skipped test's mutant is not stale: that mutant did not run here
        self.equivalents.write_text("# reviewed: me\n" + self.mid("a.cpp", 5, 12, "relop", "<-><=") + "\tx is never 5 here\n")
        status, out, _ = self.run_main(tied, here)
        self.assertEqual(status, 0, out)
        self.assertNotIn("stale", out)
        self.assertIn(f"SKIP  {rt.rel(tied)}: tied to --stdlib=libstdc++-15, which is not installed here (libc++) "
                      "(record 0083 item 9)", out)
        self.assertIn("1 tests, 4 mutants: 4 killed", out)
        self.assertEqual({Path(c[1]).name for c in self.calls()}, {"b.cpp"})
        self.log.unlink()
        status, out, err = self.run_main(tied)
        self.assertEqual(status, 2, out)
        self.assertIn("every selected test is tied to a C++ library that is not installed here", err)
        self.assertEqual(self.calls(), [])

    def test_the_test_file_is_never_touched(self):
        self.all_killed()
        t = self.put("a.c")
        before = hashlib.sha256(t.read_bytes()).hexdigest()
        self.run_main(t)
        self.assertEqual(hashlib.sha256(t.read_bytes()).hexdigest(), before)
        self.assertEqual(sorted(p.name for p in self.dir.iterdir()), ["a.c"])

    def test_a_surviving_mutant_is_reported_with_its_id(self):
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["  ;\n", 1, None]])
        t = self.put("a.c")
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 1, out)
        self.assertIn("SURVIVED " + self.mid("a.c", 4, 14, "literal", "5->4"), out)
        self.assertIn("1 unexplained survivors", out)

    def test_a_reviewed_equivalent_survivor_is_fine(self):
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["  ;\n", 1, None]])
        t = self.put("a.c")
        survivor = self.mid("a.c", 4, 14, "literal", "5->4")
        self.equivalents.write_text(f"# reviewed: me\n{survivor}\tx is never 4 here\n")
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 0, out)
        self.assertNotIn("SURVIVED", out)
        self.assertIn("3 killed, 1 equivalent (reviewed), 0 safe-direction, 0 unexplained", out)

    def test_a_stale_entry_fails_the_run(self):
        self.all_killed()
        t = self.put("a.c")
        killed = self.mid("a.c", 4, 12, "relop", "<-><=")
        gone = self.mid("a.c", 99, 1, "relop", "<-><=")
        for entry, needle in ((killed, "the mutant is killed, not a survivor"),
                              (gone, "no such mutant is generated")):
            with self.subTest(needle):
                self.equivalents.write_text(f"# reviewed: me\n{entry}\tbecause\n")
                status, out, _ = self.run_main(t)
                self.assertEqual(status, 1, out)
                self.assertIn(needle, out)

    def test_stillborn_mutants_are_listed_and_not_counted(self):
        self.set_rules([["x <= 5", 2, None], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])
        t = self.put("a.c")
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 0, out)
        self.assertIn("stillborn (not counted): 1", out)
        self.assertIn(self.mid("a.c", 4, 12, "relop", "<-><="), out)
        self.assertIn("3 killed, 0 equivalent (reviewed), 0 safe-direction, 0 unexplained survivors, 1 stillborn", out)

    def test_a_stillborn_entry_in_the_list_is_stale(self):
        self.set_rules([["x <= 5", 2, None], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])
        t = self.put("a.c")
        self.equivalents.write_text("# reviewed: me\n" + self.mid("a.c", 4, 12, "relop", "<-><=")
                                    + "\twhy\n")
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 1, out)
        self.assertIn("the mutant is stillborn", out)

    # -- failures of the tool ------------------------------------------------------

    def test_a_tool_failure_fails_the_run_with_status_three(self):
        for code in (3, 4, 127):
            with self.subTest(code):
                self.set_rules([["x <= 5", code, None]])
                t = self.put("a.c")
                status, out, _ = self.run_main(t)
                self.assertEqual(status, 3, out)
                self.assertIn("TOOL FAILURE", out)
                self.assertIn(self.mid("a.c", 4, 12, "relop", "<-><="), out)

    def test_a_mutant_that_ends_with_status_one_and_an_internal_note_is_a_tool_failure(self):
        error = "a.c:4: error: overflow: arithmetic overflow"
        note = ("a.c:4: note: an internal check of cerastes failed as well: the framing of a read (mend the errors of this function first; "
                "a note that stays without them is a bug in cerastes)")
        t = self.put("a.c")
        # the control: the errors alone are a kill
        self.set_rules([["x <= 5", 1, None, error]])
        status, out, _ = self.run_main(t)
        self.assertNotIn("TOOL FAILURE", out)
        for output in (error + "\n" + note, error + "\n  " + note, error + "\n" + note.replace(" failed as well:", " failed:")):
            with self.subTest(output):
                self.set_rules([["x <= 5", 1, None, output]])
                status, out, _ = self.run_main(t)
                self.assertEqual(status, 3, out)
                self.assertIn("TOOL FAILURE", out)
                self.assertIn("internal note", out)
                self.assertIn(self.mid("a.c", 4, 12, "relop", "<-><="), out)

    def test_a_crash_and_a_timeout_are_tool_failures(self):
        t = self.put("a.c")
        self.set_rules([["x <= 5", -9, None]])
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 3, out)
        self.assertIn("crashed (signal 9)", out)
        self.set_rules([["x <= 5", 99, None]])
        with mock.patch.object(rt, "VERIFY_TIMEOUT_S", 1):
            status, out, _ = self.run_main(t)
        self.assertEqual(status, 3, out)
        self.assertIn("timed out after 1s", out)

    def test_a_tool_failure_wins_over_survivors(self):
        self.set_rules([["x <= 5", 3, None]])  # the others survive
        status, out, _ = self.run_main(self.put("a.c"))
        self.assertEqual(status, 3, out)
        self.assertIn("SURVIVED", out)

    # -- the original --------------------------------------------------------------

    def test_an_original_that_does_not_verify_fails_and_is_not_mutated(self):
        self.set_rules([["return x < 5", 1, None]])
        status, out, _ = self.run_main(self.put("a.c"))
        self.assertEqual(status, 1, out)
        self.assertIn("BASELINE ", out)
        self.assertIn("the original does not verify (exit status 1", out)
        self.assertEqual(len(self.calls()), 1)  # no mutant was run

    def test_a_rejected_original_fails(self):
        self.set_rules([["return x < 5", 2, None]])
        status, out, _ = self.run_main(self.put("a.c"))
        self.assertEqual(status, 1, out)
        self.assertIn("rejected (exit status 2)", out)

    def test_a_tool_failure_on_the_original_is_status_three(self):
        self.set_rules([["return x < 5", 3, None]])
        status, out, _ = self.run_main(self.put("a.c"))
        self.assertEqual(status, 3, out)
        self.assertIn("(the original)", out)

    def test_other_tests_are_still_run_when_one_original_fails(self):
        self.set_rules([["BAD", 1, None], ["x <= 5", 1, None]])
        self.put("bad.c", GOOD.replace("int f", "int BAD"))
        self.put("good.c")
        status, out, _ = self.run_main(self.dir)
        self.assertEqual(status, 1, out)
        self.assertIn("bad.c [c23]: the original does not verify", out)
        self.assertTrue(any(c[1].endswith("good.c") for c in self.calls()[1:]))

    # -- modes ---------------------------------------------------------------------

    def two_modes(self):
        return self.put("m.c", GOOD.replace("verified\n", "verified\n// mode: c++20, c23\n"))

    def test_the_original_and_every_mutant_run_in_every_mode(self):
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])
        status, out, _ = self.run_main(self.two_modes())
        self.assertEqual(status, 0, out)
        calls = self.calls()
        self.assertEqual(len(calls), 10)
        self.assertEqual(sum(c[2] == "--std=c++20" for c in calls), 5)
        self.assertEqual(sum(c[2] == "--std=c23" for c in calls), 5)

    def test_a_mutant_that_survives_in_any_mode_is_a_survivor(self):
        self.set_rules([["x <= 5", 1, "c23"], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])
        status, out, _ = self.run_main(self.two_modes())
        self.assertEqual(status, 1, out)
        self.assertIn("SURVIVED " + self.mid("m.c", 5, 12, "relop", "<-><="), out)
        self.assertIn("3 killed", out)
        self.assertIn("1 unexplained survivors", out)

    def test_stillborn_in_one_mode_and_killed_in_the_other_is_killed(self):
        self.set_rules([["x <= 5", 2, "c++20"], ["x <= 5", 1, "c23"], ["x < 6", 1, None],
                        ["x < 4", 1, None], ["  ;\n", 1, None]])
        status, out, _ = self.run_main(self.two_modes())
        self.assertEqual(status, 0, out)
        self.assertIn("4 killed", out)
        self.assertIn("0 stillborn", out)

    def test_stillborn_in_every_mode_is_stillborn(self):
        self.set_rules([["x <= 5", 2, None], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])
        status, out, _ = self.run_main(self.two_modes())
        self.assertEqual(status, 0, out)
        self.assertIn("1 stillborn", out)

    def test_survived_in_one_mode_and_stillborn_in_the_other_is_a_survivor(self):
        self.set_rules([["x <= 5", 2, "c23"], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])
        status, out, _ = self.run_main(self.two_modes())
        self.assertEqual(status, 1, out)

    # -- selection -----------------------------------------------------------------

    def test_only_verified_c_and_cpp_tests_are_mutated(self):
        self.all_killed()
        self.put("v.cpp")
        self.put("e.c", "// expect: error check @ L4\nint f(int x) { return x < 5; }\n")
        self.put("r.c", "// expect: rejected undefined_identifier @ L4\nint f() { return 1 < 5; }\n")
        self.put("g.c", "// expect: golden\nint f(int x) { return x < 5; }\n")
        self.put("o.vpr", "// expect: verified\nmethod m() {}\n")
        self.put("bad.c", "no header\nint f(int x) { return x < 5; }\n")
        status, out, _ = self.run_main(self.dir)
        self.assertEqual(status, 0, out)
        self.assertIn("1 tests, 4 mutants", out)
        self.assertEqual({Path(c[1]).name for c in self.calls()}, {"v.cpp"})
        self.assertEqual({c[2] for c in self.calls()}, {"--std=c++20"})

    def test_a_directory_is_searched_recursively_and_ids_name_the_files(self):
        self.all_killed()
        self.put("a.c")
        self.put("sub/b.c")
        status, out, _ = self.run_main(self.dir, "-j", 3)
        self.assertEqual(status, 0, out)
        self.assertIn("2 tests, 8 mutants: 8 killed", out)

    def test_list_prints_the_ids(self):
        self.all_killed()
        t = self.put("a.c")
        status, out, _ = self.run_main(t, "--list")
        self.assertEqual(status, 0, out)
        for m in GOOD_MUTANTS:
            self.assertIn(f"{rt.rel(t)}:{m}\n", out)

    def test_list_does_not_start_a_run(self):
        # --list prints the ids and exits: the verifier is never called, not even for the originals
        self.all_killed()
        t = self.put("a.c")
        status, out, _ = self.run_main(t, "--list")
        self.assertEqual(status, 0, out)
        self.assertEqual(self.calls(), [])
        self.assertNotIn("mutants:", out)  # the run's summary line
        self.assertEqual(len([l for l in out.split("\n") if l.strip()]), len(GOOD_MUTANTS), out)

    def test_list_needs_no_verifier_environment(self):
        # a run loads the environment (and needs the verifier); --list does not
        self.put("a.c")
        with mock.patch.object(rt, "VERIFY_COMMAND", None), \
                mock.patch.object(rt, "load_env", side_effect=AssertionError("--list loaded the environment")):
            status, out, err = self.run_main(self.dir, "--list")
        self.assertEqual((status, err), (0, ""), out)

    def test_list_of_a_test_that_does_not_lex_is_a_failure_without_a_run(self):
        self.put("a.c", "// expect: verified\nint f(int x) { return (x < 5; }\n")
        status, out, err = self.run_main(self.dir, "--list")
        self.assertEqual(status, 1, out)
        self.assertIn("cannot lex", err)
        self.assertEqual(self.calls(), [])

    def test_nothing_to_mutate_is_a_usage_error(self):
        self.put("e.c", "// expect: error check @ L4\nint f(int x) { return x < 5; }\n")
        status, _, err = self.run_main(self.dir)
        self.assertEqual(status, 2)
        self.assertIn("no verified tests under", err)

    def test_a_missing_path_is_a_usage_error(self):
        status, _, err = self.run_main(self.dir / "nowhere")
        self.assertEqual(status, 2)
        self.assertIn("not a test file or directory", err)

    def test_a_test_that_does_not_lex_fails_the_run(self):
        self.put("a.c", "// expect: verified\nint f(int x) { return (x < 5; }\n")
        status, out, _ = self.run_main(self.dir)
        self.assertEqual(status, 1, out)
        self.assertIn("cannot lex", out)
        self.assertEqual(self.calls(), [])


    def test_a_test_with_no_killed_mutant_fails(self):
        # all survive, reviewed or not
        self.set_rules([])  # nothing is killed
        t = self.put("a.c")
        survivors = [self.mid("a.c", *m) for m in (
            (4, 12, "relop", "<-><="), (4, 14, "literal", "5->4"), (4, 14, "literal", "5->6"),
            (4, 3, "delete-stmt", "return x < 5;->;"))]
        self.equivalents.write_text("# reviewed: me\n" + "".join(f"{x}\twhy\n" for x in survivors))
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 1, out)
        self.assertIn("NO KILLED MUTANT", out)
        self.assertIn("of 4 mutants 4 survived and 0 were stillborn", out)

    def test_an_all_stillborn_test_fails(self):
        self.set_rules([["x <= 5", 2, None], ["x < 6", 2, None], ["x < 4", 2, None],
                        ["  ;\n", 2, None]])  # every mutant is rejected
        status, out, _ = self.run_main(self.put("a.c"))
        self.assertEqual(status, 1, out)
        self.assertIn("NO KILLED MUTANT", out)
        self.assertIn("of 4 mutants 0 survived and 4 were stillborn", out)

    def test_one_killed_mutant_is_enough(self):
        self.set_rules([["x <= 5", 1, None], ["x < 6", 2, None], ["x < 4", 2, None],
                        ["  ;\n", 2, None]])
        status, out, _ = self.run_main(self.put("a.c"))
        self.assertEqual(status, 0, out)
        self.assertNotIn("NO KILLED MUTANT", out)

    def test_each_test_is_judged_alone(self):
        stillborn = ["y <= 5", "y < 6", "y < 4", "y = 2", "y = 4", "  ;\n  return y", "y = 3;\n  ;"]
        self.set_rules([[t, 2, None] for t in stillborn]
                       + [["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None],
                          ["  ;\n", 1, None]])
        self.put("good.c")
        self.put("bad.c", "// expect: verified\nint g(int y)\n{\n  y = 3;\n  return y < 5;\n}\n")
        status, out, _ = self.run_main(self.dir)
        self.assertEqual(status, 1, out)
        line = out.split("NO KILLED MUTANT")[1].split("\n")[0]
        self.assertIn("bad.c", line)
        self.assertEqual(out.count("NO KILLED MUTANT"), 1)


class EnvironmentTests(RunCase):
    def test_the_shell_environment_does_not_reach_the_tests(self):
        # the cases below must give the same answer with `. build/env.sh` sourced or not
        leaked = [n for n in os.environ if n.startswith(("CERASTES_", "EDG_")) or n in ("SILICON_JAR", "Z3_EXE", "CPFE")]
        self.assertEqual(leaked, [])

    def test_a_missing_driver_is_an_environment_error(self):
        t = self.put("a.c")
        with mock.patch.object(rt, "VERIFY_COMMAND", None):
            status, _, err = self.run_main(t)
        self.assertEqual(status, 2)
        self.assertIn("CERASTES_VERIFY not set", err)
        self.assertEqual(self.calls(), [])

    def test_a_stale_build_is_an_environment_error(self):
        t = self.put("a.c")
        env_file = self.base / "env.sh"
        env_file.write_text(f'export CERASTES_VERIFY="{self.base / "fake_verify"}"\n')
        with mock.patch.object(rt, "VERIFY_COMMAND", None), \
                mock.patch.object(rt, "edg_tree_problem", return_value="mismatch"):
            status, _, err = self.run_main(t)
        self.assertEqual(status, 2)
        self.assertIn("mismatch", err)
        with mock.patch.object(rt, "VERIFY_COMMAND", None), \
                mock.patch.object(rt, "edg_tree_problem", return_value=None), \
                mock.patch.object(rt, "edg_stamp_problem", return_value="stale binary"):
            status, _, err = self.run_main(t)
        self.assertEqual(status, 2)
        self.assertIn("stale binary", err)
        self.assertEqual(self.calls(), [])

    def test_the_real_driver_comes_from_the_environment(self):
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])
        env_file = self.base / "env.sh"
        env_file.write_text(f'export CERASTES_VERIFY="{self.base / "fake_verify"}"\n')
        with mock.patch.object(rt, "VERIFY_COMMAND", None), \
                mock.patch.object(rt, "edg_tree_problem", return_value=None), \
                mock.patch.object(rt, "edg_stamp_problem", return_value=None):
            status, out, _ = self.run_main(self.put("a.c"))
        self.assertEqual(status, 0, out)



class ClauseRelationTests(unittest.TestCase):
    """The comparison that decides the direction of a contract mutant."""

    def test_the_four_relations(self):
        rel = mu.clause_relation
        self.assertEqual(rel("x >= 0", "x > 0"), "stronger")
        self.assertEqual(rel("x >= 0", "x >= -1"), "weaker")
        self.assertEqual(rel("x >= 0 && x <= 100", "x >= 0 && x <= 99"), "stronger")
        self.assertEqual(rel("a >= 0 && b >= 0", "a >= 0"), "weaker")
        self.assertEqual(rel("r == 0 || r == 1", "r == 0"), "stronger")
        self.assertEqual(rel("x >= 0", "x >= 0 || x < 0"), "weaker")
        self.assertEqual(rel("x > 0", "x < 0"), "incomparable")
        self.assertEqual(rel("x >= 0", "0 <= x"), "equal")

    def test_division_and_negation_are_modelled(self):
        self.assertEqual(mu.clause_relation("b != 0 && a / b > 1", "b != 0 || a / b > 1"), "weaker")
        self.assertEqual(mu.clause_relation("a % 2 == 0", "a % 2 != 1"), "weaker")  # -3 % 2 == -1
        self.assertEqual(mu.clause_relation("!(x > 0)", "x <= 0 && x >= -5"), "stronger")

    def test_a_clause_that_is_not_modelled_is_unknown_never_safe(self):
        self.assertEqual(mu.clause_relation("x ? 1 : 0", "x"), "unknown")
        self.assertEqual(mu.clause_relation("sizeof(x) == 4", "sizeof(x) == 8"), "unknown")
        self.assertEqual(mu.clause_relation("p->x > 0", "p->x >= 0"), "unknown")

    def test_a_name_that_is_not_defined_cannot_make_a_mutant_safe(self):
        # a call is a construct the evaluator does not know
        self.assertEqual(mu.clause_relation("f(x) > 0", "f(x) >= 0"), "unknown")


class SafeDirectionTests(RunCase):
    """Decision (owner, 2026-10-16): a contract mutant that makes the specification easier to meet
    (stronger requires, weaker ensures or check) is its own counted bucket, not a survivor to
    kill; everything else, a mutant of code included, still has to be killed or listed."""

    def program(self, requires="x >= 0 && x <= 100", ensures="r >= 0", check="x >= 0", body="return x + 1;"):
        return ("// expect: verified\n// expect: native-ok\n#include <cerastes.h>\n"
                f"int f(int x) CERASTES_REQUIRES({requires}) CERASTES_ENSURES(r, {ensures})\n"
                "{\n"
                f"  CERASTES_CHECK({check});\n"
                f"  {body}\n"
                "}\n")

    def mutants_surviving(self, text, survive):
        """Run the program with every mutant killed except those whose id has a part in `survive`."""
        t = self.put("a.c", text)
        from_ids = [m.id for m in mu.mutants_of(text, mu.display_path(t))]
        rules = []
        # the fake verifier kills a mutant unless the mutated text is one of the allowed ones
        self.allowed = []
        for m in mu.mutants_of(text, mu.display_path(t)):
            if any(part in m.id for part in survive):
                self.allowed.append(m.apply(text))
        return t, from_ids

    def run_with_survivors(self, text, survive_ids):
        t = self.put("a.c", text)
        mutants = mu.mutants_of(text, mu.display_path(t))
        keep = {m.apply(text) for m in mutants if m.id.split(":", 1)[1] in survive_ids}
        self.assertEqual(len(keep), len(survive_ids), (sorted(survive_ids), [m.id for m in mutants]))
        # a rule per mutant that must be killed: its distinguishing text is the whole mutated file
        rules = [[m.apply(text), 1, None] for m in mutants if m.apply(text) not in keep]
        rules = [[r[0], 1, None] for r in rules]
        self.set_rules(rules)
        return self.run_main(t)

    def pos(self, text, needle, line=None):
        """The `line:col:op:orig->new` suffix of the first mutant (in source order) whose id contains
        `needle`, on `line` if given."""
        ids = [m.id.split(":", 1)[1] for m in mu.mutants_of(text, "x.c")
               if needle in m.id and (line is None or m.line == line)]
        assert ids, (needle, line)
        return ids[0]

    def test_a_stronger_requires_that_survives_is_in_the_bucket(self):
        text = self.program()
        survivor = self.pos(text, "relop:>=->>")  # x >= 0 -> x > 0 in the requires
        status, out, _ = self.run_with_survivors(text, {survivor})
        self.assertEqual(status, 0, out)
        self.assertIn("1 safe-direction, 0 unexplained survivors", out)
        self.assertIn("safe-direction ", out)
        self.assertNotIn("SURVIVED", out)

    def test_it_is_reported_per_test_and_in_total(self):
        text = self.program()
        a = self.pos(text, "relop:>=->>")
        b = self.pos(text, "literal:100->99")
        status, out, _ = self.run_with_survivors(text, {a, b})
        self.assertEqual(status, 0, out)
        self.assertRegex(out, r"safe-direction \S*a\.c: 2\n")
        self.assertIn("2 safe-direction", out)

    def test_a_weaker_requires_that_survives_is_not(self):
        text = self.program()
        survivor = self.pos(text, "drop-conjunct:&& x <= 100->")
        status, out, _ = self.run_with_survivors(text, {survivor})
        self.assertEqual(status, 1, out)
        self.assertIn("SURVIVED " + mu.display_path(self.dir / "a.c") + ":" + survivor, out)
        self.assertIn("0 safe-direction, 1 unexplained survivors", out)

    def test_a_weaker_ensures_that_survives_is_in_the_bucket_a_stronger_is_not(self):
        text = self.program(ensures="r >= 0 && r <= 1000")
        weaker = self.pos(text, "drop-conjunct:&& r <= 1000->")
        status, out, _ = self.run_with_survivors(text, {weaker})
        self.assertEqual(status, 0, out)
        self.assertIn("1 safe-direction", out)
        stronger = self.pos(text, "literal:1000->999")
        status, out, _ = self.run_with_survivors(text, {stronger})
        self.assertEqual(status, 1, out)
        self.assertIn("0 safe-direction, 1 unexplained survivors", out)

    def test_a_weaker_check_that_survives_is_in_the_bucket_a_stronger_is_not(self):
        text = self.program(check="x >= 0 && x <= 100")
        weaker = self.pos(text, "literal:100->101", line=6)
        status, out, _ = self.run_with_survivors(text, {weaker})
        self.assertEqual(status, 0, out)
        self.assertIn("1 safe-direction", out)
        stronger = self.pos(text, "literal:100->99", line=6)
        status, out, _ = self.run_with_survivors(text, {stronger})
        self.assertEqual(status, 1, out)

    def test_a_mutant_of_code_is_never_in_the_bucket(self):
        text = self.program(body="return x < 5;")
        survivor = self.pos(text, "relop:<-><=")
        status, out, _ = self.run_with_survivors(text, {survivor})
        self.assertEqual(status, 1, out)
        self.assertIn("0 safe-direction, 1 unexplained survivors", out)

    def test_an_invariant_or_decreases_mutant_is_never_in_the_bucket(self):
        text = ("// expect: verified\n"
                "int f(int n) CERASTES_REQUIRES(n >= 0 && n <= 100)\n{\n  int i = 0;\n"
                "  CERASTES_INVARIANT(0 <= i && i <= n)\n  CERASTES_DECREASES(n - i)\n"
                "  while (i < n) {\n    i += 1;\n  }\n  return i;\n}\n")
        # line 5 is the invariant, line 6 the measure `n - i - 0 + 1`
        text = text.replace("CERASTES_DECREASES(n - i)", "CERASTES_DECREASES(n - i + 1)")
        for needle, line in (("relop:<=-><", 5), ("literal:0->1", 5), ("literal:1->2", 6)):
            ids = [m.id.split(":", 1)[1] for m in mu.mutants_of(text, "x.c") if needle in m.id and m.line == line]
            self.assertTrue(ids, (needle, line))
            with self.subTest(needle, line=line):
                status, out, _ = self.run_with_survivors(text, {ids[0]})
                self.assertEqual(status, 1, out)
                self.assertIn("0 safe-direction, 1 unexplained survivors", out)

    def test_a_mutant_that_does_not_change_the_meaning_is_not_in_the_bucket(self):
        text = self.program(requires="x >= 0 && x <= 100 && x < 1000")  # `x < 1000` is implied
        survivor = self.pos(text, "literal:1000->1001")
        status, out, _ = self.run_with_survivors(text, {survivor})
        self.assertEqual(status, 1, out)

    def test_a_stale_entry_for_a_bucketed_mutant_fails_the_run(self):
        text = self.program()
        survivor = self.pos(text, "relop:>=->>")
        self.equivalents.write_text("# reviewed: me\n" + mu.display_path(self.dir / "a.c") + ":" + survivor
                                    + "\tbecause\n")
        status, out, _ = self.run_with_survivors(text, {survivor})
        self.assertEqual(status, 1, out)
        self.assertIn("the safe-direction bucket covers this mutant", out)

    def test_validate_also_finds_the_stale_entry(self):
        text = self.program()
        self.put("a.c", text)
        survivor = self.pos(text, "relop:>=->>")
        self.equivalents.write_text("# reviewed: me\n" + mu.display_path(self.dir / "a.c") + ":" + survivor
                                    + "\tbecause\n")
        status, out, _ = self.run_main("--validate", self.dir)
        self.assertEqual(status, 1, out)
        self.assertIn("the safe-direction bucket covers this mutant", out)

    def test_a_safe_direction_mutant_that_is_killed_is_killed(self):
        text = self.program()
        t = self.put("a.c", text)
        mutants = mu.mutants_of(text, mu.display_path(t))
        self.set_rules([[m.apply(text), 1, None] for m in mutants])
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 0, out)
        self.assertIn("0 safe-direction", out)
        self.assertNotIn("safe-direction ", out.replace("0 safe-direction", ""))


class SafeDirectionModelTests(unittest.TestCase):
    """The safe-direction bucket only trusts the grid where it models C: every variable of the clause
    (original and mutant) a signed builtin integer parameter of the enclosing function, a linear
    clause, no `==`/`!=` flip, and for a stronger `requires` no use of the function in the file.
    Each rule has a twin that is bucketed, and a case that is not: removing a rule makes one fail."""

    def safe(self, src, needle, line=None):
        found = [m for m in mu.mutants_of(src, "x.c")
                 if needle in m.id and (line is None or m.line == line)]
        self.assertTrue(found, (needle, [m.id for m in mu.mutants_of(src, "x.c")]))
        results = {mu.is_safe_direction(m, src) for m in found}
        self.assertEqual(len(results), 1, (needle, results))
        return results.pop()

    @staticmethod
    def req(decl, clause, body="return 0;"):
        return f"{decl} CERASTES_REQUIRES({clause})\n{{\n  {body}\n}}\n"

    @staticmethod
    def ens(decl, clause, body="return 0;"):
        return f"{decl} CERASTES_ENSURES(r, {clause})\n{{\n  {body}\n}}\n"

    # (a) the types
    def test_signed_builtin_parameters_are_modelled(self):
        for decl in ("int f(int x)", "int f(const int x)", "int f(signed x)", "int f(signed char x)",
                     "int f(short x)", "int f(long x)", "int f(long long x)", "int f(long int x)",
                     "int f(signed long long x)", "int f(int const x)"):
            with self.subTest(decl):
                self.assertTrue(self.safe(self.req(decl, "x >= 1"), "relop:>=->>"))

    def test_any_other_parameter_type_is_not_modelled(self):
        # the old classifier bucketed all of these: `x >= 1` -> `x > 1` is `stronger` on the grid
        self.assertEqual(mu.clause_relation("x >= 1", "x > 1"), "stronger")
        for decl in ("int f(unsigned x)", "int f(unsigned int x)", "int f(unsigned long x)",
                     "int f(unsigned char x)", "int f(unsigned long long x)", "int f(bool x)",
                     "int f(_Bool x)", "int f(char x)", "int f(size_t x)", "int f(int8_t x)",
                     "int f(int *x)", "int f(int &x)", "int f(float x)", "int f(long double x)",
                     "int f(short long x)", "int f(int int x)"):
            with self.subTest(decl):
                self.assertFalse(self.safe(self.req(decl, "x >= 1"), "relop:>=->>"))

    def test_the_unsigned_parameter_of_another_function_does_not_matter(self):
        src = (self.req("int g(unsigned a)", "a >= 1") + self.req("int f(int a)", "a >= 1"))
        self.assertFalse(self.safe(src, "relop:>=->>", line=1))
        self.assertTrue(self.safe(src, "relop:>=->>", line=5))

    def test_a_variable_that_is_no_parameter_is_not_modelled(self):
        src = self.req("int f(int x)", "x >= 1 && g_limit > x")  # a global
        self.assertFalse(self.safe(src, "relop:>=->>"))
        src = self.req("int f(int x)", "x >= 1 && x > y")  # y is unknown
        self.assertFalse(self.safe(src, "relop:>=->>"))

    def test_one_unmodelled_parameter_in_the_clause_is_enough(self):
        src = self.req("int f(int x, unsigned y)", "x >= 1 && y >= 1")
        self.assertFalse(self.safe(src, "relop:>=->>", line=1))  # x's flip: y is in the clause
        src = self.req("int f(int x, int y)", "x >= 1 && y >= 1")
        self.assertTrue(self.safe(src, "relop:>=->>", line=1))

    def test_the_ensures_result_counts_only_for_a_signed_return_type(self):
        for ret, expected in (("int", True), ("long long", True), ("signed char", True), ("unsigned", False),
                              ("unsigned long", False), ("bool", False), ("char", False), ("size_t", False),
                              ("int *", False)):
            with self.subTest(ret):
                src = self.ens(f"{ret} f(int x)", "r <= 5")
                self.assertEqual(self.safe(src, "literal:5->6"), expected)

    def test_an_ensures_over_a_signed_parameter_and_an_unsigned_result_is_not_modelled(self):
        # `r` is in the clause; the parameter alone would be fine
        self.assertFalse(self.safe(self.ens("unsigned f(int x)", "r <= x + 5"), "literal:5->6"))
        self.assertTrue(self.safe(self.ens("unsigned f(int x)", "x <= 5"), "literal:5->6"))

    def test_a_check_over_a_signed_local_is_modelled_and_a_shadow_counts_only_in_its_scope(self):
        src = "#include <cerastes.h>\nint f(int x)\n{\n  int i = 0;\n  CERASTES_CHECK(i <= 5 && x >= 0);\n  return x;\n}\n"
        self.assertTrue(self.safe(src, "literal:5->6"))  # the local `int i` is typed
        src = "#include <cerastes.h>\nint f(int x)\n{\n  CERASTES_CHECK(x <= 5);\n  return x;\n}\n"
        self.assertTrue(self.safe(src, "literal:5->6"))
        src = ("#include <cerastes.h>\nint f(int x)\n{\n  { unsigned x = 3; (void)x; }\n  CERASTES_CHECK(x <= 5);\n"
               "  return x;\n}\n")
        self.assertTrue(self.safe(src, "literal:5->6"))  # the block-local `unsigned x` has ended: the parameter
        src = "#include <cerastes.h>\nint f(int x)\n{\n  { unsigned x = 3;\n  CERASTES_CHECK(x <= 5); }\n  return x;\n}\n"
        self.assertFalse(self.safe(src, "literal:5->6"))  # inside its scope

    def test_a_contract_of_a_bodyless_declaration_is_not_modelled(self):
        src = "int f(int x) CERASTES_REQUIRES(x >= 1);\nint g(void) { return 0; }\n"
        # no body, so no mutant is generated in it, but the macro argument is a target all the same
        found = [m for m in mu.mutants_of(src, "x.c") if "relop" in m.id]
        self.assertEqual(len(found), 1)
        self.assertFalse(mu.is_safe_direction(found[0], src))

    # (b) linearity
    def test_a_product_of_two_variables_is_not_modelled(self):
        for clause in ("x * y >= 2", "x * x >= 4", "x * (y + 1) >= 2", "x * 2 * y >= 2", "2 * x * y >= 2"):
            with self.subTest(clause):
                # the grid alone would bucket it (`>=` to `>` is stronger): only linearity rejects it
                self.assertEqual(mu.clause_relation(clause, clause.replace(">=", ">")), "stronger")
                self.assertFalse(self.safe(self.req("int f(int x, int y)", clause), "relop:>=->>"))

    def test_no_product_is_modelled_not_even_with_a_literal(self):
        # a literal coefficient is not monotone: `3 * x + y < 10` against `4 * x + y < 10` is incomparable, and
        # a grid of few values may not show it; so every `*` is `unknown` (audit A item 2)
        for clause in ("2 * x >= 2", "x * 2 >= 2", "3 * 4 + x >= 13", "x - 2 * y >= 1"):
            with self.subTest(clause):
                self.assertEqual(mu.clause_relation(clause, clause.replace(">=", ">")), "stronger")
                self.assertFalse(self.safe(self.req("int f(int x, int y)", clause), "relop:>=->>"))
        src = self.req("int f(int x, int y)", "3 * x + y < 10")
        for needle in ("literal:3->4", "literal:3->2", "literal:10->11", "relop:<-><="):
            with self.subTest(needle):
                self.assertFalse(self.safe(src, needle))
        # the twin without the coefficient is bucketed (the weaker direction of a stronger requires)
        src = self.req("int f(int x, int y)", "x + y < 10")
        self.assertTrue(self.safe(src, "literal:10->9"))

    def test_division_remainder_and_shifts_are_not_modelled(self):
        for clause in ("x / 2 >= 1", "x % 2 >= 1", "x << 1 >= 1", "x >> 1 >= 1"):
            with self.subTest(clause):
                self.assertFalse(self.safe(self.req("int f(int x)", clause), "relop:>=->>"))
        # the grid would have called the first two `stronger`
        self.assertEqual(mu.clause_relation("x / 2 >= 1", "x / 2 > 1"), "stronger")
        self.assertEqual(mu.clause_relation("x % 3 >= 1", "x % 3 > 1"), "stronger")

    def test_bit_operations_conditionals_casts_calls_and_subscripts_are_not_modelled(self):
        for clause in ("(x & 1) >= 1", "(x | 1) >= 1", "(x ^ 1) >= 1", "~x >= 1", "(x > 0 ? 1 : 2) >= 1",
                       "(long)x >= 1", "(unsigned)x >= 1", "abs(x) >= 1", "x[0] >= 1", "x++ >= 1"):
            with self.subTest(clause):
                self.assertFalse(self.safe(self.req("int f(int x)", clause), "relop:>=->>"))

    def test_an_unsigned_or_hex_literal_is_not_modelled(self):
        for clause in ("x >= 1u", "x >= 1U", "x >= 1ul", "x >= 0x1", "x >= 1.0"):
            with self.subTest(clause):
                self.assertFalse(self.safe(self.req("int f(int x)", clause), "relop:>=->>"))
        self.assertTrue(self.safe(self.req("int f(int x)", "x >= 1L"), "relop:>=->>"))  # signed suffix

    # (c) equality flips
    def test_an_equality_flip_is_never_bucketed(self):
        src = self.ens("int f(int x)", "r == 1 && r == 2")  # unsatisfiable: the flips are `weaker`
        flips = [m for m in mu.mutants_of(src, "x.c") if m.op == "relop" and m.original in ("==", "!=")]
        self.assertEqual(len(flips), 2)
        # the grid says `weaker` for the flip: the old classifier bucketed it
        self.assertEqual(mu.clause_relation("r == 1 && r == 2", "r != 1 && r == 2"), "weaker")
        for m in flips:
            self.assertFalse(mu.is_safe_direction(m, src), m.id)

    def test_other_mutants_of_a_clause_with_equality_are_still_bucketed(self):
        src = self.ens("int f(int x)", "r < 5 || r == 2")
        self.assertTrue(self.safe(src, "relop:<-><="))  # weaker
        self.assertTrue(self.safe(self.ens("int f(int x)", "r >= 0 && r == 2"), "drop-conjunct:&& r == 2->"))

    # (d) callers
    def test_a_stronger_requires_with_a_caller_in_the_file_is_not_bucketed(self):
        base = self.req("int f(int x)", "x >= 1")
        self.assertTrue(self.safe(base, "relop:>=->>"))
        for caller in ("int g(int y) { return f(y); }\n",  # a call
                       "int g(int y) { int (*p)(int) = f; return p(y); }\n",  # the address
                       "int g(int y) CERASTES_ENSURES(r, r == f(y)) { return y; }\n"):  # a contract
            with self.subTest(caller):
                self.assertFalse(self.safe(base + caller, "relop:>=->>", line=1))

    def test_a_recursive_call_is_a_caller(self):
        src = self.req("int f(int x)", "x >= 1", body="return x > 1 ? f(x - 1) : 1;")
        self.assertFalse(self.safe(src, "relop:>=->>", line=1))

    def test_a_caller_of_another_function_does_not_matter(self):
        src = (self.req("int f(int x)", "x >= 1") + self.req("int ff(int x)", "x >= 1")
               + "int g(int y) { return ff(y); }\n")
        self.assertTrue(self.safe(src, "relop:>=->>", line=1))  # f has none (ff is another name)
        self.assertFalse(self.safe(src, "relop:>=->>", line=5))  # ff has one

    def test_a_name_in_a_comment_or_a_string_is_no_caller(self):
        src = (self.req("int f(int x)", "x >= 1") + "// f(3)\n/* f(4) */\nint g(int y) { return 0; }\n"
               + 'const char *s = "f(5)";\n')
        self.assertTrue(self.safe(src, "relop:>=->>", line=1))

    def test_a_weaker_ensures_with_a_caller_in_the_file_is_not_bucketed(self):
        # a caller may rely on the postcondition that the mutant weakens
        base = self.ens("int f(int x)", "r >= 0 && r <= 5")
        self.assertTrue(self.safe(base, "drop-conjunct:&& r <= 5->", line=1))  # no caller: bucketed
        for caller in ("int g(int y) { return f(y); }\n",
                       "int g(int y) { int (*p)(int) = f; return p(y); }\n",
                       "int g(int y) CERASTES_ENSURES(r, r == f(y)) { return y; }\n"):
            with self.subTest(caller):
                self.assertFalse(self.safe(base + caller, "drop-conjunct:&& r <= 5->", line=1))
                self.assertFalse(self.safe(base + caller, "literal:5->6", line=1))

    def test_a_caller_does_not_matter_for_a_weaker_check(self):
        # a `check` has no callers: rule (d) is about `requires` and `ensures`
        src = ("#include <cerastes.h>\nint f(int x)\n{\n  CERASTES_CHECK(x >= 0 && x <= 5);\n  return x;\n}\n"
               "int g(int y) { return f(y); }\n")
        self.assertTrue(self.safe(src, "literal:5->6", line=4))


class TriageRuleTests(unittest.TestCase):
    """The tightened bucket (S3, the triage session): `assert(e);` as a `check`, Python's reading of `!` and of
    chained comparisons, products, a dropped guard (not a reason to keep a mutant out), and uses of the function in a `#define`
    body, a default argument or an initializer.  Each rule has a case that must be bucketed and one that must
    not; removing the rule fails one of them."""

    def safe(self, src, needle, line=None):
        found = [m for m in mu.mutants_of(src, "x.c")
                 if needle in m.id and (line is None or m.line == line)]
        self.assertTrue(found, (needle, [m.id for m in mu.mutants_of(src, "x.c")]))
        results = {mu.is_safe_direction(m, src) for m in found}
        self.assertEqual(len(results), 1, (needle, results))
        return results.pop()

    # -- assert(e); is a check (decision 0015) ----------------------------------------------------------

    @staticmethod
    def asrt(clause, decl="int f(int x, int y)", before="", after=""):
        return f"#include <assert.h>\n{decl}\n{{\n{before}  assert({clause});\n{after}  return x;\n}}\n"

    def test_a_weaker_assert_argument_is_bucketed(self):
        src = self.asrt("x >= 0 && x <= 5")
        self.assertTrue(self.safe(src, "literal:5->6"))
        self.assertTrue(self.safe(src, "drop-conjunct:&& x <= 5->"))
        self.assertTrue(self.safe(src, "drop-conjunct:x >= 0 &&->"))
        self.assertTrue(self.safe(src, "swap-logic:&&->||"))

    def test_a_stronger_assert_argument_is_not_bucketed(self):
        src = self.asrt("x >= 0 && x <= 5")
        self.assertFalse(self.safe(src, "literal:5->4"))
        self.assertFalse(self.safe(src, "relop:<=-><"))
        self.assertFalse(self.safe(src, "relop:>=->>"))
        self.assertFalse(self.safe(src, "literal:0->1"))
        self.assertFalse(self.safe(self.asrt("x >= 0 || x <= 5"), "swap-logic:||->&&"))

    def test_an_assert_in_a_branch_or_after_an_else_is_still_a_check(self):
        for before, after in (("  if (y)\n  ", ""), ("  if (y) {\n  } else\n  ", ""), ("  { ", "  }\n"),
                              ("  do ", "  while (0);\n")):
            with self.subTest(before):
                src = self.asrt("x <= 5", before=before, after=after)
                self.assertTrue(self.safe(src, "literal:5->6"))

    def test_an_assert_equality_flip_is_never_bucketed(self):
        src = self.asrt("x == 1 && x == 2")  # unsatisfiable: the flips are `weaker` on the grid
        self.assertFalse(self.safe(src, "relop:==->!=", line=4))

    def test_only_the_assert_macro_is_a_check(self):
        for name in ("static_assert", "my_assert", "assert_that", "assertx", "_assert", "CERASTES_ASSERT"):
            with self.subTest(name):
                src = f"#include <assert.h>\nint f(int x, int y)\n{{\n  {name}(x <= 5);\n  return x;\n}}\n"
                self.assertFalse(self.safe(src, "literal:5->6"))
        # the twin: `assert` itself
        self.assertTrue(self.safe(self.asrt("x <= 5"), "literal:5->6"))

    def test_an_assert_that_is_not_a_statement_is_not_a_check(self):
        for stmt in ("(assert(x <= 5));", "y = assert(x <= 5);", "return assert(x <= 5);", "assert(x <= 5), y++;",
                     "assert(x <= 5) + 1;"):
            with self.subTest(stmt):
                src = f"#include <assert.h>\nint f(int x, int y)\n{{\n  {stmt}\n  return x;\n}}\n"
                found = [m for m in mu.mutants_of(src, "x.c") if "literal:5->6" in m.id]
                self.assertTrue(found)
                self.assertFalse(any(mu.is_safe_direction(m, src) for m in found), stmt)

    def test_an_impure_assert_argument_is_not_a_check(self):
        for clause in ("x <= 5 && g(y) == 1", "x++ <= 5", "--x <= 5", "(y = x) <= 5", "(y += x) <= 5", "(y, x) <= 5",
                       "x <= 5 && (y <<= 1)"):
            with self.subTest(clause):
                src = self.asrt(clause)
                found = [m for m in mu.mutants_of(src, "x.c") if "literal:5->6" in m.id]
                self.assertTrue(found)
                self.assertFalse(any(mu.is_safe_direction(m, src) for m in found), clause)

    def test_an_assert_argument_must_be_modelled_like_a_check(self):
        # a message, an unsigned or unknown variable, a product, a division, a local that may shadow
        for clause, decl in (('x <= 5 && "msg"', "int f(int x, int y)"), ("x <= 5", "int f(unsigned x, int y)"),
                             ("x <= 5 && z > 0", "int f(int x, int y)"), ("x * y <= 5", "int f(int x, int y)"),
                             ("x / y <= 5", "int f(int x, int y)"), ("x <= 5", "int f(long long *x, int y)")):
            with self.subTest(clause, decl=decl):
                self.assertFalse(self.safe(self.asrt(clause, decl=decl), "literal:5->6"))
        shadow = ("#include <assert.h>\nint f(int x)\n{\n  { unsigned x = 3; (void)x; }\n  assert(x <= 5);\n"
                  "  return x;\n}\n")
        self.assertTrue(self.safe(shadow, "literal:5->6"))  # the `unsigned x` has ended: the parameter
        shadow = "#include <assert.h>\nint f(int x)\n{\n  { unsigned x = 3;\n  assert(x <= 5); }\n  return x;\n}\n"
        self.assertFalse(self.safe(shadow, "literal:5->6"))  # inside its scope
        self.assertTrue(self.safe("#include <assert.h>\nint f(int x)\n{\n  assert(x <= 5);\n  return x;\n}\n",
                                  "literal:5->6"))

    def test_an_assert_needs_no_caller_check(self):
        # like a `check`, an assert has no callers: a call of the function does not matter
        src = self.asrt("x <= 5") + "int g(int a) { return f(a, 1); }\n"
        self.assertTrue(self.safe(src, "literal:5->6", line=4))

    # -- Python's reading of `!` and of comparisons (audit A item 1) --------------------------------------

    def test_c_semantics_ok_table(self):
        ok = ["x < 1", "x < y && y < 3", "x < y || y < 3 && x > 0", "(x < y) < 1", "(x < y) == (y < 1)", "!(x < 1)",
              "!x && y", "x && !y", "!!(x < 1) && y", "!(x < 1) || !(y < 2)", "(x && y) && z", "!(x && y)",
              "((x && y)) && z", "!((x && y))", "((x && y))", "(((x && y))) || z", "((x < 1)) == ((y < 1))",
              "x + 1 < y - 2", "- 3 < x", "(x < 1)", "((x && y))", "x"]
        bad = ["x < y < 1", "x <= y < 1", "x == y == 1", "y == x > 0", "x < y == 1", "x != y < 3 && z",
               "!y < 1", "!(y) < 1", "!x == 1", "!x + 1", "!(x) - 1", "!(x < 1) == 0", "!", "x && !",
               "(x && y) == 1", "(x || y) < 3", "1 + (x && y)", "(x && y) + 1", "- (x && y)", "f(x && y)",
               "x < (y || z)", "(x < 1", "x < 1)",
               "((x && y)) == 1", "(((x && y))) + 1 > 1", "-((x && y))", "f((x && y))", "1 + ((x || y))",
               "(((x && y))) < 3"]
        for clause in ok:
            with self.subTest(clause):
                self.assertTrue(mu.c_semantics_ok(mu.lex(clause)), clause)
        for clause in bad:
            with self.subTest(clause):
                self.assertFalse(mu.c_semantics_ok(mu.lex(clause)), clause)

    def test_a_clause_with_a_chain_or_a_loose_not_is_unknown(self):
        for original, mutant in (("x < y < 1", "x < y < 2"), ("!y < 1", "!y < 2"), ("y == x > 0", "y == x > 1"),
                                 ("(x && y) == 1", "(x && y) == 2")):
            with self.subTest(original):
                self.assertEqual(mu.clause_relation(original, mutant), "unknown")
                self.assertFalse(mu.clause_is_modelled(original, frozenset({"x", "y"})))

    def test_such_a_clause_is_never_bucketed_in_a_contract(self):
        for clause, needle in (("x < y < 5", "literal:5->4"), ("!y < 5", "literal:5->6"),
                               ("y == x > 0", "literal:0->1"), ("(x && y) >= 1", "literal:1->2")):
            with self.subTest(clause):
                # `requires`, the stronger direction: the grid alone calls each of these `stronger` (and the
                # checks before this change bucketed them), but C reads `x < y < 5` as `(x < y) < 5`, etc.
                src = f"int f(int x, int y) CERASTES_REQUIRES({clause})\n{{\n  return 0;\n}}\n"
                found = [m for m in mu.mutants_of(src, "x.c") if needle in m.id]
                self.assertTrue(found)
                self.assertFalse(any(mu.is_safe_direction(m, src) for m in found), clause)

    def test_a_logic_group_in_two_brackets_is_still_a_logic_group(self):
        # audit round 1: `((x && r)) >= 1` is `(x != 0 && r != 0) >= 1` in C, not `x and r >= 1`
        src = "int f(int x, int y) CERASTES_ENSURES(r, ((x && r)) >= 1)\n{\n  return x;\n}\n"
        found = [m for m in mu.mutants_of(src, "x.c") if "drop-conjunct:x &&->" in m.id]
        self.assertEqual(len(found), 1)
        self.assertFalse(mu.is_safe_direction(found[0], src))
        # the twin with one pair of brackets round a non-logic group is as before
        src = "int f(int x, int y) CERASTES_ENSURES(r, ((x >= 1)) && r >= 1)\n{\n  return x;\n}\n"
        self.assertTrue(self.safe(src, "drop-conjunct:((x >= 1)) &&->"))

    def test_the_forms_where_python_and_c_agree_are_still_bucketed(self):
        src = "int f(int x, int y) CERASTES_REQUIRES(x >= 0 && !(y < 3))\n{\n  return 0;\n}\n"
        self.assertTrue(self.safe(src, "relop:<-><="))  # `!(y <= 3)` is stronger
        src = "int f(int x, int y) CERASTES_REQUIRES((x < y) >= 1)\n{\n  return 0;\n}\n"
        self.assertTrue(self.safe(src, "relop:>=->>"))
        src = "int f(int x, int y) CERASTES_REQUIRES(!y && x >= 1)\n{\n  return 0;\n}\n"
        self.assertTrue(self.safe(src, "relop:>=->>"))

    # -- the guard of a dropped conjunct (audit A item 3, decision 0010 item 11) ------------------------------

    @staticmethod
    def ens(*clauses, decl="int f(int x)", body="return x;"):
        return decl + "".join(f" CERASTES_ENSURES(r, {c})" for c in clauses) + "\n{\n  " + body + "\n}\n"

    def test_a_dropped_guard_does_not_keep_a_mutant_out_of_the_bucket(self):
        # owner, 2026-10-21 ("verifier-checked"): whether the mutated clause is well-defined is not the bucket's
        # business; a surviving mutant has passed cerastes' own well-definedness check of contract arithmetic
        # (decision 0010 item 11, pinned by the guard_dropped_* must-fail tests).  `r >= 0` may be the guard
        # of `r + 1`; dropping it is still the weaker direction.
        src = self.ens("r >= 0 && r + 1 > -5")
        self.assertTrue(self.safe(src, "drop-conjunct:r >= 0 &&->"))
        src = self.ens("r >= -10 && r + 1 > -5")
        self.assertTrue(self.safe(src, "drop-conjunct:&& r + 1 > -5->"))  # the arithmetic itself dropped: weaker
        self.assertTrue(self.safe(self.ens("r >= 0 && r > -5"), "drop-conjunct:r >= 0 &&->"))

    def test_a_swapped_logic_operator_with_arithmetic_in_a_later_clause_is_bucketed(self):
        src = ("#include <cerastes.h>\nint f(int x)\n{\n  CERASTES_CHECK(x >= 0 && x <= 5);\n"
               "  CERASTES_CHECK(x + 1 <= 6);\n  return x;\n}\n")
        self.assertTrue(self.safe(src, "swap-logic:&&->||", line=4))
        later = self.ens("r >= 0 && r > -5", "r + 1 > -5")
        self.assertTrue(self.safe(later, "drop-conjunct:r >= 0 &&->"))

    def test_the_guard_rule_is_gone(self):
        self.assertFalse(hasattr(mu, "may_be_undefined"))
        self.assertFalse(hasattr(mu, "guard_texts"))

    def test_the_other_mutants_of_a_clause_with_arithmetic_are_still_bucketed(self):
        # the rule is about a guard removed by a dropped conjunct or a swapped operator
        src = self.ens("r >= -10 && r + 1 > -5")
        self.assertTrue(self.safe(src, "literal:5->6"))  # `r + 1 > -6` is weaker
        self.assertFalse(self.safe(src, "literal:5->4"))  # `r + 1 > -4` is stronger: not the safe direction

    # -- uses of the function (audit A item 4) -----------------------------------------------------------------

    @staticmethod
    def requires_f(extra="", prefix=""):
        return prefix + "int f(int x) CERASTES_REQUIRES(x >= 1)\n{\n  return x;\n}\n" + extra

    def test_a_use_in_a_define_body_or_a_default_argument_or_an_initializer_is_a_caller(self):
        for extra in ("#define CALL f(1)\n", "#define CALL \\\n  f(1)\n", "#define ADDR f\n", "#define f_ f\n",
                      "int g(int a = f(1)) { return a; }\n", "int v = f(2);\n", "int (*table[])(int) = { f };\n",
                      "#define f(a) a\n", "int g(int a) { return a; }\n#define CALL(a) g(f(a))\n"):
            with self.subTest(extra):
                src = self.requires_f(extra)
                self.assertTrue(mu.has_caller(src, "f"), extra)
                self.assertFalse(self.safe(src, "relop:>=->>", line=1), extra)

    def test_a_define_before_the_function_is_a_use_too(self):
        src = self.requires_f(prefix="#define CALL f(1)\n")
        self.assertFalse(self.safe(src, "relop:>=->>", line=2))

    def test_the_declaration_itself_is_no_caller(self):
        # (the contract of a declaration without a body has no signature: its mutant is never bucketed)
        prototype = "int f(int x) CERASTES_REQUIRES(x >= 1);\nint f(int x)\n{\n  return x;\n}\n"
        self.assertFalse(mu.has_caller(prototype, "f"))
        for src in (self.requires_f(),
                    "int f(int x);\n" + self.requires_f(),
                    "static int f(int x) CERASTES_REQUIRES(x >= 1)\n{\n  return x;\n}\n",
                    "int *f(int x) CERASTES_REQUIRES(x >= 1)\n{\n  return 0;\n}\n",
                    "namespace n {\nint f(int x) CERASTES_REQUIRES(x >= 1)\n{\n  return x;\n}\n}\n",
                    'extern "C" {\nint f(int x) CERASTES_REQUIRES(x >= 1)\n{\n  return x;\n}\n}\n',
                    self.requires_f("// f(3)\n/* f(4) */\n#define G g(1)\n#include <f.h>\n#include \"f.h\"\n"
                                    'const char *s = "f(5)";\n')):
            with self.subTest(src):
                self.assertFalse(mu.has_caller(src, "f"), src)
                self.assertTrue(self.safe(src, "relop:>=->>"), src)

    def test_a_call_in_a_body_or_a_contract_is_still_a_caller(self):
        for extra in ("int g(int y) { return f(y); }\n", "int g(int y) CERASTES_ENSURES(r, r == f(y)) { return y; }\n",
                      "int g(int y) { int (*p)(int) = f; return p(y); }\n"):
            with self.subTest(extra):
                self.assertTrue(mu.has_caller(self.requires_f(extra), "f"))

    def test_a_directive_that_does_not_lex_counts_everything_as_a_use(self):
        # fail closed: an apostrophe in an `#error` line is no character literal to the preprocessor, but the lexer
        # of this script cannot tell, so no name is known to be unused
        src = self.requires_f("#error don't\n")
        self.assertEqual(mu.lex(src)[0].text, "int")  # the plain lexer skips the directive
        self.assertTrue(mu.has_caller(src, "f"))
        self.assertTrue(mu.has_caller(src, "anything_else"))
        self.assertFalse(self.safe(src, "relop:>=->>", line=1))

    def test_the_identifiers_of_a_directive_are_lexed_without_changing_the_plain_tokens(self):
        src = "#define F(a) a < 3\n#include <x.h>\nint f(int x);\n"
        self.assertEqual([t.text for t in mu.lex(src)], ["int", "f", "(", "int", "x", ")", ";"])
        self.assertEqual([t.text for t in mu.lex(src, preprocessor=True)],
                         ["define", "F", "(", "a", ")", "a", "<", "3", "int", "f", "(", "int", "x", ")", ";"])
        src = "#define CALL \\\n  f(1)\nint g;\n"
        self.assertEqual([t.text for t in mu.lex(src, preprocessor=True)],
                         ["define", "CALL", "f", "(", "1", ")", "int", "g", ";"])
        with self.assertRaises(mu.LexError):
            mu.lex("a \\\n b")  # a backslash-newline outside a directive is still an error

    # -- read once per source (speed) -------------------------------------------------------------------------

    def test_each_source_is_read_once_not_once_per_mutant(self):
        src = "#include <cerastes.h>\n" \
              "int f(int x) CERASTES_REQUIRES(x >= 1 && x <= 100) CERASTES_ENSURES(r, r >= 0 && r <= 1000)\n" \
              "{\n  CERASTES_CHECK(x >= 0 && x <= 5);\n  return x;\n}\n"
        mutants = mu.mutants_of(src, "x.c")
        self.assertGreater(len(mutants), 10)
        mu._function_signatures.cache_clear()
        mu._used_names.cache_clear()
        with mock.patch.object(mu, "function_bodies", wraps=mu.function_bodies) as spy:
            for m in mutants:
                mu.is_safe_direction(m, src)
        # one call for the signatures and one for the declarators of `has_caller`, however many mutants
        self.assertLessEqual(spy.call_count, 2)

    def test_a_clause_is_compiled_once_not_once_per_grid_point(self):
        import builtins
        with mock.patch.object(builtins, "compile", wraps=builtins.compile) as spy:
            self.assertEqual(mu.clause_relation("a >= 0 && b >= 0 && c >= 0", "a >= 0 && b >= 0"), "weaker")
        self.assertEqual(spy.call_count, 2)  # the original and the mutant

    def test_a_grid_that_is_too_big_is_unknown(self):
        names = " && ".join(f"v{i} > {i}" for i in range(12))
        self.assertEqual(mu.clause_relation(names, names.replace("v0 > 0", "v0 > 1")), "unknown")


class AssertDeletionTests(RunCase):
    """Decision 0015: deleting an `assert(e);` only removes a check, so such a mutant that survives
    is in the safe-direction bucket (a correct program a sound verifier must accept).  Every other
    deleted statement, a call of `abort` included, is still killed or listed."""

    SRC = ("// expect: verified\n"
           "#include <assert.h>\n"
           "int f(int x)\n"
           "{\n"
           "  assert(x > 0);\n"
           "  x = x + 1;\n"
           "  return x;\n"
           "}\n")

    def safe(self, src, needle):
        found = [m for m in mu.mutants_of(src, "x.c") if "delete-stmt" in m.id and needle in m.id]
        self.assertEqual(len(found), 1, (needle, [m.id for m in mu.mutants_of(src, "x.c")]))
        return mu.is_safe_direction(found[0], src)

    def test_a_deleted_assert_is_safe_direction(self):
        self.assertTrue(self.safe(self.SRC, "assert(x > 0);"))

    def test_an_assert_with_a_message_or_nested_parentheses_is_safe_direction(self):
        for stmt in ('assert(x > 0 && "message (with parentheses)");', "assert((x > 0) == (x > 1));",
                     "assert (x > 0);", "assert(x >= 0 && x != 3 && x <= 100);"):
            with self.subTest(stmt):
                src = self.SRC.replace("assert(x > 0);", stmt)
                self.assertTrue(self.safe(src, "assert"), stmt)

    def test_other_deleted_statements_are_not_safe_direction(self):
        for stmt in ("x = x + 1;", "abort();", "exit(1);", "fail();", "return x;", "x++;"):
            with self.subTest(stmt):
                src = self.SRC.replace("assert(x > 0);", stmt)
                found = [m for m in mu.mutants_of(src, "x.c") if m.op == "delete-stmt"]
                self.assertTrue(found)
                for m in found:
                    self.assertFalse(mu.is_safe_direction(m, src), m.id)

    def test_a_statement_that_only_starts_with_an_assert_is_not_safe_direction(self):
        # the second operand of the comma has an effect that the deletion would also remove
        for stmt in ("assert(x > 0), x++;", "assert(x > 0) + 1;", "my_assert(x > 0);",
                     "assert_that(x > 0);", "(assert(x > 0));", "assert;", "assert x;"):
            with self.subTest(stmt):
                src = self.SRC.replace("assert(x > 0);", stmt)
                found = [m for m in mu.mutants_of(src, "x.c") if m.op == "delete-stmt"
                         and m.original.startswith(stmt[:6])]
                for m in found:
                    self.assertFalse(mu.is_safe_direction(m, src), m.id)

    def test_an_assert_with_a_call_or_an_effect_is_not_safe_direction(self):
        # `checked(x)` may end the program (exit) unless x > 0: deleting the assert loses what
        # follows from it, and the mutant can fail to verify: it is not the safe direction
        for stmt in ("assert(g(x, (1)));", "assert(checked(x) == 1);", "assert(x++ > 0);",
                     "assert(--x > 0);", "assert((x = 1) > 0);", "assert((x += 1) > 0);",
                     "assert((x, 1));", "assert(x <<= 1);", "assert(sizeof(x) > 0);"):
            with self.subTest(stmt):
                src = self.SRC.replace("assert(x > 0);", stmt)
                (m,) = [m for m in mu.mutants_of(src, "x.c")
                        if m.op == "delete-stmt" and m.original.startswith(stmt[:12])]
                self.assertFalse(mu.is_safe_direction(m, src), stmt)

    def test_comparison_operators_with_an_equals_sign_are_not_assignments(self):
        for stmt in ("assert(x == 1);", "assert(x != 1);", "assert(x <= 1);", "assert(x >= 1);"):
            with self.subTest(stmt):
                src = self.SRC.replace("assert(x > 0);", stmt)
                (m,) = [m for m in mu.mutants_of(src, "x.c")
                        if m.op == "delete-stmt" and m.original == stmt]
                self.assertTrue(mu.is_safe_direction(m, src), stmt)

    def test_a_deleted_goto_is_not_safe_direction(self):
        src = "int f(int x)\n{\n  if (x) goto out;\n  x = 1;\n  out: return x;\n}\n"
        (m,) = [m for m in mu.mutants_of(src, "x.c") if m.original == "goto out;"]
        self.assertFalse(mu.is_safe_direction(m, src))

    def run_with_survivors(self, text, survive):
        t = self.put("a.c", text)
        mutants = mu.mutants_of(text, mu.display_path(t))
        keep = {m.apply(text) for m in mutants if any(part in m.id for part in survive)}
        self.set_rules([[m.apply(text), 1, None] for m in mutants if m.apply(text) not in keep])
        return self.run_main(t)

    def test_a_surviving_deleted_assert_is_counted_in_the_bucket_not_unexplained(self):
        status, out, _ = self.run_with_survivors(self.SRC, ["delete-stmt:assert(x > 0);->;"])
        self.assertEqual(status, 0, out)
        self.assertIn("1 safe-direction, 0 unexplained survivors", out)
        self.assertNotIn("SURVIVED", out)

    def test_a_surviving_deleted_abort_is_an_unexplained_survivor(self):
        src = self.SRC.replace("assert(x > 0);", "abort();")
        status, out, _ = self.run_with_survivors(src, ["delete-stmt:abort();->;"])
        self.assertEqual(status, 1, out)
        self.assertIn("SURVIVED", out)
        self.assertIn("0 safe-direction", out)

    def test_a_killed_deleted_assert_is_killed(self):
        status, out, _ = self.run_with_survivors(self.SRC, [])
        self.assertEqual(status, 0, out)
        self.assertIn("0 safe-direction, 0 unexplained survivors", out)


class ZeroTargetTests(RunCase):
    """A test or a function with nothing to mutate is a failure (item 13)."""

    def test_a_function_without_a_target_fails_validation(self):
        t = self.put("a.c", "// expect: verified\nint f(int x)\n{\n  return x < 5;\n}\n"
                            "void empty(void)\n{\n}\n")
        status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 1, out)
        self.assertIn("the body of `empty` has no mutation target", out)
        self.assertNotIn("the body of `f`", out)

    def test_a_test_without_a_function_fails_validation(self):
        t = self.put("a.c", "// expect: verified\nint x = 1 < 2;\nstruct s { int a; };\n")
        status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 1, out)
        self.assertIn("no function body found", out)

    def test_a_test_that_yields_no_mutant_is_named_even_when_others_do(self):
        # the total is not zero (a.c has mutants), so only a per-test check notices b.c
        self.put("a.c")
        self.put("b.c", "// expect: verified\nvoid empty(void)\n{\n}\n")
        status, out, _ = self.run_main("--validate", self.dir)
        self.assertEqual(status, 1, out)
        self.assertIn(f"{rt.rel(self.dir / 'b.c')}: no mutant is generated for this test", out)
        self.assertNotIn(f"{rt.rel(self.dir / 'a.c')}: no mutant", out)
        # and the full run refuses it before it runs the verifier
        status, out, _ = self.run_main(self.dir)
        self.assertEqual(status, 1, out)
        self.assertIn("no mutant is generated for this test", out)
        self.assertEqual(self.calls(), [])

    def test_the_full_run_refuses_it_too(self):
        t = self.put("a.c", "// expect: verified\nint f(int x)\n{\n  return x < 5;\n}\n"
                            "void empty(void)\n{\n}\n")
        status, out, _ = self.run_main(t)
        self.assertEqual(status, 1, out)
        self.assertEqual(self.calls(), [])

    def test_a_function_with_mutants_in_every_body_passes(self):
        t = self.put("a.c", "// expect: verified\nint f(int x) noexcept\n{\n  return x < 5;\n}\n"
                            "auto g(int x) -> int\n{\n  return x + 1;\n}\n")
        status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 0, out)


class ValidateTests(RunCase):
    def test_validate_generates_and_never_runs_the_verifier(self):
        t = self.put("a.c")
        with mock.patch.object(rt, "VERIFY_COMMAND", None):  # no driver needed
            status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 0, out)
        self.assertIn("1 tests, 4 mutants generated, 0 reviewed equivalents", out)
        self.assertEqual(self.calls(), [])

    def test_validate_checks_the_equivalence_list(self):
        t = self.put("a.c")
        self.equivalents.write_text("# reviewed: me\n" + self.mid("a.c", 4, 12, "relop", "<-><=")
                                    + "\twhy\n")
        status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 0, out)
        self.assertIn("1 reviewed equivalents", out)
        self.equivalents.write_text("# reviewed: me\n" + self.mid("a.c", 9, 9, "relop", "<-><=")
                                    + "\twhy\n")
        status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 1, out)
        self.assertIn("no such mutant is generated", out)
        self.equivalents.write_text("garbage\n")
        status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 1, out)

    def test_validate_fails_on_a_test_that_does_not_lex(self):
        self.put("a.c", "// expect: verified\nint f() { return 1 < (2; }\n")
        status, out, _ = self.run_main("--validate", self.dir)
        self.assertEqual(status, 1, out)
        self.assertIn("cannot lex", out)

    def test_validate_fails_when_nothing_is_generated(self):
        self.put("a.c", "// expect: verified\n")
        status, out, _ = self.run_main("--validate", self.dir)
        self.assertEqual(status, 1, out)
        self.assertIn("an empty set must not pass", out)

    def test_validate_fails_on_a_mutant_equal_to_its_source(self):
        t = self.put("a.c")
        real = mu.mutants_of

        def identical(src, path):
            return [mu.Mutant(path, 1, 1, "relop", "<", "<", 0, 0, "")]
        with mock.patch.object(mu, "mutants_of", identical):
            status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 1, out)
        self.assertIn("identical to the original", out)
        self.assertTrue(callable(real))

    def test_validate_fails_on_a_generated_id_twice(self):
        t = self.put("a.c")

        def twice(src, path):
            m = mu.Mutant(path, 1, 1, "relop", "<", "<=", 0, 0, "x")
            return [m, m]
        with mock.patch.object(mu, "mutants_of", twice):
            status, out, _ = self.run_main("--validate", t)
        self.assertEqual(status, 1, out)
        self.assertIn("generated twice", out)

    def test_validate_with_no_verified_tests_passes_only_while_the_tree_has_none(self):
        empty = self.base / "tree"
        (empty / "tests").mkdir(parents=True)
        (empty / "doc/modules/ROOT/examples").mkdir(parents=True)
        with mock.patch.object(mu, "ROOT", empty), mock.patch.object(rt, "ROOT", empty):
            status, out, _ = self.run_main("--validate", equivalents=False)
            self.assertEqual(status, 0, out)
            self.assertIn("no verified tests to mutate yet", out)
            (empty / "tests/scalar").mkdir()
            (empty / "tests/scalar/a.c").write_text(GOOD.replace(
                "verified\n", "verified\n// expect: native-ok\n// mode: c23, c++20\n"))
            (empty / "tests/other").mkdir()
            status, out, _ = self.run_main("--validate", empty / "tests/other", equivalents=False)
            self.assertEqual(status, 1, out)  # a verified test exists; the selection is empty
            status, out, _ = self.run_main("--validate", equivalents=False)
            self.assertEqual(status, 0, out)  # the default path now finds it
            self.assertIn("mutants generated", out)

    def test_validate_with_an_explicit_missing_path_is_a_usage_error(self):
        status, _, err = self.run_main("--validate", self.dir / "nowhere")
        self.assertEqual(status, 2)

    def test_the_default_path_is_tests_scalar(self):
        self.assertEqual(mu.DEFAULT_PATHS, ("tests/scalar",))
        self.assertEqual(mu.EQUIVALENT_FILE, Path("tests") / "mutants-equivalent.txt")

    def test_the_real_tree_validates(self):
        # the check.sh step: whatever tests/scalar holds generates well-formed mutants
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            status = mu.main(["--validate"])
        self.assertEqual(status, 0, out.getvalue() + err.getvalue())


class ProgressTests(RunCase):
    """One line per finished verifier run goes to stderr, flushed, as soon as the run finishes: a run that a time
    cap stops still leaves its outcomes in a log.  Stdout (the report) is unchanged."""

    LINE = re.compile(r"^mutate: \[(\d+)/(\d+)\] (.+) \[(\S+)\]: (killed|survived|stillborn|tool failure|verified|"
                      r"does not verify|rejected)$")

    def lines(self, err):
        out = []
        for line in err.splitlines():
            m = self.LINE.match(line)
            self.assertIsNotNone(m, line)
            out.append(m)
        return out

    def test_one_line_per_run_with_the_outcome(self):
        t = self.put("a.c")
        # a different status for each mutant: killed, stillborn, a tool failure, and a survivor
        self.set_rules([["x <= 5", 1, None], ["x < 6", 2, None], ["x < 4", 3, None]])
        status, out, err = self.run_main(t)
        self.assertEqual(status, 3, out)
        lines = self.lines(err)
        self.assertEqual(len(lines), 5)  # the original and four mutants
        originals = [m for m in lines if m.group(3).endswith(" (original)")]
        self.assertEqual(len(originals), 1)
        self.assertEqual((originals[0].group(1), originals[0].group(2), originals[0].group(5)), ("1", "1", "verified"))
        self.assertIn(rt.rel(t), originals[0].group(3))
        prefix = rt.rel(t) + ":"
        mutants = {m.group(3): m.group(5) for m in lines if m not in originals}
        self.assertEqual(mutants, {prefix + GOOD_MUTANTS[0]: "killed", prefix + GOOD_MUTANTS[1]: "stillborn",
                                   prefix + GOOD_MUTANTS[2]: "tool failure", prefix + GOOD_MUTANTS[3]: "survived"})
        # k counts 1..N in the order the runs finish, N is the number of mutant runs
        self.assertEqual(sorted(int(m.group(1)) for m in lines if m not in originals), [1, 2, 3, 4])
        self.assertEqual({m.group(2) for m in lines if m not in originals}, {"4"})
        # the report is on stdout, and the progress is not
        self.assertNotIn("mutate: [", out)
        self.assertIn("SURVIVED", out)
        self.assertIn("1 tests, 4 mutants: 1 killed, 0 equivalent (reviewed), 0 safe-direction, 1 unexplained "
                      "survivors, 1 stillborn, 1 tool failures", out)

    def test_every_mode_is_a_run(self):
        self.set_rules([["x <= 5", 1, None]])
        t = self.put("a.c", GOOD.replace("verified\n", "verified\n// mode: c23, c++20\n"))
        status, out, err = self.run_main(t)
        lines = self.lines(err)
        self.assertEqual(len(lines), 2 + 2 * 4)  # an original per mode, then four mutants per mode
        self.assertEqual({m.group(4) for m in lines}, {"c23", "c++20"})

    def test_an_original_that_does_not_verify_is_said_so(self):
        t = self.put("a.c")
        self.set_rules([["x < 5", 1, None]])
        status, out, err = self.run_main(t)
        self.assertEqual(status, 1, out)
        lines = self.lines(err)
        self.assertEqual(len(lines), 1)  # no mutant of an original that does not verify is run
        self.assertEqual(lines[0].group(5), "does not verify")

    def test_a_line_is_flushed_when_it_is_written(self):
        class Counting(io.StringIO):
            flushes = 0

            def flush(self):
                Counting.flushes += 1
                super().flush()
        t = self.put("a.c")
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None], ["  ;\n", 1, None]])
        err = Counting()
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(err):
            self.assertEqual(mu.main(["--equivalents", str(self.equivalents), str(t)]), 0)
        self.assertEqual(len(err.getvalue().splitlines()), 5)
        self.assertGreaterEqual(Counting.flushes, 5)

    def test_a_line_appears_when_its_run_finishes_not_at_the_end(self):
        # with one worker the runs are sequential; a verifier that waits for the line of the previous run would
        # wait for ever if the lines were written only at the end of the run (the timeout makes that a failure)
        import time
        t = self.put("a.c")
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None], ["  ;\n", 1, None]])
        err = io.StringIO()
        calls = []
        real = mu.run_verifier

        def waiting(*args):
            n = len(calls)
            calls.append(1)
            deadline = time.time() + 20
            while n > 0 and len(err.getvalue().splitlines()) < n and time.time() < deadline:
                time.sleep(0.01)
            self.assertGreaterEqual(len(err.getvalue().splitlines()), n, "the line of the previous run is missing")
            return real(*args)
        with contextlib.redirect_stdout(io.StringIO()), contextlib.redirect_stderr(err), \
                mock.patch.object(mu, "run_verifier", waiting):
            self.assertEqual(mu.main(["--equivalents", str(self.equivalents), "-j", "1", str(t)]), 0)
        self.assertEqual(len(calls), 5)

    def test_the_order_of_the_report_does_not_depend_on_the_finishing_order(self):
        # tool failures are listed in the order of the work, whichever run finishes first.  The runs finish in the
        # reverse of the order of the work, without any timing: each run waits (with four workers they all run at
        # once) until the progress line of the run after it has been written
        import time
        t = self.put("a.c")
        self.set_rules([["x <= 5", 3, None], ["x < 6", 4, None], ["x < 4", 3, None], ["  ;\n", 4, None]])
        real = mu.run_verifier
        mutants = mu.mutants_of(GOOD, rt.rel(t))
        order = [m.id for m in mutants]
        texts = [m.apply(GOOD) for m in mutants]
        err = io.StringIO()

        def reversed_finish(env, file, mode, include_dir):
            text = Path(file).read_text()
            if text in texts and texts.index(text) + 1 < len(texts):
                after = order[texts.index(text) + 1]
                deadline = time.time() + 30
                while after not in err.getvalue() and time.time() < deadline:
                    time.sleep(0.005)  # a poll for the condition, not an ordering by delay
                self.assertIn(after, err.getvalue(), "the run after this one never finished")
            return real(env, file, mode, include_dir)
        out = io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err), \
                mock.patch.object(mu, "run_verifier", reversed_finish):
            status = mu.main(["--equivalents", str(self.equivalents), "-j", "4", str(t)])
        self.assertEqual(status, 3, out.getvalue())
        done = [m.group(3) for m in self.lines(err.getvalue())][1:]  # the progress lines follow the finishing order
        self.assertEqual(done, order[::-1])
        failures = [l for l in out.getvalue().splitlines() if l.startswith("TOOL FAILURE")]
        self.assertEqual([l.split(" ", 2)[2].split(" [")[0] for l in failures], order)  # the report: the work order


class ListedFilesTests(RunCase):
    """The equivalence list may name files outside the selection: a run over some of the tests checks only the
    entries of those files; `--validate` generates every file the list names and checks all of its entries."""

    SAFE_SRC = ("// expect: verified\n"
                "int f(int x) CERASTES_REQUIRES(x >= 0 && x <= 100) CERASTES_ENSURES(r, r >= 0)\n"
                "{\n  return x + 1;\n}\n")

    def entry(self, name, suffix="4:12:relop:<-><="):
        return rt.rel(self.dir / name) + ":" + suffix

    def write_list(self, *entries):
        self.equivalents.write_text("# reviewed: me\n" + "".join(f"{e}\twhy\n" for e in entries))

    def all_killed(self):
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None], ["  ;\n", 1, None]])

    # -- trap 1: a run over a subset

    def test_a_run_over_a_subset_ignores_the_entries_of_the_other_files(self):
        a, _b = self.put("a.c"), self.put("b.c")
        self.all_killed()
        self.write_list(self.entry("b.c"), self.entry("nowhere.c"))
        status, out, _ = self.run_main(a)
        self.assertEqual(status, 0, out)
        self.assertNotIn("stale", out)
        self.assertNotIn("no such mutant", out)

    def test_a_run_still_checks_the_entries_of_its_own_files(self):
        a, _b = self.put("a.c"), self.put("b.c")
        self.all_killed()
        self.write_list(self.entry("a.c", "99:1:relop:<-><="))
        status, out, _ = self.run_main(a)
        self.assertEqual(status, 1, out)
        self.assertIn("no such mutant is generated", out)
        # and over both files, the entry of b.c is checked too (its mutant is killed: stale)
        self.write_list(self.entry("b.c"))
        status, out, _ = self.run_main(self.dir)
        self.assertEqual(status, 1, out)
        self.assertIn("the mutant is killed, not a survivor", out)

    # -- trap 2: --validate generates the files the list names

    def test_validate_checks_an_entry_of_a_file_outside_the_selection(self):
        a, _b = self.put("a.c"), self.put("b.c")
        self.write_list(self.entry("b.c"))
        status, out, _ = self.run_main("--validate", a)
        self.assertEqual(status, 0, out)
        self.assertIn("1 reviewed equivalents", out)
        self.assertIn("1 more files named by the list were generated too", out)
        self.assertEqual(self.calls(), [])  # nothing is verified
        # the same entry names a mutant that is not generated: stale, though its file is not selected
        self.write_list(self.entry("b.c", "99:1:relop:<-><="))
        status, out, _ = self.run_main("--validate", a)
        self.assertEqual(status, 1, out)
        self.assertIn("stale equivalence entry (no such mutant is generated): " + self.entry("b.c", "99:1:relop:<-><="),
                      out)

    def test_validate_finds_an_entry_the_bucket_covers_in_a_file_outside_the_selection(self):
        a, b = self.put("a.c"), self.put("b.c", self.SAFE_SRC)
        (m,) = [m for m in mu.mutants_of(self.SAFE_SRC, mu.display_path(b)) if m.op == "relop" and m.original == ">="
                and m.line == 2 and m.column < 40]
        self.write_list(m.id)
        status, out, _ = self.run_main("--validate", a)
        self.assertEqual(status, 1, out)
        self.assertIn("the safe-direction bucket covers this mutant", out)
        # the twin: a mutant of the same file that no rule buckets (it is code) is a fine entry
        (code,) = [m for m in mu.mutants_of(self.SAFE_SRC, mu.display_path(b)) if m.op == "literal"
                   and m.original == "1" and m.new == "2" and m.line == 4]
        self.write_list(code.id)
        status, out, _ = self.run_main("--validate", a)
        self.assertEqual(status, 0, out)

    def test_validate_reports_an_entry_whose_file_does_not_exist(self):
        a = self.put("a.c")
        self.write_list(self.entry("nowhere.c"))
        status, out, _ = self.run_main("--validate", a)
        self.assertEqual(status, 1, out)
        self.assertIn("stale equivalence entry (the file does not exist): " + self.entry("nowhere.c"), out)
        self.assertEqual(out.count(self.entry("nowhere.c")), 1)  # said once

    def test_validate_reports_an_entry_whose_file_is_not_a_verified_test(self):
        a = self.put("a.c")
        self.put("e.c", "// expect: error postcondition @ L3\nint f(int x)\n{\n  return x < 5;\n}\n")
        self.put("notes.txt", "x < 5\n")
        for name in ("e.c", "notes.txt"):
            with self.subTest(name):
                self.write_list(self.entry(name))
                status, out, _ = self.run_main("--validate", a)
                self.assertEqual(status, 1, out)
                self.assertIn("stale equivalence entry (the file is not a `// expect: verified` C or C++ test): "
                              + self.entry(name), out)

    def test_validate_reports_the_problems_of_generating_a_listed_file(self):
        a = self.put("a.c")
        self.put("b.c", "// expect: verified\nvoid empty(void)\n{\n}\n")
        self.write_list(self.entry("b.c"))
        status, out, _ = self.run_main("--validate", a)
        self.assertEqual(status, 1, out)
        self.assertIn(f"{rt.rel(self.dir / 'b.c')}: no mutant is generated for this test", out)

    def test_entries_inside_the_selection_do_not_generate_anything_more(self):
        a = self.put("a.c")
        self.write_list(self.entry("a.c"))
        status, out, _ = self.run_main("--validate", a)
        self.assertEqual(status, 0, out)
        self.assertNotIn("more files", out)

    def test_check_equivalents_with_files_skips_the_others(self):
        eq = mu.Equivalents({"x/a.c:1:1:relop:<-><=": "r", "x/b.c:1:1:relop:<-><=": "r"}, "me", [])
        self.assertEqual(len(mu.check_equivalents(eq, set(), None)), 2)
        problems = mu.check_equivalents(eq, set(), None, files={"x/a.c"})
        self.assertEqual(len(problems), 1)
        self.assertIn("x/a.c", problems[0])
        self.assertEqual(mu.check_equivalents(eq, set(), None, files=set()), [])
        self.assertEqual(mu.entry_path("x/a.c:1:1:relop:<-><="), "x/a.c")


class LongTestsAreNotMutatedTests(RunCase):
    """Decision 0057 item 6: tests/long/ is skipped by mutate.py, named or not, and the run says how many tests it
    left out.  The long file is a good verified test in the eyes of the harness (read_header is patched to say so),
    so a run that stopped skipping would mutate it and these tests would see its calls."""

    LONG = "tests/long/memory/l.c"

    def setUp(self):
        super().setUp()
        patcher = mock.patch.object(rt, "ROOT", self.base)
        patcher.start()
        self.addCleanup(patcher.stop)
        self.long = self.base / self.LONG
        self.long.parent.mkdir(parents=True)
        self.long.write_text(GOOD)
        real = rt.read_header
        good_long = rt.parse_header("// expect: verified\n// timeout: 400\n", ".c")
        patcher = mock.patch.object(rt, "read_header",
                                    lambda f: good_long if f.resolve() == self.long.resolve() else real(f))
        patcher.start()
        self.addCleanup(patcher.stop)

    def say(self, n):
        return mu.long_skipped_message(n)

    def test_select_leaves_the_long_test_out_and_reports_it(self):
        a = self.put("a.c")
        skipped = []
        chosen = mu.select([str(self.dir), str(self.long)], skipped)
        self.assertEqual([f for f, _ in chosen], [a])
        self.assertEqual(skipped, [self.long])
        # named alone: nothing is selected, one is reported
        skipped = []
        self.assertEqual(mu.select([str(self.long)], skipped), [])
        self.assertEqual(skipped, [self.long])
        # twin: the same file outside tests/long/ is selected (the patched header reads as verified there too)
        elsewhere = self.put("b.c")
        self.assertEqual([f for f, _ in mu.select([str(elsewhere)], [])], [elsewhere])

    def test_a_run_mutates_the_others_and_says_how_many_it_skipped(self):
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None], ["  ;\n", 1, None]])
        self.put("a.c")
        status, out, _ = self.run_main(self.dir, self.long, "-j", 1)
        self.assertEqual(status, 0, out)
        self.assertIn(self.say(1), out)
        files = {Path(c[1]).name for c in self.calls()}
        self.assertEqual(files, {"a.c"})  # never a copy of the long test

    def test_naming_only_a_long_test_runs_nothing_and_says_so(self):
        status, out, err = self.run_main(self.long)
        self.assertEqual(status, 2, (out, err))
        self.assertIn(self.say(1), out)
        self.assertIn("no verified tests under", err)
        self.assertEqual(self.calls(), [])

    def test_list_says_it_on_standard_error_and_prints_only_ids(self):
        t = self.put("a.c")
        status, out, err = self.run_main(t, self.long, "--list")
        self.assertEqual(status, 0, (out, err))
        self.assertIn(self.say(1), err)
        self.assertNotIn("skipped", out)
        self.assertEqual(len([l for l in out.split("\n") if l.strip()]), len(GOOD_MUTANTS), out)
        self.assertFalse([l for l in out.split("\n") if "l.c" in l], out)

    def test_validate_says_it_too(self):
        t = self.put("a.c")
        status, out, err = self.run_main("--validate", t, self.long)
        self.assertEqual(status, 0, (out, err))
        self.assertIn(self.say(1), out)
        self.assertIn("1 tests, 4 mutants generated", out)

    def test_nothing_is_said_when_nothing_is_skipped(self):
        t = self.put("a.c")
        status, out, err = self.run_main("--validate", t)
        self.assertEqual(status, 0, (out, err))
        self.assertNotIn("long-running", out + err)

    def test_the_message_names_the_directory_and_the_record(self):
        self.assertEqual(self.say(3), "mutate: skipped 3 long-running tests under tests/long/ "
                                      "(decision 0057: they are not mutated)")


class JobsTests(RunCase):
    """The default `-j` is CERASTES_JOBS, else half the CPUs; an explicit -j wins (decision 0016)."""

    def jobs_of_a_run(self, *args, variable=None, cpus=16):
        """The `jobs` that main() hands to run_all, or the exit status of a run that stopped early."""
        self.set_rules([["x <= 5", 1, None], ["x < 6", 1, None], ["x < 4", 1, None],
                        ["  ;\n", 1, None]])
        t = self.put("a.c")
        seen = []
        real = mu.run_all

        def spy(subjects, env, jobs, workdir):
            seen.append(jobs)
            return real(subjects, env, jobs, workdir)
        environ = {} if variable is None else {"CERASTES_JOBS": variable}
        # set after the scrub of CERASTES_* in setUp (that is what makes the first case "unset")
        with mock.patch.dict(os.environ, environ), mock.patch.object(mu, "run_all", spy), \
                mock.patch.object(rt.os, "cpu_count", return_value=cpus):
            status, out, err = self.run_main(*args, t)
        return status, seen, out, err

    def test_unset_is_half_the_cpus(self):
        status, seen, out, _ = self.jobs_of_a_run(cpus=16)
        self.assertEqual((status, seen), (0, [8]), out)
        status, seen, out, _ = self.jobs_of_a_run(cpus=3)
        self.assertEqual((status, seen), (0, [1]), out)

    def test_the_variable_is_the_default(self):
        for value in ("3", "5", "10"):
            with self.subTest(value):
                status, seen, out, _ = self.jobs_of_a_run(variable=value, cpus=16)
                self.assertEqual((status, seen), (0, [int(value)]), out)

    def test_an_explicit_j_wins(self):
        for variable in ("3", None, "x", "0"):
            for flag in ("-j", "--jobs"):
                with self.subTest(variable=variable, flag=flag):
                    status, seen, out, _ = self.jobs_of_a_run(flag, "2", variable=variable)
                    self.assertEqual((status, seen), (0, [2]), out)

    def test_an_invalid_value_is_an_environment_error_that_runs_nothing(self):
        for value in ("", "0", "-1", "x", " 3", "3 ", "03", "3\n"):
            with self.subTest(value=value):
                status, seen, _, err = self.jobs_of_a_run(variable=value)
                self.assertEqual((status, seen), (2, []))
                self.assertIn("CERASTES_JOBS", err)
                self.assertEqual(self.calls(), [])

    def test_validate_and_list_do_not_need_the_variable(self):
        t = self.put("a.c")
        with mock.patch.dict(os.environ, {"CERASTES_JOBS": "x"}):
            for flags in (["--validate"], ["--list"]):
                status, out, err = self.run_main(*flags, t)
                self.assertEqual(status, 0, out + err)

    def test_mutate_uses_the_harness_default(self):
        source = (rt.ROOT / "scripts" / "mutate.py").read_text()
        self.assertIn("args.jobs = rt.default_jobs()", source)
        self.assertNotIn("os.cpu_count", source)
        self.assertRegex(source, r'"-j", "--jobs", type=int, default=None')


EFFECT_OPS = ("drop-store", "swap-incdec", "drop-comma", "swap-logical", "swap-arms")


def effects(src, path="t.c"):
    """[(id, mutated source with the id's change applied)] of the effect operators."""
    return [(m.id, m.apply(src)) for m in mu.mutants_of(src, path) if m.op in EFFECT_OPS]


def effect_ids(statements, decl="int f(int x, int y)"):
    return [i for i, _ in effects(body(statements, decl))]


def effect_ids_of(op, statements):
    return [i for i in effect_ids(statements) if f":{op}:" in i]


def effect_result(statements, ident, decl="int f(int x, int y)"):
    """The mutated body (from the line after the opening brace) of the one effect mutant called `ident`."""
    src = body(statements, decl)
    (got,) = [text for i, text in effects(src) if i == ident]
    return got.split("\n", 2)[2]


class EffectOperatorTests(unittest.TestCase):
    """drop-store, swap-incdec and drop-comma (M4.3a), swap-logical and swap-arms (M4.3b): where each produces
    a mutant, exactly, and the twins where nothing may be produced (a statement that discards the value,
    argument and declarator commas, annotations, operands without a call).  `body()` puts the first statement on line 3."""

    # --- drop-store -------------------------------------------------------------------------

    def test_a_parenthesized_assignment_used_as_a_value_loses_its_store(self):
        stmt = "  int a = (x = y + 1);\n  return a;"
        self.assertEqual(effect_ids(stmt), ["t.c:3:12:drop-store:x =->"])
        self.assertEqual(effect_result(stmt, "t.c:3:12:drop-store:x =->"),
                         "  int a = (y + 1);\n  return a;\n}\n")

    def test_a_chained_assignment_loses_the_inner_store_only(self):
        stmt = "  int a;\n  y = a = x;\n  return y;"
        self.assertEqual(effect_ids(stmt), ["t.c:4:7:drop-store:a =->"])
        self.assertEqual(effect_result(stmt, "t.c:4:7:drop-store:a =->"),
                         "  int a;\n  y = x;\n  return y;\n}\n")

    def test_a_chained_declaration_initializer_has_one_store_to_drop(self):
        self.assertEqual(effect_ids("  int a = 0;\n  int b = a = x;\n  return b;"),
                         ["t.c:4:11:drop-store:a =->"])
        self.assertEqual(effect_ids("  int a = 0;\n  int b = a = x, c = (a = y), d = 3;\n  return b;"),
                         ["t.c:4:11:drop-store:a =->", "t.c:4:23:drop-store:a =->"])

    def test_an_assignment_in_an_argument_a_condition_a_return_and_an_index_loses_its_store(self):
        for stmt, count in (("  return g(x = 1, y);", 1), ("  if ((x = y) > 0) return 1;\n  return 0;", 1),
                            ("  while ((x = y) > 0) { }\n  return x;", 1), ("  return x = 1;", 1),
                            ("  return y > 0 ? (x = 1) : (y = 2);", 2), ("  return a[x = 1];", 1)):
            with self.subTest(stmt):
                self.assertEqual(len(effect_ids_of("drop-store", stmt)), count, stmt)

    def test_an_assignment_that_is_a_heads_whole_condition_is_used(self):
        # `if (x = y)` is a rejected shape, but its value is used
        self.assertEqual(effect_ids("  if (x = y) return 1;\n  return 0;"), ["t.c:3:7:drop-store:x =->"])

    def test_a_statement_level_assignment_is_not_a_store_to_drop(self):
        for stmt in ("  x = 1;", "  x = 1;\n  y = 2;", "  (x = 1);", "  (void)(x = 1);", "  ((x = 1));",
                     "  (void)x;\n  x = 1, y = 2;", "  if (y) x = 1;", "  if (y) { } else x = 1;",
                     "  do x = 1; while (0);", "  switch (y) { case 1: x = 1; }", "  l: x = 1;"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("drop-store", stmt), [], stmt)

    def test_a_for_init_and_step_assignment_is_not_a_store_to_drop(self):
        self.assertEqual(effect_ids("  for (x = 0; x < y; x = x + 1) { }"), [])
        self.assertEqual(effect_ids_of("drop-store", "  for (x = 0, y = 1; x < y; x = x + 1, y = y - 1) { }"), [])

    def test_a_chained_assignment_in_a_for_clause_loses_the_inner_store(self):
        self.assertEqual(effect_ids("  int a;\n  for (a = x = 0; x < y; x = x + 1) { }"),
                         ["t.c:4:12:drop-store:x =->"])

    def test_a_declarator_initializer_is_not_an_assignment(self):
        for stmt in ("  int a = 0;", "  int a = 0, b = y;", "  const int a = y;", "  unsigned a = 1u, b = a;",
                     "  T a = x;", "  T *p = 0, *q = p;", "  for (int i = 0, j = y; i < j; ) { }",
                     "  static int a = 1;"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids(stmt), [], stmt)

    def test_only_a_plain_identifier_is_a_store(self):
        for stmt in ("  return (p->x = 1);", "  return (a[0] = 1);", "  return (*p = 1);", "  return (s.f = 1);",
                     "  return (x += 1);", "  return (x <<= 1);"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids(stmt), [], stmt)

    def test_an_assignment_in_an_annotation_argument_is_not_code(self):
        src = body("  CERASTES_CHECK((x = 1) > 0);\n  CERASTES_INVARIANT((x = 1) > y)\n  while ((y = 1) > x) { }\n"
                   "  return y;")
        self.assertEqual([i for i, _ in effects(src)], ["t.c:5:11:drop-store:y =->"])
        self.assertEqual(effects(body("  [[cerastes::check((x = 1) > 0)]];\n  return x;")), [])

    def test_a_contract_after_the_parameters_is_not_code(self):
        src = "int f(int x, int y) CERASTES_REQUIRES((x = 1) > 0) CERASTES_ENSURES(r, (y = 1) > r)\n{\n  return y;\n}\n"
        self.assertEqual(effects(src), [])

    # --- swap-incdec ------------------------------------------------------------------------

    def test_a_used_post_increment_is_swapped_with_the_pre_increment_and_with_the_decrement(self):
        stmt = "  int i = 0;\n  while (i++ < x) { y = y + 1; }\n  return i + y;"
        self.assertEqual(effect_ids(stmt), ["t.c:4:10:swap-incdec:i++->++i", "t.c:4:11:swap-incdec:++->--"])
        self.assertEqual(effect_result(stmt, "t.c:4:10:swap-incdec:i++->++i").split("\n")[1],
                         "  while (++i < x) { y = y + 1; }")
        self.assertEqual(effect_result(stmt, "t.c:4:11:swap-incdec:++->--").split("\n")[1],
                         "  while (i-- < x) { y = y + 1; }")

    def test_a_used_pre_decrement_is_swapped_with_the_post_decrement_and_the_increment(self):
        stmt = "  int i = 3;\n  return --i * y;"
        self.assertEqual(effect_ids(stmt), ["t.c:4:10:swap-incdec:--->++", "t.c:4:10:swap-incdec:--i->i--"])
        self.assertEqual(effect_result(stmt, "t.c:4:10:swap-incdec:--i->i--").split("\n")[1],
                         "  return i-- * y;")
        self.assertEqual(effect_result(stmt, "t.c:4:10:swap-incdec:--->++").split("\n")[1],
                         "  return ++i * y;")

    def test_a_swap_keeps_the_text_around_it(self):
        stmt = "  int i = 0;\n  return i++  +  y;"
        self.assertEqual(effect_result(stmt, "t.c:4:10:swap-incdec:i++->++i").split("\n")[1],
                         "  return ++i  +  y;")

    def test_incdec_as_an_initializer_an_argument_and_a_return_is_used(self):
        for stmt in ("  int a = x++;\n  return a;", "  return g(x--, y);", "  return ++x;", "  return x++;",
                     "  y = x++;\n  return y;", "  return a[x++];"):
            with self.subTest(stmt):
                self.assertEqual(len(effect_ids_of("swap-incdec", stmt)), 2, stmt)

    def test_a_statement_level_incdec_is_not_swapped(self):
        for stmt in ("  x++;", "  ++x;", "  x--;", "  --x;", "  (void)x++;", "  (void)++x;", "  (void)(x++);",
                     "  (x++);", "  if (y) x++;", "  if (y) { } else ++x;", "  while (y > 0) y--;",
                     "  x++, y--;", "  do x++; while (y < 0);", "  l: ++x;", "  switch (y) { case 1: ++x; }"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("swap-incdec", stmt), [], stmt)

    def test_a_for_step_clause_incdec_is_not_swapped_but_a_used_one_in_the_condition_is(self):
        self.assertEqual(effect_ids("  for (x = 0; x < y; x++) { }"), [])
        self.assertEqual(effect_ids("  for (x = 0; x < y; ++x) { }"), [])
        self.assertEqual(effect_ids_of("swap-incdec", "  for (x = 0; x++ < y; x++) { }"),
                         ["t.c:3:15:swap-incdec:x++->++x", "t.c:3:16:swap-incdec:++->--"])

    def test_the_operand_of_incdec_is_a_plain_identifier(self):
        for stmt in ("  return s.f++;", "  return p->f--;", "  return a[0]++;", "  return ++s.f;", "  return --p->f;",
                     "  return ++a[0];", "  return (*p)++;", "  return ns::v++;"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("swap-incdec", stmt), [], stmt)

    def test_incdec_in_an_annotation_argument_is_not_code(self):
        src = body("  CERASTES_CHECK(x++ > 0);\n  CERASTES_INVARIANT(++y > x)\n  while (y > 0) { }\n  return y;")
        self.assertEqual(effects(src), [])

    # --- drop-comma -------------------------------------------------------------------------

    def test_the_left_operand_of_a_parenthesized_comma_with_an_effect_is_dropped(self):
        for stmt, ident, after in (
                ("  return (x++, y);", "t.c:3:11:drop-comma:x++,->", "  return (y);"),
                ("  return (x = 1, y);", "t.c:3:11:drop-comma:x = 1,->", "  return (y);"),
                ("  return (g(x), y);", "t.c:3:11:drop-comma:g(x),->", "  return (y);"),
                ("  return (g(x), h(y));", "t.c:3:11:drop-comma:g(x),->", "  return (h(y));")):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("drop-comma", stmt), [ident])
                self.assertEqual(effect_result(stmt, ident).split("\n")[0], after)

    def test_a_comma_without_an_effect_on_its_left_gives_no_mutant(self):
        for stmt in ("  return (x, y);", "  return (x + 1, y);", "  return (0, y);"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("drop-comma", stmt), [], stmt)

    def test_each_operand_of_a_chain_of_commas_is_dropped_in_turn(self):
        stmt = "  return (x++, y++, x);"
        got = effect_ids_of("drop-comma", stmt)
        self.assertEqual(got, ["t.c:3:11:drop-comma:x++,->", "t.c:3:16:drop-comma:y++,->"])
        self.assertEqual(effect_result(stmt, got[0]).split("\n")[0], "  return (y++, x);")
        self.assertEqual(effect_result(stmt, got[1]).split("\n")[0], "  return (x++, x);")

    def test_a_comma_statement_loses_its_left_operand(self):
        stmt = "  g(x), h(y);"
        self.assertEqual(effect_ids(stmt), ["t.c:3:3:drop-comma:g(x),->"])
        self.assertEqual(effect_result(stmt, "t.c:3:3:drop-comma:g(x),->").split("\n")[0], "  h(y);")

    def test_a_for_init_and_step_comma_loses_its_left_operand(self):
        stmt = "  int i;\n  int j;\n  for (i = 0, j = x; i < j; i++, j--) { }\n  return i;"
        got = effect_ids(stmt)
        self.assertEqual(got, ["t.c:5:8:drop-comma:i = 0,->", "t.c:5:29:drop-comma:i++,->"])
        self.assertEqual(effect_result(stmt, got[0]).split("\n")[2], "  for (j = x; i < j; i++, j--) { }")
        self.assertEqual(effect_result(stmt, got[1]).split("\n")[2], "  for (i = 0, j = x; i < j; j--) { }")

    def test_a_comma_in_a_condition_loses_its_left_operand(self):
        stmt = "  int c = 0;\n  while (c = g(x), c < y) { y--; }\n  return c;"
        self.assertEqual(effect_ids_of("drop-comma", stmt), ["t.c:4:10:drop-comma:c = g(x),->"])
        self.assertEqual(effect_result(stmt, "t.c:4:10:drop-comma:c = g(x),->").split("\n")[1],
                         "  while (c < y) { y--; }")

    def test_an_argument_separator_is_not_a_comma_operator(self):
        for stmt in ("  return g(x++, y);", "  g(x++, y);", "  return g(h(x), y);", "  return g(x = 1, y);",
                     "  return k(g(x), (y));", "  return sizeof(x++, y);", "  CERASTES_CHECK(g(x), y);",
                     "  return s.g(x++, y);", "  return ns::g(x++, y);", "  return (g)(x++, y);"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("drop-comma", stmt), [], stmt)

    def test_a_comma_operator_inside_an_argument_is_found(self):
        self.assertEqual(effect_ids_of("drop-comma", "  return g((h(x), y), 2);"),
                         ["t.c:3:13:drop-comma:h(x),->"])

    def test_a_declarator_comma_is_not_a_comma_operator(self):
        for stmt in ("  int a = g(x), b = y;", "  int a = 0, b = x++;", "  T a = g(x), b = h(y);",
                     "  T *p = g(x), *q = h(y);", "  for (int i = g(x), j = y; i < j; ) { }",
                     "  int a[2] = { g(x), y };"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("drop-comma", stmt), [], stmt)

    def test_a_comma_in_an_annotation_argument_is_not_code(self):
        src = body("  CERASTES_CHECK((g(x), y) > 0);\n  CERASTES_INVARIANT((x++, y) > 0)\n  while (y > 0) { }\n"
                   "  return y;")
        self.assertEqual(effects(src), [])

    def test_a_comma_after_a_cast_or_a_head_is_a_comma_operator(self):
        self.assertEqual(effect_ids_of("drop-comma", "  return (int)(g(x), y);"),
                         ["t.c:3:16:drop-comma:g(x),->"])
        self.assertEqual(effect_ids_of("drop-comma", "  if (y) (g(x), h(y));\n  return 0;"),
                         ["t.c:3:11:drop-comma:g(x),->"])

    # --- swap-logical -----------------------------------------------------------------------

    def test_the_operands_of_a_logical_operator_with_a_call_are_swapped(self):
        for stmt, ident, after in (
                ("  return x > 0 && g(x) > 1;", "t.c:3:10:swap-logical:x > 0 && g(x) > 1->g(x) > 1 && x > 0",
                 "  return g(x) > 1 && x > 0;"),
                ("  return x > 0 || g(x) > 1;", "t.c:3:10:swap-logical:x > 0 || g(x) > 1->g(x) > 1 || x > 0",
                 "  return g(x) > 1 || x > 0;"),
                ("  return g(x) && y;", "t.c:3:10:swap-logical:g(x) && y->y && g(x)", "  return y && g(x);"),
                ("  return g(x) && h(y);", "t.c:3:10:swap-logical:g(x) && h(y)->h(y) && g(x)",
                 "  return h(y) && g(x);")):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("swap-logical", stmt), [ident])
                self.assertEqual(effect_result(stmt, ident).split("\n")[0], after)

    def test_logical_operands_without_a_call_give_no_mutant(self):
        for stmt in ("  return x > 0 && y > 1;", "  return x > 0 || y > 1;", "  return (x > 0) && (y > 1 || x);",
                     "  return sizeof(int) > 0 && x;", "  return x && y && x;"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("swap-logical", stmt), [], stmt)

    def test_the_operands_are_those_of_the_operator_at_its_own_precedence(self):
        stmt = "  return x > 0 && g(x) || y > 1;"
        got = effect_ids_of("swap-logical", stmt)
        self.assertEqual(got, ["t.c:3:10:swap-logical:x > 0 && g(x)->g(x) && x > 0",
                               "t.c:3:10:swap-logical:x > 0 && g(x) || y > 1->y > 1 || x > 0 && g(x)"])
        self.assertEqual(effect_result(stmt, got[0]).split("\n")[0], "  return g(x) && x > 0 || y > 1;")
        self.assertEqual(effect_result(stmt, got[1]).split("\n")[0], "  return y > 1 || x > 0 && g(x);")
        stmt = "  return x > 0 || y > 1 && g(x);"  # the `&&` is the operand of the `||`
        got = effect_ids_of("swap-logical", stmt)
        self.assertEqual(effect_result(stmt, got[0]).split("\n")[0], "  return y > 1 && g(x) || x > 0;")
        self.assertEqual(effect_result(stmt, got[1]).split("\n")[0], "  return x > 0 || g(x) && y > 1;")

    def test_a_chain_swaps_each_neighbouring_pair_that_has_a_call(self):
        stmt = "  return x > 0 && y > 0 && g(x);"
        got = effect_ids_of("swap-logical", stmt)
        self.assertEqual(got, ["t.c:3:19:swap-logical:y > 0 && g(x)->g(x) && y > 0"])
        self.assertEqual(effect_result(stmt, got[0]).split("\n")[0], "  return x > 0 && g(x) && y > 0;")

    def test_a_logical_operand_that_is_a_group_or_sits_in_a_conditional_or_initializer_is_whole(self):
        stmt = "  return (x > 0 || y > 0) && g(x);"
        self.assertEqual(effect_result(stmt, effect_ids_of("swap-logical", stmt)[0]).split("\n")[0],
                         "  return g(x) && (x > 0 || y > 0);")
        stmt = "  return y > 0 ? x > 0 && g(x) : 0;"
        self.assertEqual(effect_result(stmt, effect_ids_of("swap-logical", stmt)[0]).split("\n")[0],
                         "  return y > 0 ? g(x) && x > 0 : 0;")
        stmt = "  int a = x > 0 && g(x);\n  return a;"
        self.assertEqual(effect_result(stmt, effect_ids_of("swap-logical", stmt)[0]).split("\n")[0],
                         "  int a = g(x) && x > 0;")

    def test_equal_logical_operands_give_no_mutant(self):
        self.assertEqual(effect_ids_of("swap-logical", "  return g(x) && g(x);"), [])

    def test_a_logical_operator_in_an_annotation_argument_is_not_code(self):
        src = body("  CERASTES_CHECK(x > 0 && g(x) > 0);\n  CERASTES_INVARIANT(x > 0 || g(y) > 0)\n"
                   "  while (y > 0) { }\n  return y;")
        self.assertEqual(effects(src), [])

    # --- swap-arms --------------------------------------------------------------------------

    def test_the_arms_of_a_conditional_are_swapped(self):
        for stmt, ident, after in (
                ("  return y > 0 ? x : 0;", "t.c:3:18:swap-arms:x : 0->0 : x", "  return y > 0 ? 0 : x;"),
                ("  return y > 0 ? g(x) : h(y);", "t.c:3:18:swap-arms:g(x) : h(y)->h(y) : g(x)",
                 "  return y > 0 ? h(y) : g(x);"),
                ("  int a = y ? x + 1 : x - 1;\n  return a;", "t.c:3:15:swap-arms:x + 1 : x - 1->x - 1 : x + 1",
                 "  int a = y ? x - 1 : x + 1;")):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("swap-arms", stmt), [ident])
                self.assertEqual(effect_result(stmt, ident).split("\n")[0], after)

    def test_a_nested_conditional_in_the_last_arm_is_part_of_it(self):
        stmt = "  return y > 0 ? 1 : x > 0 ? 2 : 3;"
        got = effect_ids_of("swap-arms", stmt)
        self.assertEqual(got, ["t.c:3:18:swap-arms:1 : x > 0 ? 2 : 3->x > 0 ? 2 : 3 : 1",
                               "t.c:3:30:swap-arms:2 : 3->3 : 2"])
        self.assertEqual(effect_result(stmt, got[0]).split("\n")[0], "  return y > 0 ? x > 0 ? 2 : 3 : 1;")
        self.assertEqual(effect_result(stmt, got[1]).split("\n")[0], "  return y > 0 ? 1 : x > 0 ? 3 : 2;")

    def test_a_nested_conditional_in_the_middle_arm_is_part_of_it(self):
        stmt = "  return y > 0 ? x > 0 ? 2 : 3 : 1;"
        got = effect_ids_of("swap-arms", stmt)
        self.assertEqual(len(got), 2)
        self.assertEqual(effect_result(stmt, got[0]).split("\n")[0], "  return y > 0 ? 1 : x > 0 ? 2 : 3;")
        self.assertEqual(effect_result(stmt, got[1]).split("\n")[0], "  return y > 0 ? x > 0 ? 3 : 2 : 1;")

    def test_a_conditional_whose_arms_cannot_be_swapped_whole_gives_no_mutant(self):
        for stmt in ("  return y ? x : x;", "  return y ? 1, 2 : 3;", "  return y ? x : y = 2;"):
            with self.subTest(stmt):
                self.assertEqual(effect_ids_of("swap-arms", stmt), [], stmt)

    def test_a_conditional_in_an_annotation_argument_is_not_code(self):
        src = body("  CERASTES_CHECK((x > 0 ? y : 0) > 0);\n  CERASTES_INVARIANT((y > 0 ? x : 1) > 0)\n"
                   "  while (y > 0) { }\n  return y;")
        self.assertEqual(effects(src), [])

    def test_a_swap_mutant_is_never_in_the_safe_direction_bucket(self):
        src = ("int f(int x, int y) CERASTES_REQUIRES(x > 0 && y > 0) CERASTES_ENSURES(r, r > 0)\n{\n"
               "  return (x > 0 && g(y) > 0 ? x : y);\n}\n")
        made = [m for m in mu.mutants_of(src, "t.c") if m.op in ("swap-logical", "swap-arms")]
        self.assertEqual(sorted(m.op for m in made), ["swap-arms", "swap-logical"])
        for m in made:
            self.assertFalse(mu.is_safe_direction(m, src), m.id)

    # --- all of them --------------------------------------------------------------------------

    def test_the_sample_gains_no_effect_mutant(self):
        # SAMPLE has `i++;` and `y = y + 10u;` as statements, and annotations, and no used effect
        self.assertEqual(effects(SAMPLE), [])

    def test_the_effect_operators_have_ids_of_the_documented_shape(self):
        src = body("  int a = (x = y);\n  return (g(a), a++) + ++x;")
        made = [m for m in mu.mutants_of(src, "t.c") if m.op in EFFECT_OPS]
        self.assertEqual(len(made), 6)
        for m in made:
            parsed = mu.ID_RE.match(m.id)
            self.assertIsNotNone(parsed, m.id)
            self.assertEqual(parsed.group("op"), m.op)
            self.assertIn(m.op, mu.OPS)

    def test_every_effect_mutant_differs_from_its_original_and_ids_are_unique(self):
        src = body("  int a = (x = y);\n  for (a = 0, y = 1; a++ < x; a++, y--) { }\n"
                   "  return (g(a), a++) + ++x + (y = x = 1);")
        made = mu.mutants_of(src, "t.c")
        self.assertEqual(len({m.id for m in made}), len(made))
        eff = [m for m in made if m.op in EFFECT_OPS]
        self.assertTrue(eff)
        for m in eff:
            self.assertNotEqual(m.apply(src), src, m.id)

    def test_the_effect_operators_coexist_with_the_older_ones(self):
        src = body("  int i = 0;\n  return (g(i), i++) < y;")
        self.assertEqual(sorted({m.op for m in mu.mutants_of(src, "t.c")}),
                         ["delete-stmt", "drop-comma", "literal", "relop", "swap-incdec"])

    def test_a_mutant_of_an_effect_is_never_in_the_safe_direction_bucket(self):
        src = ("int f(int x, int y) CERASTES_REQUIRES(x > 0 && y > 0) CERASTES_ENSURES(r, r > 0)\n{\n"
               "  int a = (x = y);\n  return (g(a), a++) + ++x;\n}\n")
        eff = [m for m in mu.mutants_of(src, "t.c") if m.op in EFFECT_OPS]
        self.assertEqual(len(eff), 6)
        for m in eff:
            self.assertFalse(mu.is_safe_direction(m, src), m.id)

    def test_the_operators_are_documented_where_the_readers_look(self):
        doc = Path(mu.__file__).read_text().split('"""')[1]
        readme = (Path(mu.__file__).resolve().parent.parent / "tests" / "README.md").read_text()
        for op in EFFECT_OPS:
            self.assertIn(f"`{op}`", doc)
            self.assertIn(f"`{op}`", readme)


BITWISE_OPS = ("swap-bitwise", "drop-complement")


def bit_mutants(statements, decl="int f(int x, int y)", op=None):
    """[(id, mutated source)] of the bitwise operators (`body()` puts the first statement on line 3)."""
    src = body(statements, decl)
    return [(m.id, m.apply(src)) for m in mu.mutants_of(src, "t.c")
            if m.op in BITWISE_OPS and (op is None or m.op == op)]


class BitwiseOperatorTests(unittest.TestCase):
    """swap-bitwise and drop-complement (M4.4b1, decision 0023): where each produces a mutant, exactly, and the twins where
    nothing may be produced (`&&`, `||`, compound assignments, unary `&`, reference declarators, comments, strings,
    declarations); and that no bitwise mutant ever enters the safe-direction bucket."""

    def test_each_binary_operator_is_swapped(self):
        for stmt, ident, after in (
                ("  return x & y;", "t.c:3:12:swap-bitwise:&->|", "  return x | y;"),
                ("  return x | y;", "t.c:3:12:swap-bitwise:|->&", "  return x & y;"),
                ("  return x ^ y;", "t.c:3:12:swap-bitwise:^->|", "  return x | y;")):
            with self.subTest(stmt):
                made = bit_mutants(stmt)
                self.assertEqual([i for i, _ in made], [ident])
                self.assertEqual(made[0][1].split("\n")[2], after)

    def test_a_complement_is_dropped_without_touching_its_operand(self):
        for stmt, after in (("  return ~x;", "  return x;"), ("  return x & ~7;", "  return x & 7;"),
                            ("  return ~(x + y);", "  return (x + y);"), ("  return -~x;", "  return -x;")):
            with self.subTest(stmt):
                made = bit_mutants(stmt, op="drop-complement")
                self.assertEqual(len(made), 1)
                self.assertTrue(made[0][0].endswith(":drop-complement:~->"), made[0][0])
                self.assertEqual(made[0][1].split("\n")[2], after)

    def test_a_double_complement_gives_one_mutant_per_tilde(self):
        made = bit_mutants("  return ~~x;", op="drop-complement")
        self.assertEqual([s.split("\n")[2] for _, s in made], ["  return ~x;", "  return ~x;"])
        self.assertEqual(len({i for i, _ in made}), 2)

    def test_a_chain_gives_one_mutant_per_operator(self):
        made = bit_mutants("  return x & y | x ^ y;", op="swap-bitwise")
        self.assertEqual([s.split("\n")[2] for _, s in made],
                         ["  return x | y | x ^ y;", "  return x & y & x ^ y;", "  return x & y | x | y;"])

    def test_the_logical_and_compound_operators_are_not_swapped(self):
        for stmt in ("  return x && y;", "  return x || y;", "  x &= y;\n  return x;", "  x |= y;\n  return x;",
                     "  x ^= y;\n  return x;", "  return (x &= y);"):
            with self.subTest(stmt):
                self.assertEqual(bit_mutants(stmt, op="swap-bitwise"), [], stmt)

    def test_an_address_of_and_a_reference_declarator_are_not_swapped(self):
        for stmt in ("  int *p = &x;\n  return *p;", "  int &r = x;\n  return r;", "  const int &r = x;\n  return r;",
                     "  return *&x;", "  return (int)*(char *)&x;", "  auto f = [&]() { return y; };\n  return f();",
                     "  return x + *&y;", "  return y ? *&x : 0;", "  return &x != 0;"):
            with self.subTest(stmt):
                self.assertEqual(bit_mutants(stmt, op="swap-bitwise"), [], stmt)

    def test_an_ampersand_after_an_operand_is_binary(self):
        for stmt in ("  return (x) & y;", "  return 3 & x;", "  return 'a' & x;",
                     "  int a[2] = {1, 2};\n  return a[1] & x;", "  return x & (y);", "  return f(x) & y;"):
            with self.subTest(stmt):
                self.assertEqual(len(bit_mutants(stmt, op="swap-bitwise")), 1, stmt)

    def test_is_binary_bitwise_reads_the_token_before_the_ampersand(self):
        def binary(code):
            tokens = mu.lex(code)
            pair = mu.matching(tokens)
            rev = {c: o for o, c in pair.items()}
            (k,) = [i for i, t in enumerate(tokens) if t.text == "&"]
            return mu.is_binary_bitwise(tokens, rev, k)
        self.assertTrue(binary("a & b"))
        self.assertTrue(binary("(a + 1) & b"))
        self.assertTrue(binary("a[0] & b"))
        self.assertTrue(binary("1 & b"))
        self.assertFalse(binary("& b"))
        self.assertFalse(binary("return & b"))
        self.assertFalse(binary("int & r"))
        self.assertFalse(binary("unsigned long & r"))
        self.assertFalse(binary("(char *) & b"))
        self.assertFalse(binary("= & b"))
        self.assertFalse(binary("[ & ]"))
        self.assertFalse(binary("case & b"))

    def test_the_bitwise_operators_in_comments_strings_declarations_and_macros_are_not_code(self):
        src = ('#define M(a) a & ~3\nint f(int x, int y)\n{\n  // x & y ~x\n  /* x | y */\n'
               '  const char *s = "a & ~b ^ c";\n  return x;\n}\nint g(int a, int &r);\nint h = 1 | ~2;\n')
        self.assertEqual([m for m in mu.mutants_of(src, "t.c") if m.op in BITWISE_OPS], [])

    def test_the_operators_are_mutants_of_contract_arguments_too(self):
        src = ("int f(int x, int y) CERASTES_REQUIRES((x & y) >= 0) CERASTES_ENSURES(r, r == (x | ~y))\n{\n"
               "  CERASTES_CHECK((x ^ y) != 0);\n  return x | ~y;\n}\n")
        made = [m for m in mu.mutants_of(src, "t.c") if m.op in BITWISE_OPS]
        self.assertEqual(sorted((m.op, m.original) for m in made),
                         [("drop-complement", "~"), ("drop-complement", "~"), ("swap-bitwise", "&"),
                          ("swap-bitwise", "^"), ("swap-bitwise", "|"), ("swap-bitwise", "|")])

    def test_a_bitwise_mutant_is_never_in_the_safe_direction_bucket(self):
        # the clauses are linear but for the bitwise operator; with `&`, `|`, `^`, `~` outside `_LINEAR_OPS` they are unknown
        src = ("#include <cerastes.h>\n"
               "int f(int x, int y) CERASTES_REQUIRES(x > 0 && y > 0) CERASTES_ENSURES(r, (r & 1) >= 0)\n{\n"
               "  CERASTES_CHECK((x | y) > 0);\n  CERASTES_CHECK(~x < 0);\n  return x & y;\n}\n")
        made = [m for m in mu.mutants_of(src, "t.c") if m.op in BITWISE_OPS]
        self.assertEqual(len(made), 4)
        for m in made:
            self.assertFalse(mu.is_safe_direction(m, src), m.id)

    def test_the_grid_does_not_model_bitwise_operators(self):
        allowed = frozenset({"x", "y"})
        for clause in ("x & y > 0", "x | y > 0", "x ^ y > 0", "~x < 0", "x > 0"):
            self.assertEqual(mu.clause_is_modelled(clause, allowed), clause == "x > 0", clause)
        for op in ("&", "|", "^", "~"):
            self.assertNotIn(op, mu._LINEAR_OPS)

    def test_the_older_operators_still_see_a_bitwise_expression(self):
        src = body("  return (x & 3) == 0 ? x | 1 : y;")
        got = sorted({m.op for m in mu.mutants_of(src, "t.c")})
        self.assertEqual(got, ["delete-stmt", "literal", "relop", "swap-arms", "swap-bitwise"])

    def test_every_bitwise_mutant_differs_from_its_original_and_ids_are_unique(self):
        src = body("  int a = x & ~y | y ^ 3;\n  return ~a & (x | y);")
        made = mu.mutants_of(src, "t.c")
        self.assertEqual(len({m.id for m in made}), len(made))
        bit = [m for m in made if m.op in BITWISE_OPS]
        self.assertEqual(len(bit), 7)
        for m in bit:
            self.assertNotEqual(m.apply(src), src, m.id)
            parsed = mu.ID_RE.match(m.id)
            self.assertIsNotNone(parsed, m.id)
            self.assertEqual(parsed.group("op"), m.op)
            self.assertIn(m.op, mu.OPS)

    def test_a_source_without_bitwise_operators_gains_no_bitwise_mutant(self):
        self.assertEqual([m for m in mu.mutants_of(SAMPLE, "t.c") if m.op in BITWISE_OPS], [])
        self.assertEqual([m for m in mu.mutants_of(body("  return x && y || !x;"), "t.c")
                          if m.op in BITWISE_OPS], [])

    def test_the_operators_are_documented_where_the_readers_look(self):
        doc = Path(mu.__file__).read_text().split('"""')[1]
        readme = (Path(mu.__file__).resolve().parent.parent / "tests" / "README.md").read_text()
        for op in BITWISE_OPS:
            self.assertIn(f"`{op}`", doc)
            self.assertIn(f"`{op}`", readme)
            self.assertIn(op, mu.OPS)


# ---------------------------------------------------------------------------
# Typed locals in a `check` (tests/README.md, "Typed locals in a `check`", rules 1 to 7)
# ---------------------------------------------------------------------------

def check_program(statements, params="int x", head="", tail=""):
    """A function `f` with `statements` as its body; `head` is file text before it (includes first)."""
    return f"#include <cerastes.h>\n{head}int f({params})\n{{\n{statements}\n  return 0;\n}}\n{tail}"


CHECK_X = "  CERASTES_CHECK(x <= 5);"


def shadowing(decl, check=CHECK_X, **kw):
    """`decl` in a block inside `f`, with the check after it in the same block: it sees what `decl` declares."""
    return check_program(f"  {{\n    {decl}\n  {check}\n  }}", **kw)


def check_keys(src):
    """The offset of the first character after the `(` of each `CERASTES_CHECK(` or `assert(` of `src`."""
    return [m.end() for m in re.finditer(r"\b(?:CERASTES_CHECK|assert)\s*\(", src)
            if not src[src.rfind("\n", 0, m.start()) + 1:m.start()].lstrip().startswith("#")]


class TypedCase(unittest.TestCase):
    def assert_typing(self, src, expected, name="x"):
        """The mutant `5` -> `6` of the one check or assert of `src` that reads `name <= 5` is bucketed exactly
        when `expected`, and `typed_clauses` says the same of `name`."""
        (mutant,) = [m for m in mu.mutants_of(src, "x.c") if "literal:5->6" in m.id
                     and re.search(rf"(?:CERASTES_CHECK|assert)\s*\(\s*{name} <= $", src[:m.start])]
        key = next(k for k in reversed(check_keys(src)) if k <= mutant.start)
        typed = mu.typed_clauses(src).get(key, {})
        self.assertEqual(name in typed, expected, f"typed_clauses of\n{src}\nis {typed}")
        self.assertEqual(mu.is_safe_direction(mutant, src), expected, f"is_safe_direction of\n{src}")

    def table(self, cases, expected, name="x"):
        for label, src in cases:
            with self.subTest(label, expected=expected):
                self.assert_typing(src, expected, name)


class TypedLocalsTests(TypedCase):
    """One case that is bucketed and one that is not for every clause of rules 1 to 7: removing a rule, or a
    part of it, makes a test fail."""

    # -- rule 1: the walk, its scopes, and what it does not reach ---------------------------------------

    def test_rule1_a_check_that_is_a_statement_of_its_own_is_reached(self):
        self.table([(label, check_program(body, params="int x, int c")) for label, body in (
            ("top", CHECK_X),
            ("nested block", "  { {\n" + CHECK_X + "\n  } }"),
            ("unbraced if", "  if (c)\n" + CHECK_X),
            ("unbraced else", "  if (c) { } else\n" + CHECK_X),
            ("unbraced while", "  while (c)\n" + CHECK_X),
            ("unbraced for", "  for (int i = 0; i < c; i++)\n" + CHECK_X),
            ("do", "  do\n" + CHECK_X + "\n  while (0);"),
            ("switch case", "  switch (c) {\n  case 1:\n" + CHECK_X + "\n    break;\n  default:\n    break;\n  }"),
            ("after a label", "  goto out;\n out:\n" + CHECK_X),
            ("after a return", "  return 1;\n" + CHECK_X),
            ("beside a lambda that does not name it", "  auto h = [](int z) { return z; };\n" + CHECK_X),
        )], True)

    def test_rule1_a_check_in_a_lambda_a_nested_function_or_a_statement_expression_is_not_reached(self):
        self.table([(label, check_program(body)) for label, body in (
            ("lambda", "  auto h = [] {\n" + CHECK_X + "\n  };"),
            ("lambda with parameters", "  auto h = [](unsigned x) {\n" + CHECK_X + "\n  };"),
            ("lambda as an argument", "  g([&] {\n" + CHECK_X + "\n  });"),
            ("nested function", "  int h(unsigned x) {\n" + CHECK_X + "\n    return 0;\n  }"),
            ("statement expression", "  int q = ({\n" + CHECK_X + "\n    1; });"),
        )], False)

    def test_rule1_an_assert_in_a_lambda_with_an_init_capture_is_not_reached(self):
        src = check_program("  auto h = [x = 3u]() {\n    assert(x <= 5);\n  };", head="#include <assert.h>\n")
        self.assert_typing(src, False)
        self.assert_typing(check_program("  auto h = [y = 3u]() {\n    return y;\n  };\n  assert(x <= 5);",
                                         head="#include <assert.h>\n"), True)

    def test_rule1_a_name_is_visible_only_in_its_scope(self):
        self.table([(label, check_program(body, params="int x, int c")) for label, body in (
            ("ended block", "  {\n    unsigned x = 1;\n  }\n" + CHECK_X),
            ("ended if body", "  if (c) {\n    unsigned x = 1;\n  }\n" + CHECK_X),
            ("ended for head", "  for (unsigned x = 0; x < 2; x++) {\n  }\n" + CHECK_X),
            ("ended unbraced for", "  for (unsigned x = 0; x < 2; x++)\n    c++;\n" + CHECK_X),
            ("ended while body", "  while (c) {\n    unsigned x = 1;\n  }\n" + CHECK_X),
            ("ended switch body", "  switch (c) {\n    unsigned x;\n  default:\n    break;\n  }\n" + CHECK_X),
            ("ended do body", "  do {\n    unsigned x = 1;\n  } while (0);\n" + CHECK_X),
        )], True)
        self.table([(label, check_program(body, params="int x, int c")) for label, body in (
            ("in the block", "  {\n    unsigned x = 1;\n" + CHECK_X + "\n  }"),
            ("in a block inside it", "  {\n    unsigned x = 1;\n    {\n" + CHECK_X + "\n    }\n  }"),
            ("in the for body", "  for (unsigned x = 0; x < 2; x++) {\n" + CHECK_X + "\n  }"),
            ("in the unbraced for body", "  for (unsigned x = 0; x < 2; x++)\n" + CHECK_X),
            ("in the while body", "  while (c) {\n    unsigned x = 1;\n" + CHECK_X + "\n  }"),
        )], False)

    def test_rule1_a_for_variable_ends_with_the_loop(self):
        # a reader without a scope for the `for` head would find the loop's `int y` after the loop
        head = "  unsigned y = 1;\n  for (int y = 0; y < 2; y++) {\n  }\n"
        self.assert_typing(check_program(head + "  CERASTES_CHECK(y <= 5);"), False, "y")
        self.assert_typing(check_program("  unsigned y = 1;\n  for (int y = 0; y < 2; y++)\n"
                                         "  CERASTES_CHECK(y <= 5);"), True, "y")

    def test_rule1_an_unbraced_branch_has_a_scope_of_its_own(self):
        # `T(x);` as a branch is a declaration in a scope of its own, so it is not a redeclaration of the parameter
        for head in ("if (c)", "while (c)", "for (;;)", "switch (c)", "if (c) { } else"):
            with self.subTest(head):
                self.assert_typing(check_program(f"  {head}\n    T(x);\n{CHECK_X}", params="int x, int c"), False)
                self.assert_typing(check_program(f"  {head}\n    T(z);\n{CHECK_X}", params="int x, int c"), True)

    # -- rule 2: what is typed --------------------------------------------------------------------------

    def test_rule2_each_signed_builtin_type_is_typed(self):
        self.table([(t, check_program(f"  {t} y = 1;\n  CERASTES_CHECK(y <= 5);")) for t in (
            "int", "signed", "signed int", "signed char", "short", "short int", "signed short", "long",
            "long int", "signed long", "long long", "long long int", "signed long long int", "int long",
        )], True, "y")

    def test_rule2_signed_parameters_of_each_width(self):
        self.table([(t, check_program(CHECK_X, params=f"{t} x")) for t in (
            "signed char", "short", "long", "long long", "const signed char")], True)

    def test_rule2_the_qualifiers_and_the_marks_that_may_stand_beside_the_type(self):
        self.table([(d, check_program(f"  {d}\n  CERASTES_CHECK(y <= 5);")) for d in (
            "const int y = x;", "int const y = x;", "static int y;", "register int y = x;", "constexpr int y = 1;",
            "static const long y = 1;", "const static signed char y = 1;", "CERASTES_UNINIT int y;",
            "[[maybe_unused]] int y = 1;", "CERASTES_UNINIT static short y;",
        )], True, "y")

    def test_rule2_a_ghost_declaration_is_typed(self):
        self.table([(d, check_program(f"  {d}\n  CERASTES_CHECK(y <= 5);")) for d in (
            "CERASTES_GHOST(int y = x);", "CERASTES_GHOST(const long y = x);", "CERASTES_GHOST(int a = 3, y = 4);",
        )], True, "y")
        self.assert_typing(shadowing("CERASTES_GHOST(unsigned x = 3);"), False)
        self.assert_typing(shadowing("CERASTES_GHOST(unsigned a = 3, x = 4);"), False)
        self.assert_typing(shadowing("CERASTES_GHOST(int a = 3, x = 4);"), True)

    def test_rule2_each_declarator_is_read_for_itself(self):
        self.table([(d, check_program(f"  {d}\n  CERASTES_CHECK(y <= 5);")) for d in (
            "int a = 1, y = 2;", "int y = 1, z = 2;", "int *p = &x, y = 3;", "int &r = x, y = 3;",
            "int a[] = {1, 2}, y = 3;", "int a = g(1, 2), y = 3;", "int y = (x, 3);", "int y = x > 0 ? x : 1;",
            "int y = {3};", "int y{3};", "int y {3}, z {4};", "int a = {1}, y = {2};",
        )], True, "y")
        self.table([(d, check_program(f"  {d}\n  CERASTES_CHECK(p <= 5);")) for d in (
            "int *p = &x, y = 3;", "int y = 3, *p = &y;", "int &p = x, y = 3;", "int y = 3, p[2];")],
            False, "p")

    def test_rule2_a_for_variable_and_two_loops_that_reuse_a_name(self):
        self.assert_typing(check_program("  for (int y = 0; y < x; y++) {\n  CERASTES_CHECK(y <= 5);\n  }"),
                           True, "y")
        loops = ("  for (int y = 0; y < x; y++) {\n  CERASTES_CHECK(y <= 5);\n  }\n"
                 "  for (int y = 0; y < x; y++) {\n  CERASTES_CHECK(y <= 5);\n  }")
        src = check_program(loops)
        self.assertEqual(["y" in mu.typed_clauses(src).get(k, {}) for k in check_keys(src)], [True, True], src)
        # the same with the second loop's variable unsigned: each use sees its own
        src = check_program(loops[::-1].replace("y tni", "y dengisnu", 1)[::-1])
        self.assertEqual(["y" in mu.typed_clauses(src).get(k, {}) for k in check_keys(src)], [True, False], src)

    def test_rule2_the_innermost_visible_declaration_decides(self):
        self.assert_typing(check_program("  unsigned y = 1;\n  {\n    int y = 2;\n  CERASTES_CHECK(y <= 5);\n  }"),
                           True, "y")
        self.assert_typing(check_program("  int y = 1;\n  {\n    unsigned y = 2;\n  }\n  CERASTES_CHECK(y <= 5);"),
                           True, "y")
        self.assert_typing(check_program("  int y = 1;\n  {\n    unsigned y = 2;\n  CERASTES_CHECK(y <= 5);\n  }"),
                           False, "y")
        self.assert_typing(check_program("  unsigned y = 1;\n  {\n    int y = 2;\n  }\n  CERASTES_CHECK(y <= 5);"),
                           False, "y")
        # a parameter shadowed by a signed local, and by an unsigned one, and after that one has ended
        self.assert_typing(shadowing("int x = 3;"), True)
        self.assert_typing(shadowing("unsigned x = 3;"), False)
        self.assert_typing(check_program("  {\n    unsigned x = 3;\n  }\n" + CHECK_X), True)

    # -- rule 3: what is never typed -------------------------------------------------------------------

    NOT_TYPED = (
        "bool {n} = true;", "_Bool {n} = 1;", "char {n} = 1;", "unsigned {n} = 1;", "unsigned int {n} = 1;",
        "unsigned char {n} = 1;", "unsigned short {n} = 1;", "unsigned long {n} = 1;",
        "unsigned long long {n} = 1;", "long unsigned {n} = 1;", "int unsigned {n} = 1;", "const unsigned {n} = 1;",
        "unsigned const {n} = 1;", "int8_t {n} = 1;", "int32_t {n} = 1;", "size_t {n} = 1;", "myint {n} = 1;",
        "auto {n} = 1;", "volatile int {n} = 1;", "const volatile int {n} = 1;", "int volatile {n} = 1;",
        "extern int {n};", "thread_local int {n};", "static thread_local int {n};", "static _Thread_local int {n};",
        "int *{n} = 0;", "const int *{n} = 0;", "int * const {n} = 0;", "int &{n} = u;", "int &&{n} = 1;",
        "int {n}[3];", "int {n}[] = {{1, 2}};", "[[gnu::aligned(8)]] int {n};", "[[deprecated]] int {n};",
        "[[maybe_unused, gnu::aligned(8)]] int {n};", "__attribute__((unused)) int {n};",
        "int __attribute__((mode(QI))) {n};", "_Atomic int {n};", "__int128 {n};", "float {n};", "double {n};",
        "long double {n};", "_BitInt(8) {n};", "enum E {n};", "struct S {n};", "unsigned &{n} = u;",
        "unsigned a = 1, {n} = 3;",
    )

    def test_rule3_these_declarations_are_never_typed(self):
        self.table([(d, shadowing(d.format(n="x"))) for d in self.NOT_TYPED], False)

    def test_rule3_the_same_declarations_of_another_name_do_not_disturb(self):
        self.table([(d, shadowing(d.format(n="z"))) for d in self.NOT_TYPED], True)

    def test_rule3_a_name_declared_later_is_not_typed(self):
        self.assert_typing(check_program("  CERASTES_CHECK(y <= 5);\n  int y = 1;"), False, "y")
        self.assert_typing(check_program("  int y = 1;\n  CERASTES_CHECK(y <= 5);"), True, "y")
        # and a later unsigned `x` does not hide the parameter before it
        self.assert_typing(check_program(CHECK_X + "\n  {\n    unsigned x = 1;\n  }"), True)

    def test_rule3_a_name_whose_scope_has_ended_is_not_typed(self):
        for body in ("  {\n    int y = 1;\n  }\n", "  for (int y = 0; y < 2; y++) {\n  }\n",
                     "  if (x) {\n    int y = 1;\n  }\n", "  while (x) {\n    int y = 1;\n  }\n",
                     "  switch (x) {\n  case 1: {\n    int y = 1;\n  }\n  }\n"):
            with self.subTest(body):
                self.assert_typing(check_program(body + "  CERASTES_CHECK(y <= 5);"), False, "y")

    def test_rule3_a_global_is_not_typed(self):
        self.assert_typing(check_program("  CERASTES_CHECK(y <= 5);", head="int y;\n"), False, "y")
        self.assert_typing(check_program("  CERASTES_CHECK(y <= 5);"), False, "y")
        self.assert_typing(check_program("  int y = 1;\n  CERASTES_CHECK(y <= 5);", head="unsigned y;\n"), True, "y")

    def test_rule3_the_parameters_of_another_function_are_not_typed(self):
        src = check_program("  CERASTES_CHECK(y <= 5);", head="int g(int y) { return y; }\n")
        self.assert_typing(src, False, "y")

    # -- rule 4: what the reader cannot parse is unknown in the whole function ------------------------------

    UNPARSEABLE = (
        "auto [{n}, q] = p();", "auto &[{n}, q] = s;", "typeof(1u) {n} = 3;", "typeof_unqual(1u) {n} = 3;",
        "__typeof__(1u) {n} = 3;", "decltype(1u) {n} = 3;", "W<int> {n} = 3;", "W<W<int>> {n};", "ns::T {n} = 3;",
        "::T {n} = 3;", "std::size_t {n} = 3;", "int ({n}) = 3;", "unsigned (*{n})(int) = 0;", "enum {{ {n} = 3 }};",
        "enum E {{ {n} }};", "enum class E {{ {n} }};", "struct S {{ int {n}; }};", "union U {{ int {n}; }} u;",
        "int y = sizeof(enum E : int {{ {n} = 3 }});", "int y = sizeof(enum {{ {n} = 3 }});",
        "while (sizeof(enum {{ {n} = 3 }})) {{ break; }}", "if (std::size_t {n} = g()) {{ }}",
        "if (unsigned {n} = g(); {n} > 1) {{ }}", "if (int {n} = g()) {{ }}", "while (unsigned {n} = g()) {{ }}",
        "switch (int {n} = g()) {{ default: break; }}", "for (; unsigned {n} = g(); ) {{ }}",
        "if (c) unsigned {n} = 3;", "if (c) int {n} = 3;", "if (c) ; else int {n} = 1;", "while (c) int {n} = 0;",
        "[[cerastes::ghost(unsigned {n} = 3)]];", "[[cerastes::ghost(int {n} = 3)]];",
        "int {n} = 1; int {n} = 2;", "unsigned {n} = 1; int {n} = 2;",
        "if (U({n}) = 3) {{ }}", "if (U({n}){{3}}) {{ }}", "while (U({n}) = 3) {{ break; }}",
        "switch (U({n}) = 3) {{ default: break; }}", "for (; U({n}) = 3;) {{ break; }}",
        "if (decltype(0u)({n}) = 3) {{ }}",
    )

    @staticmethod
    def later(decl):
        """The check comes first and `decl` in a block after it: only "in the whole function" refuses it."""
        return check_program(f"{CHECK_X}\n  {{\n    {decl}\n  }}", params="int x, int c")

    def test_rule4_a_name_in_such_a_declaration_is_unknown_wherever_the_check_is(self):
        self.table([(d, self.later(d.format(n="x"))) for d in self.UNPARSEABLE], False)

    def test_rule4_another_name_in_the_same_shape_does_not_disturb(self):
        twice = ("int {n} = 1; int {n} = 2;", "unsigned {n} = 1; int {n} = 2;")
        self.table([(d, self.later(d.format(n="z"))) for d in self.UNPARSEABLE if d not in twice], True)

    def test_rule4_the_task_shapes_inside_the_scope_of_the_check(self):
        self.table([(d, shadowing(d)) for d in (
            "auto [x, y] = p();", "typeof(1u) x = 3;", "W<int> x = 3;", "enum { x = 3 };",
        )], False)

    def test_rule4_a_declarator_in_parentheses_in_a_condition_hides_the_parameter_in_its_body(self):
        # `if (U(x) = 3)` declares a `U x`: the check in the body reads that one, not the parameter
        for head in ("if (U(x) = 3)", "if (U(x){3})", "if (N::U(x) = 3)", "if (W<unsigned>(x) = 3)",
                     "if (decltype(0u)(x) = 3)", "while (U(x) = 3)", "switch (U(x) = 3)", "for (; U(x) = 3;)"):
            with self.subTest(head):
                self.assert_typing(check_program(f"  {head} {{\n{CHECK_X}\n  }}"), False)
                self.assert_typing(check_program(f"  {head.replace('(x)', '(z)')} {{\n{CHECK_X}\n  }}"), True)

    def test_rule2_a_using_enum_declaration_hides_the_parameter(self):
        # the enumerator `x` is the innermost declaration in the block, and it is no local of a signed type
        head = "namespace N {\nenum E { x = 3 };\n}\n"
        self.assert_typing(shadowing("using enum N::E;", head=head), False)

    def test_rule4_a_using_declaration_brings_an_unread_name_into_scope(self):
        head = "namespace N {\nunsigned x = 3;\n}\n"
        self.assert_typing(shadowing("using N::x;", head=head), False)

    def test_rule4_a_name_declared_twice_in_one_scope(self):
        # the parameters belong to the scope of the function's outermost block
        self.assert_typing(check_program("  int x = 3;\n" + CHECK_X), False)
        self.assert_typing(check_program("  unsigned x = 3;\n" + CHECK_X), False)
        self.assert_typing(shadowing("int x = 3;"), True)
        self.assert_typing(check_program("  int y = 1;\n  int y = 2;\n  CERASTES_CHECK(y <= 5);"), False, "y")
        self.assert_typing(check_program("  int y = 1;\n  {\n    int y = 2;\n  CERASTES_CHECK(y <= 5);\n  }"),
                           True, "y")

    def test_rule4_another_attribute_after_the_type_types_no_declarator(self):
        for name in ("x", "y"):
            with self.subTest(name):
                check = f"  CERASTES_CHECK({name} <= 5);"
                self.assert_typing(shadowing("int [[gnu::mode(QI)]] x = 3, y = 1;", check=check), False, name)
                self.assert_typing(shadowing("int x = 3, y = 1;", check=check), True, name)

    def test_rule4_a_range_for_variable_that_is_not_signed(self):
        for decl in ("unsigned x", "auto x", "auto &x", "const auto x", "auto [x, y]"):
            with self.subTest(decl):
                self.assert_typing(check_program(f"  for ({decl} : a) {{\n  {CHECK_X}\n  }}"), False)

    # -- rule 5: `T(x);` may declare x ---------------------------------------------------------------------

    def test_rule5_in_a_nested_block_an_unknown_T_may_declare_x(self):
        self.assert_typing(shadowing("T(x);"), False)
        self.assert_typing(self.later("T(x);"), False)
        self.assert_typing(self.later("T(z);"), True)
        self.assert_typing(self.later("T(x);").replace("T(x);", "T(x); T(x);"), False)

    def test_rule5_in_the_outermost_block_x_is_already_declared_in_that_scope(self):
        self.assert_typing(check_program("  T(x);\n" + CHECK_X), True)
        self.assert_typing(check_program("  int y = 1;\n  T(y);\n  CERASTES_CHECK(y <= 5);"), True, "y")
        self.assert_typing(check_program("  T(y);\n  CERASTES_CHECK(y <= 5);"), False, "y")

    def test_rule5_x_declared_in_the_same_nested_block_makes_it_an_error_and_so_not_a_declaration(self):
        self.assert_typing(shadowing("int x = 1;\n    T(x);"), True)
        # declared in an outer block only: `T(x);` may still declare it
        self.assert_typing(check_program("  {\n    int x = 1;\n    {\n      T(x);\n    }\n  " + CHECK_X + "\n  }"),
                           False)

    def test_rule5_a_function_the_file_declares(self):
        for head in ("void h(int);\n", "extern void h(int);\n", "static void h(int a) { (void)a; }\n",
                     "void h(int);\nint g(int a) { h(a); return a; }\n"):
            with self.subTest(head):
                self.assert_typing(shadowing("h(x);", head=head), True)
                self.assert_typing(self.later("h(x);").replace("int f(", head + "int f(", 1), True)

    def test_rule5_T_must_be_able_to_be_only_a_function(self):
        declared = "void h(int);\n"
        cases = (
            # the name stands somewhere without a `(` after it
            ("a typedef in the body", declared, "typedef unsigned h;\n    h(x);"),
            ("a local pointer of that name", declared, "void (*h)(int) = 0;\n    h(x);"),
            ("its address elsewhere", declared + "void (*hp)(int) = h;\n", "h(x);"),
            ("a class of that name", declared + "struct h;\n", "h(x);"),
            # a `(` after the name everywhere, but the file has a namespace
            ("a namespace", declared + "namespace N { }\n", "h(x);"),
            # not declared as a function at all
            ("only called", "int g(int a) { h(a); return a; }\n", "h(x);"),
        )
        for label, head, body in cases:
            with self.subTest(label):
                self.assert_typing(check_program(f"{CHECK_X}\n  {{\n    {body}\n  }}", head=head), False)

    def test_rule5_the_body_declares_T_again_in_an_outer_block(self):
        src = check_program("  typedef unsigned h;\n" + CHECK_X + "\n  {\n    h(x);\n  }", head="void h(int);\n")
        self.assert_typing(src, False)

    def test_rule5_a_check_of_a_bare_name_is_a_check_not_a_declaration(self):
        src = check_program("  int y = 1;\n  {\n    CERASTES_CHECK(y);\n  }\n  CERASTES_CHECK(x <= 5);")
        first, _ = check_keys(src)
        self.assertIn("y", mu.typed_clauses(src).get(first, {}))
        self.assert_typing(check_program("  {\n    CERASTES_CHECK(x);\n  }\n" + CHECK_X), True)

    # -- rule 6: what stops every clause of a function, or of a file -------------------------------------

    def test_rule6_a_directive_other_than_pragma_inside_the_function(self):
        for directive in ("#ifdef A\n#endif", "#ifndef A\n#endif", "#if 0\n  unsigned x;\n#endif", "#define Q 1",
                          "#undef Q", "#line 100", "  #  define Q 1", "#include <stdio.h>"):
            with self.subTest(directive):
                self.assert_typing(check_program(f"{directive}\n{CHECK_X}"), False)
                self.assert_typing(check_program(f"{CHECK_X}\n{directive}"), False)
        for directive in ("#pragma GCC diagnostic push", "#  pragma unroll"):
            with self.subTest(directive):
                self.assert_typing(check_program(f"{directive}\n{CHECK_X}"), True)

    def test_rule6_a_directive_outside_the_function_does_not_matter(self):
        self.assert_typing(check_program(CHECK_X, head="#ifdef A\n#endif\n", tail="#if 0\n#endif\n"), True)
        self.assert_typing(check_program(CHECK_X, head="// #include \"h.h\"\n/* #include \"h.h\" */\n"), True)

    def test_rule6_a_macro_the_file_defines(self):
        for define in ("#define N 5 + 1", "#define N (5)", "#define N x", "#define N 0x5", "#define N",
                       "#define N(a) 5", "#define N unsigned"):
            body = "  int y = N(1);\n" if "(a)" in define else "  int y = N;\n"
            with self.subTest(define):
                self.assert_typing(check_program(body + CHECK_X, head=define + "\n"), False)
        self.assert_typing(check_program("  int y = N;\n" + CHECK_X, head="#define N 5\n"), True)
        self.assert_typing(check_program(CHECK_X, head="#define N(a) 5\n#define M x\n"), True)

    def test_rule6_a_macro_used_in_another_function_does_not_matter(self):
        head = "#define M(a) a\nint g(int a) { return M(a); }\n"
        self.assert_typing(check_program(CHECK_X, head=head), True)

    def test_rule6_a_macro_that_declares_a_name(self):
        src = check_program("  {\n    DECL;\n  " + CHECK_X + "\n  }", head="#define DECL unsigned x = 3\n")
        self.assert_typing(src, False)

    def test_rule6_a_template(self):
        self.assert_typing(f"#include <cerastes.h>\ntemplate <class T>\nint f(int x)\n{{\n{CHECK_X}\n  return 0;\n}}\n",
                           False)
        self.assert_typing("#include <cerastes.h>\ntemplate <class T>\nstruct S {\n  int m(int x)\n  {\n"
                           f"{CHECK_X}\n    return 0;\n  }}\n}};\n", False)
        other = "template <class T>\nT g(T a) { return a; }\n"
        self.assert_typing(check_program(CHECK_X, head=other), True)

    def test_rule6_a_statement_the_reader_does_not_know(self):
        for stmt in ("try {\n  } catch (...) {\n  }", "asm(\"\");", "__asm__ volatile(\"nop\");"):
            with self.subTest(stmt):
                self.assert_typing(check_program(f"  {stmt}\n{CHECK_X}"), False)
                self.assert_typing(check_program(f"{CHECK_X}\n  {stmt}"), False)
        for stmt in ("switch (x) {\n  case 1:\n    break;\n  }", "switch (x) {\n  case 1 ... 3:\n    break;\n  }",
                     "for (;;) {\n    break;\n  }",
                     "while (x) {\n    continue;\n  }", "goto end;\n end:;", "if (x) { } else if (x) { } else { }"):
            with self.subTest(stmt):
                self.assert_typing(check_program(f"  {stmt}\n{CHECK_X}"), True)

    def test_rule6_an_include_of_anything_but_the_standard_headers_stops_the_file(self):
        for include in ('#include "h.h"', '#  include "h.h"', "#include <headers/h.h>", "#include <sys/types.h>",
                        "#include <unistd.h>", "#include <gtest/gtest.h>", "#include HEADER", "%:include \"h.h\""):
            for where in ("head", "tail"):
                with self.subTest(include, where=where):
                    self.assert_typing(check_program(CHECK_X, **{where: include + "\n"}), False)

    def test_rule6_the_standard_headers_cerastes_and_vlibc_do_not_stop_the_file(self):
        for header in ("stddef.h", "stdint.h", "stdio.h", "limits.h", "stdbool.h", "stdlib.h", "string.h",
                       "cstdint", "climits", "cstddef", "vector", "utility", "cerastes.h", "vlibc/stdlib.h",
                       "vlibc/string.h", "assert.h", "cassert"):
            with self.subTest(header):
                self.assert_typing(check_program(CHECK_X, head=f"#include <{header}>\n"), True)

    def test_rule6_a_digraph_anywhere_in_the_file(self):
        for label, src in (
                ("directive", check_program(CHECK_X, head="%:define Q 1\n")),
                ("brackets", check_program("  int a<:2:>;\n" + CHECK_X)),
                ("braces", check_program("  <% int z; %>\n" + CHECK_X)),
                ("in another function", check_program(CHECK_X, head="int g(int a<:1:>) { return 0; }\n"))):
            with self.subTest(label):
                self.assert_typing(src, False)
        self.assert_typing(check_program('  const char *s = "%: <% %> <: :>";\n  int a[2];\n' + CHECK_X), True)

    def test_rule6_a_macro_of_the_verify_options(self):
        for options, expected in (("-DDECL=unsigned", False), ("--strict-init -DX", False), ("--strict-init", True),
                                  ("'-'DDECL=unsigned", False), ("'-D", False)):
            with self.subTest(options):
                self.assert_typing(f"// verify-options: {options}\n" + check_program(CHECK_X), expected)
        self.assert_typing(check_program("  // verify-options: -DX\n" + CHECK_X), True)  # not a header line

    def test_rule4_an_assignment_in_a_condition_is_taken_for_a_declaration(self):
        for stmt, expected in (("if (x = c) { }", False), ("while (x == c) { }", True), ("if ((x = c) > 1) { }", True)):
            with self.subTest(stmt):
                self.assert_typing(check_program(f"  {stmt}\n{CHECK_X}", params="int x, int c"), expected)

    # -- found by Audit 1 (2026-12-23), each with a program that `cerastes verify` accepts --------------

    def test_a_type_name_followed_by_an_attribute_declares_the_name_after_it(self):
        for decl in ("T [[]] x = 4;", "const T [[]] x = 4;", "static T [[a]] x = 4;", "enum E [[]] x = A;", "int x [[a]] = 4;",
                     "CERASTES_GHOST(T [[]] x = 4);"):
            with self.subTest(decl):
                self.assert_typing(shadowing(decl), False)
        self.assert_typing(check_program(f"  for (T [[]] x = 4; ; ) {{\n{CHECK_X}\n  }}"), False)

    def test_an_annotation_that_is_not_known_to_declare_nothing_stops_the_function(self):
        for stmt in ("CERASTES_LEMMA(unsigned x = 4)", "CERASTES_LEMMA(unsigned x = 4);", "CERASTES_GHOST(unsigned x = 4)",
                     "CERASTES_NEW(x);", "CERASTES_NEW", "[[__cerastes__::__ghost__(unsigned x = 4)]];",
                     "[[cerastes::check(true), cerastes::ghost(unsigned x = 4)]];"):
            with self.subTest(stmt):
                self.assert_typing(shadowing(stmt), False)
        for stmt in ("CERASTES_FOLD(p(c));", "CERASTES_UNFOLD(p(c));", "CERASTES_INVARIANT(x > 1) while (c) { }",
                     "[[cerastes::invariant(x > 1)]] while (c) { }", "[[cerastes::check(x > 1)]];"):
            with self.subTest(stmt):
                self.assert_typing(check_program(f"  {stmt}\n{CHECK_X}", params="int x, int c"), True)

    def test_a_comma_inside_an_initializer_starts_no_declarator(self):
        # `unsigned x` is the parameter and the declaration is in a block of its own: a reader that takes the comma for
        # the next declarator types the x of the check as an int
        for decl in ("int a = c ? y++, x = 4 : 2;", "int a = W<1, x, 2>::v;", "int a = h<1, x, 2>();",
                     "int a = 1, W<1, x, 2>::*p = nullptr;", "int *W<1, x, 2>::*p = nullptr;"):
            with self.subTest(decl):
                src = check_program(f"  int y = 0;\n  {{\n  {decl}\n{CHECK_X}\n  }}", params="unsigned x, int c")
                self.assert_typing(src, False)
        # and one that stops there keeps the outer `int x`, though this comma does separate two declarators
        self.assert_typing(check_program(f"  {{\n  unsigned a = c ? 1 : 2, x = 4;\n{CHECK_X}\n  }}", params="int x, int c"), False)
        self.assert_typing(check_program(f"  int a = c + 1, x = 4;\n{CHECK_X}", params="int c"), True)

    def test_a_variable_named_like_a_word_of_python_is_not_modelled(self):
        # Python reads `not + 5 <= 5` as `not (5 <= 5)`: `5->6` looked weaker and is stronger in C
        for name, clause, needle in (("not", "not + 5 <= 5", "literal:5->6"), ("True", "True == 2 || x >= 0", "literal:2->1"),
                                     ("__debug__", "__debug__ <= 5", "literal:5->6")):
            with self.subTest(name):
                src = check_program(f"  int {name} = x;\n  CERASTES_CHECK({clause});")
                found = [m for m in mu.mutants_of(src, "x.c") if needle in m.id]
                self.assertTrue(found)
                self.assertFalse(any(mu.is_safe_direction(m, src) for m in found))
                self.assertFalse(mu.clause_is_modelled(clause, frozenset({name, "x"})))

    def test_a_name_that_ends_like_a_suffixed_literal_keeps_its_letters(self):
        # `v1l` is not `v1` with a suffix: the clauses are incomparable (v1 = 7, v1l = 5), and looked weaker
        self.assertEqual(mu.clause_relation("v1 <= 5 || v1l == 5", "v1 <= 5 || v1l == 6"), "incomparable")
        self.assertEqual(mu.clause_relation("v1 <= 5L", "v1 <= 6L"), "weaker")

    def test_a_definition_refuses_the_names_of_its_statement_and_of_its_head(self):
        self.assert_typing(shadowing("enum E : unsigned { A } x = A;"), False)
        self.assert_typing(shadowing("struct S { int a; } v, x;"), False)
        self.assert_typing(shadowing("int z = sizeof(enum __attribute__((packed)) E : unsigned { x = 3 });"), False)
        self.assert_typing(shadowing("__extension__ using enum E;"), False)
        self.assert_typing(check_program(f"  for (enum E : unsigned {{ A }} x = A; x < 1; x++) {{\n{CHECK_X}\n  }}"), False)
        self.assert_typing(check_program("  switch (x) {\n  case sizeof(enum E : unsigned { x = 3 }):\n" + CHECK_X + "\n  }"), False)

    def test_an_if_with_an_initializer_that_has_no_equals_sign(self):
        self.assert_typing(check_program(f"  if (T x; c) {{\n{CHECK_X}\n  }}", params="int x, int c"), False)

    def test_a_directive_in_pieces_or_without_a_known_word(self):
        self.assert_typing(check_program(f"  {{ DECL;\n{CHECK_X} }}", head="#def\\\nine DECL unsigned x = 3\n"), False)
        self.assert_typing(check_program(CHECK_X, head="#/* a\n"), False)
        self.assert_typing(check_program(CHECK_X, head="#1x\n"), False)

    def test_a_bracket_in_the_parameter_list_does_not_move_the_signature(self):
        for params in ("unsigned x, int a[sizeof(struct { int q; })], int g(int x)", "unsigned x = unsigned{5}, int g(int x) = nullptr"):
            with self.subTest(params):
                src = check_program(CHECK_X, params=params)
                self.assert_typing(src, False)
                self.assertFalse(any(s.signed_params for s in mu.function_signatures(src)))
                src = src.replace("\n{", " CERASTES_REQUIRES(x >= 1)\n{", 1)
                self.assertFalse(any(mu.is_safe_direction(m, src) for m in mu.mutants_of(src, "x.c")))

    def test_a_raw_string_with_a_prefix_is_refused(self):
        for prefix in ("R", "u8R", "uR", "UR", "LR"):
            with self.subTest(prefix), self.assertRaises(mu.LexError):
                mu.lex(f'const char *s = {prefix}"(; unsigned x = 3; )";')
        self.assertEqual([t.kind for t in mu.lex('u8"a" L"b" R')], ["string", "string", "ident"])

    def test_rule7_the_include_comes_first_and_under_no_condition(self):
        use = "int f(int x)\n{\n  assert(x > 5);\n  return x;\n}\n"
        for before, after, expected in (
                ("#include <assert.h>\n", "", True), ("#pragma x\n#include <assert.h>\n#if A\n#endif\n", "", True),
                ("void (assert)(int b);\n", "#include <assert.h>\n", False),
                ("typeof(void) assert(int b);\n", "#include <assert.h>\n", False), ("", "#include <assert.h>\n", False),
                ("#if 0\n#include <assert.h>\n#endif\ntypeof(void) assert(int b);\n", "", False),
                ("#ifdef A\n#endif\n#include <assert.h>\n", "", False),
                ('#pragma push_macro("assert")\n#include <assert.h>\n#pragma pop_macro("assert")\n', "", False)):
            with self.subTest(before + "..." + after):
                src = before + use + after
                self.assertEqual(mu.assert_is_macro(src), expected)
                self.assertEqual({mu.is_safe_direction(m, src) for m in mu.mutants_of(src, "x.c") if m.op == "literal"
                                  and m.new == "4" or m.op == "delete-stmt" and "assert" in m.original}, {expected})

    def test_rule7_cerastes_check_is_the_macro_by_the_same_rule(self):
        # a function of the file may have the name: `cerastes verify` accepts the second and the third with its contract
        use = f"int f(int x)\n{{\n{CHECK_X}\n  return x;\n}}\n"
        push, pop = '#pragma push_macro("CERASTES_CHECK")\n', '#pragma pop_macro("CERASTES_CHECK")\n'
        for before, after, expected in (
                ("#include <cerastes.h>\n", "", True), ("void CERASTES_CHECK(int b) [[cerastes::requires(b == 0)]];\n", "", False),
                (push + "#include <cerastes.h>\n" + pop, "", False), ("", "#include <cerastes.h>\n", False),
                ("#if 0\n#include <cerastes.h>\n#endif\n", "", False), ("#include <cerastes.h>\n#undef CERASTES_CHECK\n", "", False)):
            with self.subTest(before + "..." + after):
                self.assert_typing(before + use + after, expected)

    def test_rule7_every_annotation_of_the_function_is_the_macro(self):
        # without <cerastes.h> the names are free: `typedef unsigned CERASTES_OWNING; ... CERASTES_OWNING x = 4;`
        for name, stmt in (("CERASTES_OWNING", "CERASTES_OWNING x = 4;"), ("CERASTES_FOLD", "CERASTES_FOLD(x); x = 4;"),
                           ("CERASTES_GHOST", "CERASTES_GHOST(x); x = 4;"), ("CERASTES_UNINIT", "CERASTES_UNINIT x = 4;")):
            check = "  assert(x - 3 <= 5);"
            body = f"int f(int x)\n{{\n  {{\n  {stmt}\n{check}\n  }}\n  return x;\n}}\n"
            with self.subTest(name):
                self.assertEqual(mu.typed_clauses(f"#include <assert.h>\ntypedef unsigned {name};\n{body}"), {})
                src = f'#pragma push_macro("{name}")\n#include <cerastes.h>\n#pragma pop_macro("{name}")\n{body}'
                self.assertEqual(mu.typed_clauses("#include <assert.h>\n" + src), {})
        self.assert_typing(check_program(f"  CERASTES_OWNING int *p = 0;\n{CHECK_X}"), True)

    def test_a_comment_that_may_end_elsewhere_stops_the_file(self):
        for comment, expected in (("// a note \\ \n", False), ("// a note \\\r\n", False), ("/* a *\\\n/ int y; /* b */\n", False),
                                  ("/* a *\\ \n/ int y; /* b */\n", False), ("// a note \\\n more\n", True),
                                  ("/* a \\\n b */\n", True), ("// a \\ b\n", True)):
            with self.subTest(comment):
                self.assert_typing(check_program(f"  {comment}{CHECK_X}"), expected)
        other = 'int g(void)\n{\n  _Pragma("x")\n  return 0;\n}\n'  # in another function: the whole file is refused
        self.assert_typing(check_program(CHECK_X, head=other), False)
        self.assert_typing(check_program(CHECK_X, head=other.replace('  _Pragma("x")\n', "")), True)

    def test_a_bracket_that_belongs_to_the_function_gives_no_signature(self):
        for tail in (" -> Fn<int(int x)>", " requires C<int(int x)>"):
            with self.subTest(tail):
                src = check_program(CHECK_X, params="unsigned x = unsigned{4}").replace("\n{", tail + "\n{", 1)
                self.assert_typing(src, False)
                self.assertEqual(mu.function_signatures(src), [])
        # every open bracket has to be a macro's: the inner one is, the outer one is the function's
        src = check_program(CHECK_X, params="unsigned x = CERASTES_LEMMA(unsigned{4}")
        src = src.replace("\n{", ") -> Fn<int(int x)>\n{", 1)
        self.assertEqual(mu.function_signatures(src), [])
        lemma = "(void lem(int n)\n{\n})\n"  # but the bracket of a macro before the function does not hide it
        for head in ("CERASTES_LEMMA" + lemma, f"#define ID(...) __VA_ARGS__\nID(CERASTES_LEMMA{lemma})\n", "#define L CERASTES_LEMMA\nL" + lemma):
            with self.subTest(head):
                self.assert_typing(check_program(CHECK_X, head=head), True)

    def test_a_template_with_a_brace_in_its_parameters(self):
        self.assert_typing(check_program(CHECK_X, head="template <int N = int{3}>\n"), False)

    def test_rule7_an_assert_declared_in_a_block(self):
        src = "#include <assert.h>\nint f(int x)\n{\n  void assert(int b);\n  assert(x > 5);\n  return x;\n}\n"
        self.assertFalse(mu.assert_is_macro(src))
        self.assertTrue(mu.assert_is_macro(src.replace("void assert(int b);", "if (x) assert(x); else assert(x > 1);")))

    # -- rule 7: when `assert` is the macro ------------------------------------------------------------

    MACRO = (
        ("assert.h", "#include <assert.h>\n"),
        ("cassert", "#include <cassert>\n"),
        ("with stdio", "#include <assert.h>\n#include <stdio.h>\n"),
        ("NDEBUG", "#define NDEBUG\n#include <assert.h>\n"),
        ("a comment", "#include <assert.h>\n// #define assert(x)\n"),
    )
    NOT_MACRO = (
        ("no include", ""),
        ("cerastes.h only", "#include <cerastes.h>\n"),
        ("a quoted include", "#include <assert.h>\n#include \"h.h\"\n"),
        ("unistd", "#include <assert.h>\n#include <unistd.h>\n"),
        ("a declared function", "#include <assert.h>\nvoid assert(int);\n"),
        ("a declared function in a namespace", "#include <cassert>\nnamespace N { void assert(bool); }\n"),
        ("a user's own function", "void assert(int v) { (void)v; }\n"),
        ("a define", "#include <assert.h>\n#define assert(x) ((void)0)\n"),
        ("an undef", "#include <assert.h>\n#undef assert\n"),
        ("a define that names it", "#include <assert.h>\n#define CHECKED(x) assert(x)\n"),
    )

    def assert_mutants(self, head):
        src = f"{head}int f(int x)\n{{\n  assert(x <= 5);\n  return x;\n}}\n"
        found = mu.mutants_of(src, "x.c")
        (argument,) = [m for m in found if "literal:5->6" in m.id]
        (deletion,) = [m for m in found if m.op == "delete-stmt" and m.original.startswith("assert")]
        return src, mu.is_safe_direction(argument, src), mu.is_safe_direction(deletion, src)

    def test_rule7_the_macro(self):
        for label, head in self.MACRO:
            with self.subTest(label):
                src, argument, deletion = self.assert_mutants(head)
                self.assertTrue(mu.assert_is_macro(src), src)
                self.assertTrue(argument, src)
                self.assertTrue(deletion, src)

    def test_rule7_not_the_macro_neither_the_argument_nor_the_deletion_is_bucketed(self):
        for label, head in self.NOT_MACRO:
            with self.subTest(label):
                src, argument, deletion = self.assert_mutants(head)
                self.assertFalse(mu.assert_is_macro(src), src)
                self.assertFalse(argument, src)
                self.assertFalse(deletion, src)

    def test_rule7_does_not_touch_cerastes_check(self):
        for label, head in self.NOT_MACRO:
            if "include" in head and ("\"h.h\"" in head or "unistd" in head):
                continue  # rule 6 stops the whole file
            with self.subTest(label):
                self.assert_typing(check_program(CHECK_X, head=head), True)

    def test_rule7_a_users_assert_with_a_local_of_its_own_type(self):
        head = "void assert(int v) { (void)v; }\n"
        src = check_program("  unsigned y = 1;\n  assert(y <= 5);", head=head)
        (mutant,) = [m for m in mu.mutants_of(src, "x.c") if "literal:5->6" in m.id]
        self.assertFalse(mu.is_safe_direction(mutant, src))

    # -- the clause itself -------------------------------------------------------------------------------

    def test_a_clause_that_reads_an_untyped_name_is_not_bucketed(self):
        src = check_program("  int y = 1;\n  unsigned z = 1;\n  CERASTES_CHECK(y <= 5 && z <= 5);")
        for m in mu.mutants_of(src, "x.c"):
            if m.line == 6 and m.op == "literal":
                self.assertFalse(mu.is_safe_direction(m, src), m.id)
        src = src.replace("unsigned z", "int z")
        found = [m for m in mu.mutants_of(src, "x.c") if m.line == 6 and "literal:5->6" in m.id]
        self.assertEqual(len(found), 2)
        self.assertTrue(all(mu.is_safe_direction(m, src) for m in found))

    def test_a_typed_local_does_not_reach_a_requires_or_an_ensures(self):
        src = "int y;\nint f(int x) CERASTES_REQUIRES(y <= 5)\n{\n  int y = 1;\n  return x;\n}\n"
        (mutant,) = [m for m in mu.mutants_of(src, "x.c") if "literal:5->4" in m.id]
        self.assertFalse(mu.is_safe_direction(mutant, src))


class TypedClauseOffsetTests(unittest.TestCase):
    """`typed_clauses` names the declaration that the use sees: the offset of the name in it."""

    SRC = ("#include <assert.h>\n"
           "#include <cerastes.h>\n"
           "int f(int x, long y)\n"
           "{\n"
           "  CERASTES_CHECK( x <= y );\n"
           "  int *p = &x, z = 3;\n"
           "  CERASTES_CHECK(z <= 5);\n"
           "  {\n"
           "    int x = 2;\n"
           "    CERASTES_GHOST(int y = x);\n"
           "    assert (x <= y);\n"
           "  }\n"
           "  CERASTES_CHECK(x <= y);\n"
           "  for (int i = 0; i < x; i++) {\n"
           "    CERASTES_CHECK(i <= 5);\n"
           "  }\n"
           "  for (int i = 0; i < x; i++) {\n"
           "    CERASTES_CHECK(i <= 6);\n"
           "  }\n"
           "  return z;\n"
           "}\n")

    def at(self, text, nth=0):
        """The offset of the `nth` occurrence of `text` in SRC, plus the offset of `@` within it."""
        mark = text.index("@")
        plain = text.replace("@", "")
        starts = [m.start() for m in re.finditer(re.escape(plain), self.SRC)]
        return starts[nth] + mark

    def clause(self, text, nth=0):
        return mu.typed_clauses(self.SRC).get(self.at(text + "@", nth), {})

    def test_a_key_is_the_first_character_after_the_parenthesis(self):
        keys = set(mu.typed_clauses(self.SRC))
        self.assertEqual(keys, {self.at("CERASTES_CHECK(@", n) for n in range(5)} | {self.at("assert (@")})

    def test_parameters_and_locals(self):
        first = self.clause("CERASTES_CHECK(")
        self.assertEqual(first["x"], self.at("int f(int @x"))
        self.assertEqual(first["y"], self.at("long @y"))
        self.assertEqual(self.clause("CERASTES_CHECK(", 1)["z"], self.at("&x, @z"))

    def test_a_shadowed_name_is_the_inner_declaration(self):
        inner = self.clause("assert (")
        self.assertEqual(inner["x"], self.at("    int @x = 2"))
        self.assertEqual(inner["y"], self.at("GHOST(int @y"))

    def test_after_the_inner_scope_has_ended_it_is_the_outer_one(self):
        after = self.clause("CERASTES_CHECK(", 2)
        self.assertEqual(after["x"], self.at("int f(int @x"))
        self.assertEqual(after["y"], self.at("long @y"))

    def test_two_loops_that_reuse_a_name_each_see_their_own(self):
        self.assertEqual(self.clause("CERASTES_CHECK(", 3)["i"], self.at("for (int @i", 0))
        self.assertEqual(self.clause("CERASTES_CHECK(", 4)["i"], self.at("for (int @i", 1))

    def test_a_clause_that_is_not_reached_has_no_names(self):
        src = check_program("  auto h = [] {\n  CERASTES_CHECK(x <= 5);\n  };")
        self.assertFalse(mu.typed_clauses(src).get(check_keys(src)[0]))


# ---------------------------------------------------------------------------
# The reader against EDG's own name resolution
# ---------------------------------------------------------------------------

# EDG keeps a written `signed`: `signed int`, `signed long long`; plain `char` is no signed type
_SIGNED_EDG_TYPE = re.compile(r"^(?:const )?(?:signed char|(?:signed )?(?:short|int|long|long long))(?: const)?$")
_WALK_NAME = re.compile(r"^\s*(?:var|param \d+) (?P<name>[A-Za-z_]\w*): (?P<type>(?:(?!decl=| @ ).)*?)"
                        r"(?: decl=L(?P<dline>\d+):(?P<dcol>\d+))?(?: lvalue)? @ L(?P<line>\d+):(?P<col>\d+)\s*$")
_WALK_NAME_START = re.compile(r"^\s*(?:var|param \d+) [A-Za-z_]\w*: ")
_WALK_PARAMETER_HEADER = re.compile(r"^  param \d+ [A-Za-z_]\w*: (?:(?! @ L\d).)*$")  # a routine's own list: no position
_WALK_CONST = re.compile(r"^\s*const .*? type=(?P<type>.*?) @ L(?P<line>\d+):(?P<col>\d+)\s*$")
_GHOST_REFUSAL = "error: ghost code is read only by `cerastes verify`"


def _line_col(src, offset):
    return src.count("\n", 0, offset) + 1, offset - src.rfind("\n", 0, offset)


def _oracle_source(src, keys):
    """(the text the walker reads, a map from an offset of `src` to one of it).  The walker lists no ordinary
    statement, so an `assert(e);` becomes `CERASTES_CHECK(e);` (and `<cerastes.h>` is included first);
    everything else is the file as it is."""
    edits = []  # (start, end, replacement)
    for key in keys:
        found = re.search(r"\bassert\s*\($", src[:key])
        if found:
            edits.append((found.start(), key, "CERASTES_CHECK("))
    if edits:
        edits.append((0, 0, "#include <cerastes.h>\n"))
    edits.sort()
    out, done = [], 0
    for start, end, new in edits:
        out += [src[done:start], new]
        done = end
    out.append(src[done:])

    def moved(offset):
        return offset + sum(len(new) - (end - start) for start, end, new in edits if end <= offset)

    return "".join(out), moved


def _walk_failure(returncode, stdout, stderr):
    """Why the listing of a walk (with `--no_wrap_diagnostics`) cannot be trusted, or None.  A walk ends the
    listing with `end walk`.  The walker refuses ghost code, which only `cerastes verify` reads, and still
    lists the whole file: exit 2 with no other error than that one is accepted."""
    errors = [l for l in stderr.splitlines()
              if not l.startswith(" ") and re.search(r"\berror\b(?: #\S+)?:", l, re.IGNORECASE)]
    if not re.search(r"(?m)^end walk\b", stdout):
        return f"no `end walk` (exit {returncode}): {errors[:1]}"
    if returncode == 0:
        return None
    other = [l for l in errors if _GHOST_REFUSAL not in l]
    if returncode == 2 and errors and not other:
        return None
    return f"exit {returncode}: {(other or errors or stderr.splitlines())[:1]}"


def _read_listing(listing):
    """(the uses by position, the folded constants' types by position, the lines not understood)."""
    seen, folded, odd = {}, {}, []
    for line in listing.splitlines():
        if found := _WALK_NAME.match(line):
            seen.setdefault((int(found["line"]), int(found["col"])), []).append(found)
        elif found := _WALK_CONST.match(line):
            folded[(int(found["line"]), int(found["col"]))] = found["type"]
        elif _WALK_NAME_START.match(line) and not _WALK_PARAMETER_HEADER.match(line):
            odd.append(line)
    return seen, folded, odd


def _clause_names(src, keys):
    """For each key, the (name, offset) of each identifier of the clause that could be a variable's use: not a
    name after `.` or `->` (a member)."""
    tokens = mu.lex(src)
    pair = mu.matching(tokens)
    opening = {t.end: k for k, t in enumerate(tokens) if t.text == "("}
    out = {}
    for key in keys:
        k = opening[key]
        out[key] = [(tokens[i].text, tokens[i].start) for i in range(k + 1, pair[k])
                    if tokens[i].kind == "ident" and tokens[i - 1].text not in (".", "->")]
    return out


def _oracle_one(path, mode, env, typing):
    src = rt.read_exact(Path(path))
    where = f"{rt.rel(Path(path))} [{mode}]"
    typed = {k: v for k, v in typing(src).items() if v}
    if not typed:
        return 0, [], []
    text, moved = _oracle_source(src, list(typed))
    with tempfile.TemporaryDirectory() as tmp:
        copy = Path(tmp) / Path(path).name
        rt.write_exact(copy, text)
        command = rt.walk_command(copy, mode)
        command.insert(len(command) - 1, "--no_wrap_diagnostics")
        run = rt.run_tool(command, env, rt.FRONTEND_TIMEOUT_S)
    seen, folded, odd = _read_listing(run.stdout)
    compared, wrong, unshown = 0, [f"{where}: listing line not understood: {l.strip()}" for l in odd], []
    if failure := _walk_failure(run.returncode, run.stdout, run.stderr) if run.error is None else run.error:
        unshown.append(f"{where}: the front end failed: {failure}")
    for key, names in _clause_names(src, list(typed)).items():
        for name, offset in names:
            if name not in typed[key]:
                continue
            line, col = _line_col(src, offset)
            use = _line_col(text, moved(offset))
            declared = _line_col(text, moved(typed[key][name]))
            at = f"{where}:{line}:{col}: `{name}`"
            entries = seen.get(use, [])
            if not entries:
                if use not in folded:
                    unshown.append(f"{at}: not listed")
                elif _SIGNED_EDG_TYPE.match(folded[use]):
                    unshown.append(f"{at}: folded to a constant")
                else:
                    wrong.append(f"{at}: typed signed, EDG has a constant of type {folded[use]}")
                continue
            compared += 1
            for e in entries:
                if e["name"] != name or not _SIGNED_EDG_TYPE.match(e["type"]):
                    wrong.append(f"{at}: typed signed, EDG has {e['name']}: {e['type']}")
                elif e["dline"] and (int(e["dline"]), int(e["dcol"])) != declared:
                    wrong.append(f"{at}: typed at {declared}, EDG declares it at ({e['dline']}, {e['dcol']})")
    return compared, wrong, unshown


def locals_oracle(items, jobs, typing=None):
    """Compare the reader's typing with EDG's, over `items`, a list of (path, modes): (the number of names
    compared, the disagreements, the typed names EDG did not show, each with its reason).  `typing` replaces
    `mu.typed_clauses` (for the self-check)."""
    typing = mu.typed_clauses if typing is None else typing
    env = rt.load_env()
    runs = [(path, mode) for path, modes in items for mode in modes]
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        results = list(pool.map(lambda r: _oracle_one(r[0], r[1], env, typing), runs))
    return (sum(r[0] for r in results), [w for r in results for w in r[1]], [u for r in results for u in r[2]])


ORACLE_FIXTURES = (
    ("shapes.c", ["c23", "c++20"], """\
#include <cerastes.h>
int g(int a, int b);

int f(int x, const int cp, signed char sc, short sh, long lo, long long ll, signed s, signed int si, long int li)
{
  int y = 1;
  int a = 1, b = 2;
  int *p = &x, c = 3;
  const int k = x;
  int const k2 = x;
  static int st;
  CERASTES_UNINIT int u;
  [[maybe_unused]] int m1 = 1;
  CERASTES_GHOST(int gh = x);
  int br = {3};
  int arr[] = {1, 2}, after = 3;
  short int so = 1;
  signed long long int big = 1;
  CERASTES_CHECK(cp + sc + sh + lo + ll + s + si + li + y + a + b + c + k + k2 + st + u + m1 + gh <= 5);
  CERASTES_CHECK(br + after + so + big + x <= 5);
  return *p + arr[0];
}
"""),
    ("shadows.c", ["c23", "c++20"], """\
#include <cerastes.h>
void h(int);

int f(int x, int c)
{
  unsigned y = 1;
  {
    int y = 2;
    CERASTES_CHECK(y <= 5);
  }
  {
    unsigned x = 1;
    (void)x;
  }
  CERASTES_CHECK(x <= 5);
  for (int i = 0; i < c; i++) {
    CERASTES_CHECK(i <= 5);
  }
  for (int i = 0; i < c; i++)
    CERASTES_CHECK(i <= 6);
  int i = 0;
  if (c) {
    int x = i;
    h(x);
    CERASTES_CHECK(x <= 5);
  } else
    CERASTES_CHECK(x + i <= 5);
  switch (c) {
  case 1:
    CERASTES_CHECK(c <= 5);
    break;
  default:
    break;
  }
  while (c > 0) {
    int c2 = c;
    CERASTES_CHECK(c2 <= 5);
    break;
  }
  do {
    CERASTES_CHECK(x <= 5);
  } while (0);
  goto out;
out:
  CERASTES_CHECK(i <= 5);
  h(x);
  CERASTES_CHECK(x <= 5);
  return (int)y;
}
"""),
    ("asserts.c", ["c23", "c++20"], """\
#include <assert.h>

int f(int x, long y)
{
  int z = x;
  assert(z <= 5 && x <= y);
  {
    int x = 2;
    assert (x <= y);
    assert(x <= 5); assert(z <= x);
  }
  if (z)
    assert(x <= 5);
  return z;
}
"""),
    ("lvalue.c", ["c23", "c++20"], """\
#include <cerastes.h>

int f(int x)
{
  int y = 1;
  CERASTES_CHECK(&x != &y && x <= 5);
  return x;
}
"""),
    ("ghost_calls.c", ["c23", "c++20"], """\
#include <cerastes.h>

CERASTES_LEMMA(void lem(int v)
    CERASTES_REQUIRES(v >= 0)
    CERASTES_ENSURES(v >= 0)
{
})

int f(int x) CERASTES_REQUIRES(x >= 0)
{
  int y = 1;
  CERASTES_GHOST(lem(x));
  CERASTES_GHOST(int g = x);
  CERASTES_CHECK(y + g + x <= 5);
  return x;
}
"""),
    ("c_only.c", ["c23"], """\
#include <cerastes.h>

int f(int x)
{
  register int r = x;
  CERASTES_CHECK(r + x <= 5);
  return r;
}
"""),
    ("cpp_only.cpp", ["c++20"], """\
#include <cerastes.h>

int f(int x)
{
  constexpr int three = 3;
  int br{3};
  int y {3}, z {x};
  CERASTES_CHECK(br + y + z + three + x <= 5);
  return x;
}
"""),
)


def e2e_gate(available, reason, require=None):
    """Skip an end-to-end class without the toolchain, or FAIL it when CERASTES_REQUIRE_E2E=1 (the gate of the
    same name in scripts/test_run_tests.py)."""
    if available:
        return lambda cls: cls
    if os.environ.get("CERASTES_REQUIRE_E2E") == "1" if require is None else require:
        def fail(cls):
            raise AssertionError(f"CERASTES_REQUIRE_E2E=1 but the end-to-end prerequisites are missing: {reason}")

        def decorate(cls):
            cls.setUpClass = classmethod(fail)
            return cls

        return decorate
    return unittest.skip(reason)


class OracleReaderTests(unittest.TestCase):
    """What the oracle takes from a walk, without a build: no listing line is read wrongly in silence, and no
    front-end error but the refusal of ghost code is passed over."""

    def test_a_use_with_and_without_lvalue_is_read(self):
        seen, folded, odd = _read_listing("  param 1 x: int\n"
                                          "        var x: int decl=L1:2 @ L3:4\n"
                                          "        var y: int * decl=L1:9 lvalue @ L3:8\n"
                                          "        param 2 z: long @ L3:12\n"
                                          "        const 1 type=signed char @ L3:16\n"
                                          "  param 1 _: const <lambda@L4:12> &\n")
        self.assertEqual(sorted(seen), [(3, 4), (3, 8), (3, 12)])
        self.assertEqual((seen[(3, 8)][0]["type"], seen[(3, 8)][0]["dcol"]), ("int *", "9"))
        self.assertEqual((folded, odd), ({(3, 16): "signed char"}, []))

    def test_a_form_it_does_not_know_is_reported_not_skipped(self):
        for line in ("        var x: int decl=L1:2 xvalue @ L3:4", "        var x: int decl=L1:2 @ L3:4 cast",
                     "        param 1 x: int @ here"):
            with self.subTest(line):
                seen, _, odd = _read_listing(line + "\n")
                self.assertEqual((seen, odd), ({}, [line]))

    GHOST = '"a.c", line 3: error: ghost code is read only by `cerastes verify` (record 0074 item 18): ...\n  x\n'
    OTHER = '"a.c", line 4: error: identifier "q" is undefined\n  q\n'
    END = "end walk: 1 routines reported\n"

    def test_only_the_refusal_of_ghost_code_is_accepted(self):
        self.assertIsNone(_walk_failure(0, self.END, ""))
        self.assertIsNone(_walk_failure(2, self.END, self.GHOST + self.GHOST))
        self.assertIsNotNone(_walk_failure(2, self.END, self.GHOST + self.OTHER))
        self.assertIsNotNone(_walk_failure(2, self.END, ""))
        self.assertIsNotNone(_walk_failure(3, self.END, self.GHOST))
        self.assertIsNotNone(_walk_failure(2, "", self.GHOST))
        self.assertIsNotNone(_walk_failure(0, "", ""))


class OracleGateTests(unittest.TestCase):
    """The gate of `LocalsOracleTests` fails rather than skips when the build is required."""

    def gated(self, available, require):
        class Probe(unittest.TestCase):
            def test_nothing(self):
                pass

        cls = e2e_gate(available, "missing", require=require)(Probe)
        result = unittest.TestResult()
        unittest.defaultTestLoader.loadTestsFromTestCase(cls).run(result)
        return result

    def test_required_and_missing_fails(self):
        result = self.gated(False, True)
        self.assertEqual((len(result.errors) + len(result.failures), len(result.skipped)), (1, 0))

    def test_not_required_and_missing_skips(self):
        result = self.gated(False, False)
        self.assertEqual((len(result.errors) + len(result.failures), len(result.skipped)), (0, 1))

    def test_available_runs(self):
        result = self.gated(True, True)
        self.assertEqual((result.testsRun, len(result.skipped)), (1, 0))
        self.assertTrue(result.wasSuccessful())

    def test_the_oracle_class_is_gated(self):
        source = Path(__file__).read_text()
        self.assertRegex(source, r"@e2e_gate\([^@]*?\)\nclass LocalsOracleTests\b")


@e2e_gate((rt.ROOT / "build" / "env.sh").is_file() and (rt.ROOT / "build" / "cerastes-fe").is_file(),
          "build/env.sh or build/cerastes-fe missing; run scripts/bootstrap.sh")
class LocalsOracleTests(unittest.TestCase):
    """EDG must agree: each typed name is, at the clause, a signed builtin integer declared where the reader
    says (the walker's `var <name>: <type> decl=L:C @ L:C`)."""

    JOBS = min(8, os.cpu_count() or 1)

    def agree(self, items, minimum, typing=None):
        compared, wrong, unshown = locals_oracle(items, self.JOBS, typing)
        self.assertEqual(wrong, [], "\n".join(wrong))
        unexplained = [u for u in unshown if not u.endswith(": folded to a constant")]
        self.assertEqual(unexplained, [], "\n".join(unexplained))
        self.assertGreaterEqual(compared, minimum)

    def written(self, tmp, fixtures):
        items = []
        for name, modes, src in fixtures:
            path = Path(tmp) / name
            path.write_text(src)
            items.append((path, modes))
        return items

    def test_the_fixture_programs(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.agree(self.written(tmp, ORACLE_FIXTURES), 90)

    def test_every_clause_of_a_fixture_is_typed(self):
        # otherwise the comparison above could shrink without anyone noticing
        for name, _, src in ORACLE_FIXTURES:
            typed = mu.typed_clauses(src)
            for key, names in _clause_names(src, check_keys(src)).items():
                with self.subTest(name, clause=src[key:key + 30]):
                    self.assertEqual({n for n, _ in names}, {n for n, _ in names} & set(typed.get(key, {})))

    def test_the_scalar_tests_that_have_a_typed_clause(self):
        items = []
        for path, modes in mu.select([str(rt.ROOT / "tests" / "scalar")]):
            if any(mu.typed_clauses(rt.read_exact(path)).values()):
                items.append((path, modes))
        self.assertGreaterEqual(len(items), 10)
        self.agree(items, 50)

    def one(self, name):
        with tempfile.TemporaryDirectory() as tmp:
            return locals_oracle(self.written(tmp, [f for f in ORACLE_FIXTURES if f[0] == name]), 2)

    def test_a_use_that_takes_an_address_is_read(self):
        self.assertEqual(self.one("lvalue.c"), (6, [], []))  # `&x`, `&y` and `x`, in two modes

    def test_a_lemma_call_and_a_ghost_local_before_a_check(self):
        self.assertEqual(self.one("ghost_calls.c"), (6, [], []))  # `y`, `g` and `x`, in two modes

    def test_a_front_end_error_is_reported(self):
        src = self.SHADOWED.replace("return x;", "return nothing;")
        with tempfile.TemporaryDirectory() as tmp:
            unshown = locals_oracle(self.written(tmp, [("e.c", ["c23"], src)]), 1)[2]
        self.assertTrue(any("the front end failed" in u for u in unshown), unshown)

    SHADOWED = ("#include <cerastes.h>\n"
                "int f(int x)\n"
                "{\n"
                "  {\n"
                "    int x = 2;\n"
                "    CERASTES_CHECK(x <= 5);\n"
                "  }\n"
                "  return x;\n"
                "}\n")

    def disagreements(self, src, typing):
        with tempfile.TemporaryDirectory() as tmp:
            return locals_oracle(self.written(tmp, [("wrong.c", ["c23"], src)]), 1, typing)[1]

    def test_a_wrong_declaration_is_reported(self):
        key = check_keys(self.SHADOWED)[0]
        right = self.SHADOWED.index("x = 2")
        outer = self.SHADOWED.index("x)")
        self.assertEqual(self.disagreements(self.SHADOWED, lambda s: {key: {"x": right}}), [])
        (only,) = self.disagreements(self.SHADOWED, lambda s: {key: {"x": outer}})
        self.assertIn("EDG declares it at", only)

    def test_a_wrong_type_is_reported(self):
        src = self.SHADOWED.replace("int x = 2;", "unsigned x = 2;")
        key = check_keys(src)[0]
        (only,) = self.disagreements(src, lambda s: {key: {"x": src.index("x = 2")}})
        self.assertIn("unsigned int", only)

    def test_a_name_that_edg_does_not_show_is_reported(self):
        src = self.SHADOWED.replace("CERASTES_CHECK(x <= 5);", "CERASTES_CHECK(sizeof(x) <= 5);")
        key = check_keys(src)[0]
        with tempfile.TemporaryDirectory() as tmp:
            compared, wrong, unshown = locals_oracle(self.written(tmp, [("s.c", ["c23"], src)]), 1,
                                                     lambda s: {key: {"x": src.index("x = 2")}})
        self.assertEqual((compared, wrong), (0, []))
        self.assertEqual(len(unshown), 1)


class GuardChangedPinTests(unittest.TestCase):
    """The must-fail files that pin why a weaker clause may be bucketed (tests/README.md, "Why the bucket does not
    ask whether the mutated clause is well-defined"): the guard's 5 changed to 6 is a mutant the classifier calls
    weaker, so only the verifier's check of the reads in it stands between that wrong program and the bucket."""

    KEPT = rt.ROOT / "tests" / "scalar" / "guard_kept_local.c"

    def test_each_changed_clause_is_a_weaker_mutant_of_the_kept_one(self):
        kept = rt.read_exact(self.KEPT)
        for name, opening in (("check", "CERASTES_CHECK("), ("assert", "  assert(")):
            with self.subTest(name):
                changed = rt.read_exact(rt.ROOT / "tests" / "scalar" / "negative" / f"guard_changed_{name}_uninit.c")
                old, new = (re.search(re.escape(opening) + r"(.*)\);\n", src).group(1) for src in (kept, changed))
                self.assertEqual(old, "x == 5 || y > 0 || x < 6")
                self.assertEqual(new, old.replace("x == 5", "x == 6"))
                self.assertEqual(mu.clause_relation(old, new), "weaker")
                at = kept.index(opening) + len(opening) + len("x == ")
                (mutant,) = [m for m in mu.mutants_of(kept, "x.c") if m.start == at and m.new == "6"]
                self.assertTrue(mu.is_safe_direction(mutant, kept))  # `y` is a typed local


# ---------------------------------------------------------------------------
# The initialization markers, and mask constants past the time limit (M4.8)
# ---------------------------------------------------------------------------

def marker_ids(src):
    return [(m.id, m.apply(src)) for m in mu.mutants_of(src, "t.c") if m.op in ("drop-marker", "swap-marker")]


class MarkerTests(unittest.TestCase):
    MACROS = ("void f(CERASTES_REF_TO_UNINIT int* p, CERASTES_MUST_INIT int* q)\n"
              "{\n  CERASTES_UNINIT int x;\n  *p = 1;\n}\n")

    def test_the_macros_are_dropped_and_the_two_pointer_markers_swapped(self):
        made = marker_ids(self.MACROS)
        self.assertEqual([i for i, _ in made],
                         ["t.c:1:8:drop-marker:CERASTES_REF_TO_UNINIT->",
                          "t.c:1:8:swap-marker:CERASTES_REF_TO_UNINIT->CERASTES_MUST_INIT",
                          "t.c:1:39:drop-marker:CERASTES_MUST_INIT->",
                          "t.c:1:39:swap-marker:CERASTES_MUST_INIT->CERASTES_REF_TO_UNINIT"])
        self.assertIn("void f( int* p, CERASTES_MUST_INIT int* q)", made[0][1])
        self.assertIn("void f(CERASTES_MUST_INIT int* p, CERASTES_MUST_INIT int* q)", made[1][1])
        self.assertIn("int* p,  int* q)", made[2][1])
        self.assertIn("CERASTES_REF_TO_UNINIT int* q)", made[3][1])

    def test_uninit_is_dropped_only_under_strict_init(self):
        strict = "// expect: verified\n// verify-options: --strict-init\n" + self.MACROS
        self.assertIn("t.c:5:3:drop-marker:CERASTES_UNINIT->", [i for i, _ in marker_ids(strict)])
        other = "// expect: verified\n// verify-options: --strict-owner\n" + self.MACROS
        self.assertNotIn("CERASTES_UNINIT", " ".join(i for i, _ in marker_ids(other)))

    def test_the_sole_attribute_is_dropped_whole_and_swapped_by_name(self):
        src = "void f([[cerastes::must_init]] int* p)\n{\n  *p = 1;\n}\n"
        made = marker_ids(src)
        self.assertEqual([i for i, _ in made],
                         ["t.c:1:8:drop-marker:[[cerastes::must_init]]->",
                          "t.c:1:20:swap-marker:must_init->ref_to_uninit"])
        self.assertIn("void f( int* p)", made[0][1])
        self.assertIn("void f([[cerastes::ref_to_uninit]] int* p)", made[1][1])

    def test_other_spellings_and_other_markers_give_none(self):
        for src in ("void f([[cerastes::must_init, maybe_unused]] int* p)\n{\n  g();\n}\n",
                    "void f([[using cerastes: must_init]] int* p)\n{\n  g();\n}\n",
                    "#define M CERASTES_MUST_INIT\nvoid f(int* p)\n{\n  g();\n}\n",
                    "// CERASTES_MUST_INIT\nvoid f(int* p)\n{\n  g(\"CERASTES_MUST_INIT\");\n}\n",
                    "void f(CERASTES_OWNING int* p, CERASTES_NOT_INVALIDATING int* q, [[cerastes::owning]] int* r)\n"
                    "{\n  g();\n}\n"):
            self.assertEqual(marker_ids(src), [], src)

    def test_the_new_operators_are_listed(self):
        for op in ("drop-marker", "swap-marker"):
            self.assertIn(op, mu.OPS)


def masks(expr):
    """The literals of `expr` whose mutants are of a mask constant."""
    src = f"int f(int x, int y)\n{{\n  return {expr};\n}}\n"
    made = mu.mutants_of(src, "t.c")
    found = mu.mask_constant_mutants(src, made)
    return sorted({m.original for m in made if m.id in found})


class MaskConstantTests(unittest.TestCase):
    def test_the_operands_of_a_bitwise_operator(self):
        for expr, want in (("x & 255", ["255"]), ("255 | x", ["255"]), ("x ^ (15)", ["15"]),
                           ("x & ~7", ["7"]), ("x | -2", ["2"]), ("x & (~(3)) | y", ["3"]),
                           ("(x ^ 255) ^ 16", ["16", "255"]), ("g(x & 8, 1)", ["8"]), ("y == (x & 9)", ["9"])):
            self.assertEqual(masks(expr), want, expr)

    def test_a_literal_that_another_operator_takes_is_no_mask_constant(self):
        for expr in ("x + 255", "x & y + 255", "x & 255 * y", "x & 255 == y", "x && 255", "x | g(255)",
                     "x ^ a[255]", "x << 3", "x & (y + 1)", "g(x) % 256", "a[0](255) & x", "(*h)(255) | x",
                     "g(255) & x"):
            self.assertEqual(masks(expr), [], expr)

    def test_a_compound_assignment(self):
        src = "void f(int x)\n{\n  x &= 12;\n  x += 13;\n}\n"
        made = mu.mutants_of(src, "t.c")
        found = mu.mask_constant_mutants(src, made)
        self.assertEqual(sorted({m.original for m in made if m.id in found}), ["12"])


DRIVER_LIMIT = "cerastes: error: Silicon did not finish within 300 seconds (--timeout)"

MASKED = """\
// expect: verified
int f(int x)
{
  return (x & 255) + 7;
}
"""


class UndecidedTests(RunCase):
    """Question 49: only a mutant of a mask constant, and only past a time limit, is `undecided`."""

    KILLED_RULES = [["x | 255", 1, None], ["+ 8", 1, None], ["+ 6", 1, None], ["  ;\n", 1, None]]

    def outcomes(self, mask_rules):
        self.set_rules(mask_rules + self.KILLED_RULES)
        return self.run_main(self.put("a.c", MASKED))

    def test_a_mask_constant_past_the_drivers_limit_is_undecided_and_the_run_is_clean(self):
        status, out, _ = self.outcomes([["x & 256", 3, None, None, DRIVER_LIMIT], ["x & 254", 1, None]])
        self.assertEqual(status, 0, out)
        self.assertIn("UNDECIDED " + self.mid("a.c", 4, 15, "literal", "255->256"), out)
        self.assertNotIn("TOOL FAILURE", out)
        self.assertIn("0 tool failures, 1 undecided (mask constants past the time limit)", out)

    def test_a_mask_constant_that_verifies_survived(self):
        status, out, _ = self.outcomes([["x & 256", 0, None], ["x & 254", 1, None]])
        self.assertEqual(status, 1, out)
        self.assertIn("SURVIVED " + self.mid("a.c", 4, 15, "literal", "255->256"), out)
        self.assertNotIn("UNDECIDED", out)

    def test_another_status_3_of_a_mask_constant_is_a_tool_failure(self):
        for stderr in ("cerastes: error: Silicon was killed by a signal",
                       DRIVER_LIMIT + "\ncerastes: internal error: x"):
            status, out, _ = self.outcomes([["x & 256", 3, None, None, stderr], ["x & 254", 1, None]])
            self.assertEqual(status, 3, out)
            self.assertNotIn("UNDECIDED", out)

    def test_a_time_limit_on_another_mutant_or_on_the_original_is_a_tool_failure(self):
        status, out, _ = self.outcomes([["+ 8", 3, None, None, DRIVER_LIMIT], ["x & 256", 1, None],
                                        ["x & 254", 1, None]])
        self.assertEqual(status, 3, out)
        self.assertIn("TOOL FAILURE", out)
        self.assertNotIn("UNDECIDED", out)
        status, out, _ = self.outcomes([["x & 255", 3, None, None, DRIVER_LIMIT]])
        self.assertEqual(status, 3, out)
        self.assertIn("(the original)", out)
        self.assertNotIn("UNDECIDED", out)

    def test_only_the_driver_line_is_a_time_limit_and_the_harness_limit_and_a_crash_are_not(self):
        self.assertFalse(mu.timed_out(rt.ToolRun(None, error="timed out after 600s")))
        self.assertFalse(mu.timed_out(rt.ToolRun(None, error="could not be run (x): y")))
        self.assertFalse(mu.timed_out(rt.ToolRun(-9)))
        self.assertTrue(mu.timed_out(rt.ToolRun(3, "", DRIVER_LIMIT + "\n")))
        self.assertFalse(mu.timed_out(rt.ToolRun(3, "text", DRIVER_LIMIT + "\n")))
        self.assertFalse(mu.timed_out(rt.ToolRun(1, "", DRIVER_LIMIT + "\n")))

    def test_killed_in_one_mode_and_undecided_in_another_is_killed_and_survival_wins(self):
        self.assertEqual(mu.combine([mu.UNDECIDED, mu.KILLED]), mu.KILLED)
        self.assertEqual(mu.combine([mu.UNDECIDED, mu.SURVIVED]), mu.SURVIVED)
        self.assertEqual(mu.combine([mu.UNDECIDED, mu.FAILED]), mu.FAILED)
        self.assertEqual(mu.combine([mu.UNDECIDED, mu.STILLBORN]), mu.UNDECIDED)


class SelfTestHygieneTests(unittest.TestCase):
    """A test method defined twice in one class replaces the first, which then never runs (it happened here:
    two `test_labels_followed_by_no_deletable_statement_give_no_mutant`)."""

    @staticmethod
    def defined_twice(source):
        """["Class.name", ...] for every method that a class of `source` defines more than once."""
        import ast
        import collections
        out = []
        for cls in [n for n in ast.walk(ast.parse(source)) if isinstance(n, ast.ClassDef)]:
            names = collections.Counter(f.name for f in cls.body if isinstance(f, ast.FunctionDef))
            out += [f"{cls.name}.{name}" for name, n in sorted(names.items()) if n > 1]
        return out

    def test_no_test_name_is_defined_twice_in_a_class(self):
        self.assertEqual(self.defined_twice(Path(__file__).read_text()), [])

    def test_the_check_sees_a_duplicate(self):
        src = "class C:\n    def test_a(self): pass\n    def test_a(self): pass\n    def test_b(self): pass\n"
        self.assertEqual(self.defined_twice(src), ["C.test_a"])
        self.assertEqual(self.defined_twice(src.replace("def test_a(self): pass\n    def test_b", "def test_c(self): pass\n    def test_b")), [])


if __name__ == "__main__":
    unittest.main()
