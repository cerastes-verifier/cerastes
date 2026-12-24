#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The session's adversarial battery on `mutate.typed_clauses`: programs where a careless reader types a name wrongly."""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[4] / "scripts"))
sys.dont_write_bytecode = True
import mutate as mu  # noqa: E402

C, Y = "CERASTES_CHECK(x <= 5);", "CERASTES_CHECK(y <= 5);"
REFUSED = [  # (label, statements of the body, text before the function): `int x` is the parameter, another x is checked
    ("attribute ghost", "{ [[cerastes::ghost(unsigned x = 3)]]; C }", ""),
    ("attribute ghost, using", "{ [[using cerastes: ghost(unsigned x = 3)]]; C }", ""),
    ("if ns::T x", "if (std::size_t x = 3) { C }", ""), ("if W<int> x", "if (W<int> x = 3) { C }", ""),
    ("if W<A<int>> x", "if (W<A<int>> x = g()) { C }", ""), ("if typeof x", "if (typeof(1u) x = 3) { C }", ""),
    ("if T x{}", "if (T x{3}) { C }", ""), ("if T &x", "if (T &x = g()) { C }", ""),
    ("enum in a head", "while (sizeof(enum { x = 3 })) { C }", ""),
    ("enum with a base in sizeof", "{ int z = sizeof(enum E : int { x = 3 }); C }", ""),
    ("enum with a base", "{ enum E : unsigned { x = 3 }; C }", ""), ("struct var x", "{ struct S { int a; } x; C }", ""),
    ("struct second x", "{ struct S { int a; } v, x; C }", ""), ("enum in a call", "{ g(sizeof(enum { x = 3 })); C }", ""),
    ("digraph define", C, "%:define x y"), ("define after a comment", "{ int z = 1; C }", "/* c */ #define x (unsigned)y"),
    ("quoted include", C, '#include "a.h"'), ("angle include in a directory", C, "#include <headers/h.h>"),
    ("angle include of a .h", C, "#include <mine.h>"), ("computed include", C, "#define H <h>\n#include H"),
    ("import", C, "import <h>;"), ("T(x) nested", "{ T(x); C }", ""),
    ("typedef f; f(x)", "{ typedef unsigned g; g(x); C }", "int g(int);"),
    ("using g; g(x)", "{ using g = unsigned; g(x); C }", "int g(int);"),
    ("a function in a namespace, a type outside", "{ T(x); C }", "namespace n { int T(int); } typedef unsigned T;"),
    ("two ghost statements", "{ CERASTES_GHOST(int a = 1; unsigned x = 2); C }", ""),
    ("vector attribute", "{ [[gnu::vector_size(16)]] int x = {}; C }", ""),
    ("attribute after the name", "{ int x [[gnu::mode(QI)]] = 3; C }", ""),
    ("__attribute__", "{ int __attribute__((mode(QI))) x = 3; C }", ""), ("::T x", "{ ::T x = 3; C }", ""),
    ("T const x", "{ T const x = 3; C }", ""), ("const ns::T x", "{ const std::size_t x = 3; C }", ""),
    ("struct S x", "{ struct S x = {1}; C }", ""), ("for T x", "for (T x = 0; x < 3; x++) { C }", ""),
    ("for ns::T x", "for (std::size_t x = 0; x < 3; x++) { C }", ""),
    ("check in a statement expression", "int z = ({ unsigned x = 3; C 1; });", ""),
    ("for condition", "for (; unsigned x = g(); ) { C }", ""),
    ("after a nested function", "{ int g(unsigned x) { return 1; } C }", ""),
    ("try", "try { unsigned x = 3; C } catch (...) { }", ""), ("macro of the file", "{ DECL C }", "#define DECL unsigned x = 3;"),
    ("int is a macro", "{ int x = 3; C }", "#define int unsigned"), ("#undef assert", "assert(x <= 5);", "#undef assert"),
    ("_Pragma", '{ _Pragma("x") unsigned x = 3; C }', ""), ("extern", "{ extern unsigned x; C }", ""),
    ("after a label", "{ l: unsigned x = 3; C }", ""), ("after a case", "switch (g()) { default: unsigned x = 3; C }", ""),
    ("structured binding", "{ auto [x] = h(); C }", ""), ("undeclared", Y, ""),
    # found by the test-mutator from the rules
    ("if U(x) =", "if (U(x) = 3) { C }", "typedef unsigned U;"), ("if ns::U(x){}", "if (N::U(x){3}) { C }", ""),
    ("while W<unsigned>(x) =", "while (W<unsigned>(x) = 3) { C }", ""), ("for condition U(x) =", "for (; U(x) = 3; ) { C }", ""),
    ("using enum", "{ using enum N::E; C }", ""),
    # found by Audit 1
    ("T [[]] x", "{ T [[]] x = 4; C }", ""), ("const T [[]] x", "{ const T [[]] x = 4; C }", ""),
    ("ghost T [[]] x", "{ CERASTES_GHOST(T [[]] x = 4); C }", ""), ("for T [[]] x", "for (T [[]] x = 4; ; ) { C }", ""),
    ("CERASTES_LEMMA", "{ CERASTES_LEMMA(unsigned x = 4) C }", ""), ("CERASTES_LEMMA;", "{ CERASTES_LEMMA(unsigned x = 4); C }", ""),
    ("ghost without ;", "{ CERASTES_GHOST(unsigned x = 3) C }", ""), ("underscored ghost", "{ [[__cerastes__::__ghost__(unsigned x = 3)]]; C }", "")]
BUCKETED = [
    ("call of a file's function", "{ g(x); C }", "int g(int);"), ("T(x) in the outermost block", "T(x); C", ""),
    ("ghost call", "CERASTES_GHOST(lem(x)); C", ""), ("number macro", "int y = N; Y", "#define N 10"),
    ("maybe_unused", "[[maybe_unused]] int y = 1; Y", ""),
    ("block in a case", "switch (x) { case 1: { int y = 1; Y break; } default: break; }", ""),
    ("do body", "do { int y = 1; Y } while (x > 9);", ""), ("if constexpr", "int y = 1; if constexpr (true) { Y }", ""),
    ("unbraced branch", "int y = 1; if (x) Y else y = 2;", ""),
    ("else if", "int y = 1; if (x) { } else if (x > 1) { Y } else { }", ""), ("assert", "int y = 1; assert(y <= 5);", ""),
    ("beside struct S s", "struct S s = {x, 2}; C", ""),
    ("loop annotations", "int y = 0; CERASTES_INVARIANT(y <= 3) CERASTES_DECREASES(3 - y) while (y < 3) { y++; Y }", ""),
    ("attribute annotation", "int y = 0; [[cerastes::invariant(y <= 3)]] for (int i = 0; i < 3; i++) { Y }", ""),
    ("beside an array", "int a[3] = {1, 2, 3}, y = 1; a[0] = 2; Y", ""), ("nested scopes", "int y = 1; { { Y } }", ""),
    ("beside members", "int y = s.x; p->a = y; Y", "")]


def verdict(statements, before):
    body = re.sub(r"\bY\b", Y, re.sub(r"\bC\b", C, statements))
    src = f"#include <assert.h>\n#include <cerastes.h>\n{before}\nint f(int x)\n{{\n  {body}\n  return x;\n}}\n"
    if "<= 5" not in body:
        return "no clause in " + body
    try:
        return {mu.is_safe_direction(m, src) for m in mu.mutants_of(src, "x.c") if "literal:5->6" in m.id}
    except mu.LexError as err:
        return f"does not lex: {err}"


if __name__ == "__main__":
    wrong = [(label, got) for cases, want in ((REFUSED, {False}), (BUCKETED, {True})) for label, text, before in cases
             if (got := verdict(text, before)) != want]
    print(f"{len(REFUSED) + len(BUCKETED)} cases, {len(wrong)} not as expected")
    for w in wrong:
        print("  ", *w)
    sys.exit(bool(wrong))
