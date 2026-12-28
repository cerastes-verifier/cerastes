#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for scripts/vlibc_contracts.py (decision 0046 items 6 and 8).

Every rule of the reader has a twin that fails when the rule is weakened: a
tag without a declaration, a tag over another function's declaration, a
contract without a tag, a duplicate name, a wrong prefix, a body, two
declarators, a tag not directly above, a contract hidden in a comment (which
must not count) and one in a multi-line declaration (which must).  `check` is
exercised passing and failing (a weakened contract), and `names` for a stable,
sorted, not-rewritten-when-unchanged output.

    python3 scripts/test_vlibc_contracts.py
"""

from __future__ import annotations

import contextlib
import io
import os
import re
import shutil
import sys
import tempfile
import time
import unittest
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import vlibc_contracts as vc  # noqa: E402

ROOT = HERE.parent
VLIBC_DIR = Path(os.environ.get("CERASTES_VLIBC_INCLUDE_DIR",
                                str(Path.home() / "Documents/cerastes/vlibc/include/vlibc")))
COMMITTED = ROOT / "tests/vlibc/trusted_contracts.txt"
PIN_DIR = ROOT / "third_party/vlibc/include/vlibc"

HEADER = """\
// SPDX-License-Identifier: BSL-1.0 OR Apache-2.0 WITH LLVM-exception
#ifndef VLIBC_X_H
#define VLIBC_X_H
#include_next <x.h>
#include <cerastes.h>

// cerastes:trusted-contract vlibc: abort never returns (C23 7.24.4.1)
void abort(void) CERASTES_ENSURES(false);

// cerastes:trusted-contract vlibc: exit never returns (C23 7.24.4.4)
void exit(int status) CERASTES_ENSURES(false);

#endif  // VLIBC_X_H
"""


def run(argv: list[str]) -> tuple[int, str, str]:
    out, err = io.StringIO(), io.StringIO()
    with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
        try:
            code = vc.main(argv)
        except SystemExit as e:           # argparse
            code = int(e.code) if e.code is not None else 0
    return code, out.getvalue(), err.getvalue()


class Base(unittest.TestCase):
    def setUp(self) -> None:
        base = ROOT / "build" / "m4.5d1"
        base.mkdir(parents=True, exist_ok=True)
        self.tmp = Path(tempfile.mkdtemp(prefix="vlibc_contracts_", dir=base))
        self.addCleanup(shutil.rmtree, self.tmp, ignore_errors=True)
        self.inc = self.tmp / "include" / "vlibc"
        self.inc.mkdir(parents=True)

    def header(self, text: str, name: str = "x.h") -> Path:
        p = self.inc / name
        p.write_text(text, encoding="utf-8")
        return p

    def list_(self) -> tuple[int, str, str]:
        return run(["list", "--include-dir", str(self.inc)])

    def assertFails(self, text: str, *fragments: str, name: str = "x.h") -> str:
        self.header(text, name)
        code, out, err = self.list_()
        self.assertEqual(code, 1, f"expected exit 1, stdout={out!r} stderr={err!r}")
        self.assertEqual(out, "", "a failing list must print no listing")
        for f in fragments:
            self.assertIn(f, err)
        return err


class RealHeader(unittest.TestCase):
    STRING_NAMES = ["memcmp", "memcpy", "memset", "strcmp", "strcpy", "strlen", "strncmp", "strncpy",
                    "vlibc_memcmp", "vlibc_memcpy", "vlibc_memset", "vlibc_strcmp", "vlibc_strcpy", "vlibc_strlen",
                    "vlibc_strncmp", "vlibc_strncpy"]
    STRING_HELPERS = ["__vlibc_byte_is", "__vlibc_byte_same", "__vlibc_byte_same_below", "__vlibc_byte_zero_from",
                      "__vlibc_bytes_equal"]

    @staticmethod
    def has_string() -> bool:
        return (VLIBC_DIR / "string.h").is_file()

    @unittest.skipUnless(VLIBC_DIR.is_dir(), "vlibc is not checked out next to cerastes")
    def test_real_vlibc_lists_its_names(self) -> None:
        # the six standard names and the three `vlibc_` ones of decision 0048, then abs, labs and llabs with their twins; the
        # four contract-less functions (vlibc_realloc, ...) are untagged and not listed.  A clone with `<string.h>` (record 0075
        # item 14, M4.6 Part V) adds STRING_NAMES and STRING_HELPERS (listed, kind `helper`)
        code, out, err = run(["list", "--include-dir", str(VLIBC_DIR)])
        self.assertEqual((code, err), (0, ""))
        stdlib = ["_Exit", "abort", "abs", "calloc", "exit", "free", "labs", "llabs", "malloc", "vlibc_abs", "vlibc_calloc",
                  "vlibc_free", "vlibc_labs", "vlibc_llabs", "vlibc_malloc"]
        names = [ln.split(" | ")[0] for ln in out.splitlines()]
        if not self.has_string():
            self.assertEqual(names, stdlib)
        else:
            self.assertEqual(names, sorted(stdlib + self.STRING_NAMES + self.STRING_HELPERS))

    @unittest.skipUnless(VLIBC_DIR.is_dir(), "vlibc is not checked out next to cerastes")
    def test_real_vlibc_pairs_are_recorded(self) -> None:
        problems = vc.Problems()
        trusted = vc.read_dir(VLIBC_DIR, problems)
        self.assertFalse(problems, problems.items)
        want = {"vlibc_abs": "abs", "vlibc_calloc": "calloc", "vlibc_free": "free", "vlibc_labs": "labs",
                "vlibc_llabs": "llabs", "vlibc_malloc": "malloc"}
        if self.has_string():
            want.update({n: n[len("vlibc_"):] for n in self.STRING_NAMES if n.startswith("vlibc_")})
        self.assertEqual({t.name: t.paired for t in trusted if t.paired}, want)
        self.assertTrue(all(t.extern_c for t in trusted if t.paired))

    @unittest.skipUnless(VLIBC_DIR.is_dir() and (VLIBC_DIR / "string.h").is_file(), "no <string.h> in the vlibc clone")
    def test_real_string_header_kinds_and_parentheses(self) -> None:
        problems = vc.Problems()
        trusted = vc.read_dir(VLIBC_DIR, problems)
        self.assertFalse(problems, problems.items)
        by = {t.name: t for t in trusted}
        self.assertEqual(sorted(n for n, t in by.items() if t.kind == "helper"), self.STRING_HELPERS)
        for n in ("memcpy", "memset", "strcpy", "strncpy"):
            self.assertIn(f"({n})(", by[n].declaration)
            self.assertNotIn(f"({n})", by["vlibc_" + n].declaration)
        for n in ("memcmp", "strcmp", "strlen", "strncmp"):
            self.assertNotIn(f"({n})", by[n].declaration)

    @unittest.skipUnless(PIN_DIR.is_dir(), "third_party/vlibc is not checked out")
    def test_the_pinned_vlibc_matches_the_committed_list(self) -> None:
        # the committed list is what the pinned vlibc declares (check.sh runs the same check); it changes with the
        # pin, as a golden change (invariant 1)
        code, out, err = run(["check", "--include-dir", str(PIN_DIR), "--list", str(COMMITTED)])
        self.assertEqual((code, err), (0, ""))

    def test_committed_list_has_a_header_and_four_columns(self) -> None:
        lines = COMMITTED.read_text().splitlines()
        self.assertTrue(lines[0].startswith("#"))
        body = [ln for ln in lines if ln and not ln.startswith("#")]
        self.assertGreaterEqual(len(body), 6)
        for ln in body:
            self.assertEqual(len(ln.split(" | ")), 4, ln)


class Rules(Base):
    def test_good_header_listing_is_exact(self) -> None:
        self.header(HEADER)
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertEqual(out.splitlines(), [
            "abort | x.h | void abort(void) CERASTES_ENSURES(false); | never returns (C23 7.24.4.1)",
            "exit | x.h | void exit(int status) CERASTES_ENSURES(false); | never returns (C23 7.24.4.4)",
        ])

    def test_listing_is_sorted_by_name_across_headers(self) -> None:
        self.header(HEADER.replace("abort", "zzz"), "a.h")
        self.header(HEADER.replace("abort", "bbb").replace("exit", "yyy"), "b.h")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertEqual([ln.split(" | ")[:2] for ln in out.splitlines()],
                         [["bbb", "b.h"], ["exit", "a.h"], ["yyy", "b.h"], ["zzz", "a.h"]])

    def test_tag_without_a_declaration(self) -> None:
        err = self.assertFails("// cerastes:trusted-contract vlibc: abort never returns\n\n"
                               "void abort(void) CERASTES_ENSURES(false);\n",
                               "x.h:1:", "not directly above a declaration")
        # the declaration is now untagged too
        self.assertIn("x.h:3:", err)
        self.assertIn("a contract without a cerastes:trusted-contract tag", err)

    def test_tag_at_the_end_of_the_file(self) -> None:
        self.assertFails("void f(void);\n// cerastes:trusted-contract vlibc: abort never returns\n",
                         "x.h:2:", "not directly above a declaration")

    def test_tag_over_another_function(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: abort never returns\n"
                         "void exit(int s) CERASTES_ENSURES(false);\n",
                         "x.h:2:", "names `abort` but the declaration below it declares `exit`")

    def test_tag_over_a_non_function(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: abort never returns\n"
                         "int abort CERASTES_ENSURES(false);\n",
                         "x.h:2:", "declares `(no function)`")

    def test_contract_without_a_tag(self) -> None:
        self.assertFails("void abort(void) CERASTES_ENSURES(false);\n",
                         "x.h:1:", "a contract without a cerastes:trusted-contract tag")

    def test_requires_decreases_owning_without_a_tag(self) -> None:
        for decl in ("void f(int *p) CERASTES_REQUIRES(p != NULL);",
                     "void f(int x) CERASTES_DECREASES(x);",
                     "CERASTES_OWNING void *f(unsigned n);",
                     "void f(int x) [[cerastes::ensures(x > 0)]];"):
            with self.subTest(decl=decl):
                self.assertFails(decl + "\n", "x.h:1:", "a contract without a cerastes:trusted-contract tag")

    def test_plain_declaration_without_a_contract_is_fine(self) -> None:
        self.header("void f(void);\nint g(int x);\n")
        code, out, err = self.list_()
        self.assertEqual((code, out, err), (0, "", ""))

    def test_contract_after_a_plain_declaration_on_the_same_line(self) -> None:
        self.assertFails("void a(void); void b(void) CERASTES_ENSURES(false);\n",
                         "x.h:1:", "a contract without a cerastes:trusted-contract tag")

    def test_duplicate_name_in_one_header(self) -> None:
        self.assertFails(HEADER.replace("exit", "abort"), "x.h:10:", "`abort` is tagged twice (first at")

    def test_duplicate_name_across_headers(self) -> None:
        self.header(HEADER, "a.h")
        self.header(HEADER, "b.h")
        code, out, err = self.list_()
        self.assertEqual(code, 1)
        self.assertIn("is tagged twice", err)
        self.assertIn("b.h:", err)

    def test_wrong_prefix(self) -> None:
        for prefix in ("libc:", "vlibm:", "VLIBC:", "vlibc;", "vlibc:abort"):
            with self.subTest(prefix=prefix):
                tag = f"// cerastes:trusted-contract {prefix} abort never returns\n"
                if prefix == "vlibc:abort":
                    tag = "// cerastes:trusted-contract vlibc:abort never returns\n"
                self.assertFails(tag + "void abort(void) CERASTES_ENSURES(false);\n",
                                 "x.h:1:", "must be exactly `vlibc:`")

    def test_missing_prefix_and_missing_name(self) -> None:
        self.assertFails("// cerastes:trusted-contract\nvoid abort(void) CERASTES_ENSURES(false);\n",
                         "x.h:1:", "malformed tag")
        self.assertFails("// cerastes:trusted-contract vlibc:\nvoid abort(void) CERASTES_ENSURES(false);\n",
                         "x.h:1:", "malformed tag")

    def test_missing_reason(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: abort\nvoid abort(void) CERASTES_ENSURES(false);\n",
                         "x.h:1:", "has no reason text")

    def test_multi_line_declaration(self) -> None:
        self.header("// cerastes:trusted-contract vlibc: copy copies n bytes (C23 7.26.2.1)\n"
                    "char *copy(char *dst,\n"
                    "           const char *src,\n"
                    "           unsigned long __n)\n"
                    "    CERASTES_REQUIRES(__n > 0)\n"
                    "    CERASTES_ENSURES(true);\n")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertEqual(out, "copy | x.h | char *copy(char *dst, const char *src, unsigned long __n) "
                              "CERASTES_REQUIRES(__n > 0) CERASTES_ENSURES(true); "
                              "| copies n bytes (C23 7.26.2.1)\n")

    def test_multi_line_declaration_with_the_contract_on_a_later_line_needs_the_tag(self) -> None:
        self.assertFails("char *copy(char *dst,\n"
                         "           unsigned long n)\n"
                         "    CERASTES_ENSURES(true);\n", "x.h:1:", "a contract without")

    def test_leading_contract_group_does_not_hide_the_name(self) -> None:
        self.header("// cerastes:trusted-contract vlibc: f x\n"
                    "[[nodiscard]] CERASTES_OWNING char *f(unsigned __n) CERASTES_REQUIRES(__n > 0);\n")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertTrue(out.startswith("f | x.h | [[nodiscard]] CERASTES_OWNING char *f"))

    def test_tag_not_directly_above(self) -> None:
        for between in ("\n", "// a comment\n", "/* c */\n", "#define X 1\n"):
            with self.subTest(between=between):
                self.assertFails("// cerastes:trusted-contract vlibc: abort never returns\n" + between +
                                 "void abort(void) CERASTES_ENSURES(false);\n",
                                 "x.h:1:", "not directly above a declaration")

    def test_tag_inside_a_declaration(self) -> None:
        self.assertFails("void abort(void)\n"
                         "// cerastes:trusted-contract vlibc: abort never returns\n"
                         "    CERASTES_ENSURES(false);\n",
                         "x.h:2:", "is inside a declaration")

    def test_two_tags_in_a_row(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: abort never returns\n"
                         "// cerastes:trusted-contract vlibc: exit never returns\n"
                         "void exit(int s) CERASTES_ENSURES(false);\n",
                         "x.h:1:", "not directly above a declaration")

    def test_tagged_declaration_with_a_body(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: f x\n"
                         "void f(void) CERASTES_ENSURES(true) { }\n",
                         "x.h:2:", "has a body")

    def test_untagged_inline_body_with_a_contract_is_a_contract_without_a_tag(self) -> None:
        self.assertFails("inline int g(int x) CERASTES_ENSURES(true) { return x; }\n",
                         "x.h:1:", "a contract without a cerastes:trusted-contract tag")

    def test_two_declarators_under_one_tag(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: a x\n"
                         "void a(void) CERASTES_ENSURES(false), b(void);\n",
                         "x.h:2:", "more than one declarator")

    def test_tagged_declaration_without_a_contract(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: a x\nvoid a(void);\n",
                         "x.h:2:", "carries no contract")

    def test_unterminated_declaration(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: a x\nvoid a(void) CERASTES_ENSURES(false)\n",
                         "does not end")

    def test_unbalanced_close_brace(self) -> None:
        self.assertFails("}\n", "x.h:1:", "unbalanced")


class Pairing(Base):
    """Decision 0048 item 2 (M4.5d2v): a trusted `vlibc_<X>` is the pair of the trusted `<X>` of its header: the same
    declaration with the name substituted, inside an `extern "C" { }` block."""

    MALLOC = ("// cerastes:trusted-contract vlibc: malloc a new block (C23 7.24.3.6)\n"
              "void *malloc(size_t __size) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, __r == NULL || cerastes_owns_block(__r, __size));\n")
    VMALLOC = ("// cerastes:trusted-contract vlibc: vlibc_malloc a new block in vlibc's heap (C23 7.24.3.6)\n"
               "void *vlibc_malloc(size_t __size) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, __r == NULL || cerastes_owns_block(__r, __size));\n")
    CALLOC = ("// cerastes:trusted-contract vlibc: calloc zeroed (C23 7.24.3.2)\n"
              "void *calloc(size_t __nmemb, size_t __size) CERASTES_ENSURES(__r, __r == NULL || (cerastes_owns_block(__r, __nmemb * __size) && cerastes_zeroed(__r)));\n")
    VCALLOC = ("// cerastes:trusted-contract vlibc: vlibc_calloc zeroed (C23 7.24.3.2)\n"
               "void *vlibc_calloc(size_t __nmemb, size_t __size) CERASTES_ENSURES(__r, __r == NULL || (cerastes_owns_block(__r, __nmemb * __size) && cerastes_zeroed(__r)));\n")
    # declarations the pairing rule sees without the allocation shapes (no `void *` in them)
    FOO = ("// cerastes:trusted-contract vlibc: foo a block (x)\n"
           "int *foo(int __n) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, __r == NULL || cerastes_owns(*__r));\n")
    VFOO = FOO.replace("vlibc: foo", "vlibc: vlibc_foo").replace("int *foo", "int *vlibc_foo")
    BAR = ("// cerastes:trusted-contract vlibc: bar zero (x)\n"
           "int *bar(void) CERASTES_ENSURES(__r, __r == NULL || cerastes_zeroed(__r));\n")
    VBAR = BAR.replace("vlibc: bar", "vlibc: vlibc_bar").replace("int *bar", "int *vlibc_bar")
    OPEN = '#ifdef __cplusplus\nextern "C" {\n#endif\n\n'
    CLOSE = '\n#ifdef __cplusplus\n}\n#endif\n'

    def unit(self, std: str, vl: str, *, std_name_inside: bool = False) -> str:
        return std + "\n" + self.OPEN + vl + self.CLOSE

    def read(self):
        problems = vc.Problems()
        trusted = vc.read_dir(self.inc, problems)
        return trusted, problems

    def test_an_identical_pair_passes_and_both_are_listed(self) -> None:
        self.header(self.unit(self.MALLOC, self.VMALLOC))
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertEqual([ln.split(" | ")[0] for ln in out.splitlines()], ["malloc", "vlibc_malloc"])
        trusted, problems = self.read()
        self.assertFalse(problems, problems.items)
        self.assertEqual({t.name: (t.paired, t.extern_c) for t in trusted},
                         {"malloc": ("", False), "vlibc_malloc": ("malloc", True)})

    def test_the_calloc_pair_passes(self) -> None:
        self.header(self.unit(self.CALLOC, self.VCALLOC))
        self.assertEqual(self.list_()[::2], (0, ""))

    def test_a_differing_token_is_refused(self) -> None:
        # a renamed parameter that the contract follows: the shapes hold, the pair differs
        bad = self.VMALLOC.replace("__size", "__n")
        err = self.assertFails(self.unit(self.MALLOC, bad), "x.h:", "`vlibc_malloc`", "not `malloc`'s")
        self.assertIn("token for token", err)
        # a different size in the contract
        self.assertFails(self.unit(self.CALLOC, self.VCALLOC.replace("__nmemb * __size", "__size * __nmemb")),
                         "`vlibc_calloc`", "not `calloc`'s")
        # a second contract group that the standard name does not have
        self.assertFails(self.unit(self.FOO, self.VFOO.replace("CERASTES_ENSURES", "CERASTES_REQUIRES(__n > 0) CERASTES_ENSURES")),
                         "`vlibc_foo`", "not `foo`'s")
        # a different return type
        self.assertFails(self.unit(self.FOO, self.VFOO.replace("int *vlibc_foo", "char *vlibc_foo")),
                         "`vlibc_foo`", "not `foo`'s")

    def test_a_missing_marker_is_refused(self) -> None:
        self.assertFails(self.unit(self.FOO, self.VFOO.replace(" CERASTES_REF_TO_UNINIT", "")), "`vlibc_foo`", "not `foo`'s")
        # the standard name's marker missing instead
        self.assertFails(self.unit(self.FOO.replace(" CERASTES_REF_TO_UNINIT", ""), self.VFOO), "`vlibc_foo`", "not `foo`'s")
        # the real allocation shapes refuse it too (the shape rule fires before the pairing)
        self.assertFails(self.unit(self.MALLOC, self.VMALLOC.replace(" CERASTES_REF_TO_UNINIT", "")), "`vlibc_malloc`")

    def test_a_missing_zeroed_is_refused(self) -> None:
        self.assertFails(self.unit(self.BAR, self.VBAR.replace(" || cerastes_zeroed(__r)", "")), "`vlibc_bar`", "not `bar`'s")
        self.assertFails(self.unit(self.BAR, self.VBAR.replace("cerastes_zeroed", "cerastes_owns")), "`vlibc_bar`", "not `bar`'s")
        # the real calloc shape: without `cerastes_zeroed(__r)` (nor the marker) the shape rule refuses it first
        no_zero = self.VCALLOC.replace(" && cerastes_zeroed(__r))", ")").replace("(cerastes_owns_block", "cerastes_owns_block")
        self.assertFails(self.unit(self.CALLOC, no_zero), "`vlibc_calloc`")

    def test_a_vlibc_name_without_its_standard_name_is_refused(self) -> None:
        err = self.assertFails(self.OPEN + self.VMALLOC + self.CLOSE, "x.h:", "`vlibc_malloc`", "no trusted `malloc`")
        self.assertIn("pair it with", err)

    def test_a_vlibc_name_whose_standard_name_is_in_another_header_is_refused(self) -> None:
        self.header(self.MALLOC, "a.h")
        err = self.assertFails(self.OPEN + self.VMALLOC + self.CLOSE, "`vlibc_malloc`", "in x.h", "tagged in a.h",
                               name="x.h")
        self.assertIn("a pair is declared in one header", err)

    def test_a_pair_written_with_different_star_spellings_is_refused(self) -> None:
        # the shapes tolerate the space around `*`, the pairing compares the declarations exactly: `void *` against `void*`
        star_type = self.VMALLOC.replace("void *vlibc_malloc", "void* vlibc_malloc")
        err = self.assertFails(self.unit(self.MALLOC, star_type), "`vlibc_malloc`", "not `malloc`'s")
        self.assertIn("token for token", err)
        both = self.unit(self.MALLOC.replace("void *malloc", "void* malloc"), star_type)
        self.header(both)
        self.assertEqual(self.list_()[::2], (0, ""))
        self.assertFails(self.unit(self.MALLOC.replace("void *malloc", "void* malloc"), self.VMALLOC), "`vlibc_malloc`", "not `malloc`'s")

    def test_a_vlibc_name_declared_before_its_standard_name_is_refused(self) -> None:
        err = self.assertFails(self.OPEN + self.VMALLOC + self.CLOSE + "\n" + self.MALLOC, "x.h:", "`vlibc_malloc`",
                               "is declared before its pair `malloc`")
        self.assertIn("after the standard name's redeclaration", err)
        # the order is by position, so the right order passes (test_an_identical_pair_passes...) and so does a gap
        self.header(self.MALLOC + "\nint unrelated;\n" + self.OPEN + self.VMALLOC + self.CLOSE)
        self.assertEqual(self.list_()[::2], (0, ""))

    def test_a_vlibc_name_outside_extern_c_is_refused(self) -> None:
        err = self.assertFails(self.MALLOC + "\n" + self.VMALLOC, "`vlibc_malloc`", 'is not inside an `extern "C"')
        self.assertIn("C language linkage", err)
        # after the block has closed
        self.assertFails(self.MALLOC + "\n" + self.OPEN + self.CLOSE + "\n" + self.VMALLOC, "`vlibc_malloc`", 'is not inside an `extern "C"')
        # in a namespace, an `extern "C++"` block, a block that does not contain it
        self.assertFails(self.MALLOC + "\nnamespace n {\n" + self.VMALLOC + "}\n", "`vlibc_malloc`", 'is not inside an `extern "C"')
        self.assertFails(self.MALLOC + '\nextern "C++" {\n' + self.VMALLOC + "}\n", "`vlibc_malloc`", 'is not inside an `extern "C"')

    def test_a_vlibc_name_in_extern_c_inside_a_namespace_or_nested_passes(self) -> None:
        self.header(self.MALLOC + '\nnamespace n {\nextern "C" {\n' + self.VMALLOC + "}\n}\n")
        self.assertEqual(self.list_()[::2], (0, ""))
        self.header(self.MALLOC + '\nextern "C" {\nnamespace n {\n' + self.VMALLOC + "}\n}\n")
        self.assertEqual(self.list_()[::2], (0, ""))

    def test_the_one_line_extern_form_is_refused(self) -> None:
        one = self.VMALLOC.replace("void *vlibc_malloc", 'extern "C" void *vlibc_malloc')
        err = self.assertFails(self.MALLOC + "\n" + one, "x.h:", "begins with `extern`", 'extern "C" { }')
        self.assertIn("pairing check reads the block", err)
        # also when it sits inside the block, and for a plain `extern`
        self.assertFails(self.unit(self.MALLOC, one), "begins with `extern`")
        self.assertFails(self.unit(self.MALLOC, self.VMALLOC.replace("void *vlibc_malloc", "extern void *vlibc_malloc")),
                         "begins with `extern`")
        # and for a standard name
        self.assertFails(self.MALLOC.replace("void *malloc", 'extern "C" void *malloc'), "begins with `extern`")

    def test_a_contract_less_untagged_declaration_is_accepted_and_unlisted(self) -> None:
        extra = ("void *vlibc_realloc(void *__ptr, size_t __size);\n"
                 "void *vlibc_aligned_alloc(size_t __alignment, size_t __size);\n"
                 "void vlibc_free_sized(void *__ptr, size_t __size);\n"
                 "void vlibc_free_aligned_sized(void *__ptr, size_t __alignment, size_t __size);\n")
        self.header(self.unit(self.MALLOC, self.VMALLOC + "\n" + extra))
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertEqual([ln.split(" | ")[0] for ln in out.splitlines()], ["malloc", "vlibc_malloc"])
        # outside the block too: nothing reads it
        self.header(self.unit(self.MALLOC, self.VMALLOC) + "\n" + extra)
        self.assertEqual(self.list_()[::2], (0, ""))

    def test_an_untagged_vlibc_declaration_with_a_contract_is_refused(self) -> None:
        err = self.assertFails(self.unit(self.MALLOC, self.VMALLOC + "\nvoid *vlibc_realloc(void *__ptr, size_t __size) "
                                         "CERASTES_ENSURES(__r, __r == NULL);\n"),
                               "a contract without a cerastes:trusted-contract tag")
        self.assertNotIn("pair", err)

    def test_names_output_carries_the_pair_as_a_third_field(self) -> None:
        # the encoder's name class is the paired name: "" for a standard name, the standard name for a vlibc_ one
        self.header(self.unit(self.MALLOC + "\n" + self.CALLOC, self.VMALLOC + "\n" + self.VCALLOC))
        out = self.tmp / "n.inc"
        self.assertEqual(run(["names", "--include-dir", str(self.inc), "--out", str(out)])[0], 0)
        self.assertEqual(out.read_text().splitlines()[1:],
                         ['{"calloc", "x.h", ""},', '{"malloc", "x.h", ""},',
                          '{"vlibc_calloc", "x.h", "calloc"},', '{"vlibc_malloc", "x.h", "malloc"},'])

    def test_a_pair_with_a_different_reason_passes(self) -> None:
        # the tags' reasons may differ (they name the allocator); the declarations may not
        self.header(self.unit(self.MALLOC, self.VMALLOC.replace("in vlibc's heap", "somewhere else")))
        self.assertEqual(self.list_()[::2], (0, ""))


class Conditionals(Base):
    """Decision 0050 item 2 (audit round 1 S5): the reader takes every branch of a conditional as live, so a shim header has
    only two conditionals, the include guard and `#ifdef __cplusplus` around exactly an `extern "C" {` line or its closing `}`
    line.  Anything else could hide a tagged contract (`#if 0`) or put another declaration in an `#else`."""

    MALLOC = Pairing.MALLOC
    VMALLOC = Pairing.VMALLOC
    OPEN = Pairing.OPEN
    CLOSE = Pairing.CLOSE
    LESS = "void *vlibc_malloc(size_t __size);\n"
    WHY = "only conditionals are the include guard"

    def test_the_guard_and_the_extern_c_wrappers_pass(self) -> None:
        self.header("#ifndef VLIBC_X_H\n#define VLIBC_X_H\n#include <cerastes.h>\n" + self.MALLOC + "\n" + self.OPEN + self.VMALLOC
                    + self.CLOSE + "#endif  // VLIBC_X_H\n")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertEqual([ln.split(" | ")[0] for ln in out.splitlines()], ["malloc", "vlibc_malloc"])

    def test_a_comment_in_a_wrapper_or_on_its_directive_is_nothing(self) -> None:
        self.header(self.MALLOC + '\n#ifdef __cplusplus  // C++ only\n/* the block */\nextern "C" {\n#endif\n\n' + self.VMALLOC
                    + "\n#ifdef __cplusplus\n}  // extern\n#endif\n")
        self.assertEqual(self.list_()[::2], (0, ""))

    def test_a_tagged_contract_under_if_0_with_a_contractless_else_is_refused(self) -> None:
        # the auditor's case: the tagged declaration is never compiled, the untagged one is, and the reader would list the first
        err = self.assertFails(self.MALLOC + "\n" + self.OPEN + "#if 0\n" + self.VMALLOC + "#else\n" + self.LESS + "#endif\n" + self.CLOSE,
                               "x.h:", "a `#if`", "a `#else`", self.WHY)
        self.assertIn("listed as trusted", err)

    def test_other_conditionals_are_refused(self) -> None:
        cases = {
            "#if": "#if 1\n#endif\n",
            "#if defined": "#if defined(__cplusplus)\n#endif\n",
            "#ifdef other": "#ifdef FOO\n#endif\n",
            "#ifndef other": "#ifndef FOO\n#endif\n",
            "#else": "#ifdef __cplusplus\n#else\n#endif\n",
            "#elif": "#if 1\n#elif 2\n#endif\n",
            "#elifdef": "#ifdef FOO\n#elifdef BAR\n#endif\n",
            "#ifdef __cplusplus >= 201103": "#ifdef __cplusplus >= 201103\n#endif\n",
            "a second guard": "#ifndef VLIBC_Y_H\n#define VLIBC_Y_H\n#endif\n",
        }
        for what, text in cases.items():
            with self.subTest(what=what):
                self.assertFails(HEADER + text, "x.h:", self.WHY)

    def test_a_guard_must_be_followed_directly_by_its_define(self) -> None:
        self.assertFails("#ifndef VLIBC_X_H\n#include <cerastes.h>\n#define VLIBC_X_H\n#endif\n", "x.h:1:", "not the include guard")
        self.assertFails("#ifndef VLIBC_X_H\n#define VLIBC_Y_H\n#endif\n", "x.h:1:", "not the include guard")
        self.assertFails("#ifndef NOT_A_GUARD_NAME\n#define NOT_A_GUARD_NAME\n#endif\n", "x.h:1:", "not the include guard")

    def test_an_ifdef_cplusplus_around_anything_else_is_refused(self) -> None:
        bad = {
            "a declaration": "#ifdef __cplusplus\n" + self.VMALLOC + "#endif\n",
            "the block and a declaration": '#ifdef __cplusplus\nextern "C" {\n' + self.VMALLOC + "#endif\n",
            "both wrappers in one": '#ifdef __cplusplus\nextern "C" {\n}\n#endif\n',
            "nothing": "#ifdef __cplusplus\n#endif\n",
            "extern C++": '#ifdef __cplusplus\nextern "C++" {\n#endif\n',
            "a namespace": "#ifdef __cplusplus\nnamespace n {\n#endif\n",
            "a declaration after the block on its line": '#ifdef __cplusplus\nextern "C" { void g(void);\n#endif\n',
        }
        for what, text in bad.items():
            with self.subTest(what=what):
                self.assertFails(self.MALLOC + "\n" + text, "x.h:", "around something other than exactly")

    def test_an_unclosed_or_unopened_conditional_is_refused(self) -> None:
        self.assertFails(self.MALLOC + '\n#ifdef __cplusplus\nextern "C" {\n', "x.h:", "never closed")
        self.assertFails(self.MALLOC + "\n#endif\n", "x.h:", "an `#endif` with no conditional")

    def test_the_real_vlibc_header_passes_the_rule(self) -> None:
        if not VLIBC_DIR.is_dir():
            self.skipTest("vlibc is not checked out next to cerastes")
        problems = vc.Problems()
        vc.read_dir(VLIBC_DIR, problems)
        self.assertFalse(problems, problems.items)


class NotDeclarations(Base):
    def test_contract_in_comments_does_not_count(self) -> None:
        self.header("// void f(void) CERASTES_ENSURES(false);\n"
                    "/* void g(void) CERASTES_ENSURES(false); */\n"
                    "/*\n void h(void) CERASTES_ENSURES(false);\n*/\n"
                    "void k(void); // CERASTES_ENSURES(false)\n")
        self.assertEqual(self.list_(), (0, "", ""))

    def test_contract_in_a_preprocessor_line_does_not_count(self) -> None:
        # (a `#define` is refused in a shim header, below; `#error` and `#include` lines are allowed and blanked)
        self.header('#error void f(void) CERASTES_ENSURES(false);\n'
                    "#error void g(void) \\\n    CERASTES_ENSURES(false);\n"
                    '  #  include "void h(void) CERASTES_REQUIRES(1)"\n'
                    "void k(void);\n")
        self.assertEqual(self.list_(), (0, "", ""))

    def test_tag_in_a_comment_mention_is_not_a_tag(self) -> None:
        # vlibc's own header comment mentions the tag mid-line
        self.header("// Every declaration carries a `cerastes:trusted-contract` tag.\n"
                    "void k(void);\n")
        self.assertEqual(self.list_(), (0, "", ""))

    def test_block_comment_tag_is_an_error(self) -> None:
        self.assertFails("/* cerastes:trusted-contract vlibc: abort x */\n"
                         "void abort(void) CERASTES_ENSURES(false);\n",
                         "x.h:1:", "must be a `//` comment alone on its line")

    def test_tag_text_after_code_is_not_a_tag(self) -> None:
        # so the declaration below is untagged and fails
        self.assertFails("int x; // cerastes:trusted-contract vlibc: abort never returns\n"
                         "void abort(void) CERASTES_ENSURES(false);\n",
                         "x.h:2:", "a contract without a cerastes:trusted-contract tag")

    def test_extern_c_block_is_transparent(self) -> None:
        self.header('#ifdef __cplusplus\nextern "C" {\n#endif\n'
                    "// cerastes:trusted-contract vlibc: abort never returns\n"
                    "void abort(void) CERASTES_ENSURES(false);\n"
                    "#ifdef __cplusplus\n}\n#endif\n")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertTrue(out.startswith("abort | x.h |"))

    def test_string_with_comment_markers_is_code(self) -> None:
        self.header('const char *s = "// not a comment /* nor this";\n'
                    "// cerastes:trusted-contract vlibc: abort never returns\n"
                    "void abort(void) CERASTES_ENSURES(false);\n")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertTrue(out.startswith("abort | x.h |"))

    def test_a_subdirectory_of_the_shim_directory_is_an_error(self) -> None:
        # decision 0046 item 3: the library class is this directory and its headers are the ones read
        self.header(HEADER)
        (self.inc / "sub").mkdir()
        (self.inc / "sub" / "y.h").write_text("void zzz(void) CERASTES_ENSURES(false);\n")
        code, out, err = self.list_()
        self.assertEqual((code, out), (1, ""))
        self.assertIn("a subdirectory of the shim directory", err)
        self.assertIn("sub:0:", err)

    def test_an_empty_subdirectory_is_an_error_too(self) -> None:
        self.header(HEADER)
        (self.inc / "empty").mkdir()
        code, out, err = self.list_()
        self.assertEqual(code, 1)
        self.assertIn("a subdirectory of the shim directory", err)

    def test_a_file_that_is_not_a_header_is_an_error(self) -> None:
        # twin: notes.txt next to the header would be harmless to ordinary compilers, but a file named like a C++
        # header (`array`) shadows it for the front end
        self.header(HEADER)
        for name in ("notes.txt", "array", "stdlib.hpp"):
            with self.subTest(name=name):
                f = self.inc / name
                f.write_text("x\n")
                code, out, err = self.list_()
                self.assertEqual((code, out), (1, ""))
                self.assertIn("not a *.h header", err)
                f.unlink()
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))

    def test_the_forwarder_is_admitted_by_its_exact_text(self) -> None:
        # decision 0083 item 4 (a): `cstdlib` is the one file of the shim directory that is not a *.h header
        self.header(self.platform_header("stdlib.h"), "stdlib.h")
        directives = self.forwarder()
        for text in (directives, "// SPDX line\n//\n// a comment\n\n" + directives,
                     ("// a comment\n" + directives).replace("\n", "\r\n")):
            with self.subTest(text=text[:20]):
                (self.inc / "cstdlib").write_bytes(text.encode())
                code, out, err = self.list_()
                self.assertEqual((code, err), (0, ""))
                self.assertEqual([ln.split(" | ")[0] for ln in out.splitlines()], ["abort", "exit"])

    def test_any_other_text_of_the_forwarder_is_an_error(self) -> None:
        self.header(self.platform_header("stdlib.h"), "stdlib.h")
        directives = "".join(d + "\n" for d in vc.FORWARDER_DIRECTIVES)
        lines = directives.splitlines(keepends=True)
        event = "#if defined(_GLIBCXX_CSTDLIB) && defined(_STDLIB_H)\n"
        cases = {
            # the text of question 2131: it reads <stdlib.h> in a program that defines the library's guard itself
            "no test of the library's guard": "".join(lines[3:4] + lines[5:-2]),
            "no test before the include": directives.replace("#ifdef _GLIBCXX_CSTDLIB\n#include_next <cstdlib>\n#else\n"
                                                             "#include_next <cstdlib>\n", "#include_next <cstdlib>\n", 1)
                                                    [: -len("#endif\n")],
            "a name in place of the event": directives.replace(event, "#ifdef EXIT_FAILURE\n"),
            # without it a program that takes the library's freestanding branch gets <stdlib.h> from cerastes alone
            "no test of the platform's header": directives.replace(event, "#ifdef _GLIBCXX_CSTDLIB\n"),
            # a verified-file rule refuses every read of this macro: no program with <cstdlib> would be accepted
            "a test of a configuration macro": directives.replace(event, "#if defined(_GLIBCXX_CSTDLIB) && _GLIBCXX_HOSTED\n"),
            "a declaration": directives + "int abs(int);\n",
            "a contract": directives + "// cerastes:trusted-contract vlibc: abs x\nint abs(int __j) CERASTES_ENSURES(false);\n",
            "another macro": "#define EXIT_FAILURE 2\n" + directives,
            "another include": directives + "#include <stddef.h>\n",
            "a line between": "".join(lines[:4] + ["#define X\n"] + lines[4:]),
            "a line left out": "".join(lines[:6] + lines[7:]),
            "the last line left out": "".join(lines[:-1]),
            "no directive": "// nothing\n",
            "a blank line between": "".join(lines[:1] + ["\n"] + lines[1:]),
            "a comment on a directive": directives.replace("#else", "#else // why"),
            "a blank line at the end": directives + "\n",
            "no newline at the end": directives[:-1],
            "a comment that splices the first line away": "// \\\n" + directives,
            "a trigraph that splices": "// ??/\n" + directives,
            "a lone carriage return in a comment": "// x\r#define EXIT_FAILURE 2\n" + directives,
            "a block comment": "/* x */\n" + directives,
            "a byte order mark": "\ufeff" + directives,
        }
        for what, text in cases.items():
            with self.subTest(what=what):
                (self.inc / "cstdlib").write_bytes(text.encode())
                code, out, err = self.list_()
                self.assertEqual((code, out), (1, ""), what)
                self.assertIn("cstdlib:", err)
                self.assertIn("forwarder", err)

    def test_only_the_name_cstdlib_is_admitted(self) -> None:
        self.header(HEADER)
        directives = "".join(d + "\n" for d in vc.FORWARDER_DIRECTIVES)
        for name in ("cstring", "Cstdlib", "cstdlib.hpp"):
            with self.subTest(name=name):
                (self.inc / name).write_text(directives)
                code, out, err = self.list_()
                self.assertEqual((code, out), (1, ""))
                self.assertIn("not a *.h header", err)
                (self.inc / name).unlink()

    def test_the_need_macros_stand_directly_before_stddef(self) -> None:
        # decision 0083 item 4 (c), question 2146: size_t only, not the whole <stddef.h> and no NULL
        for name, block in (("x.h", "#define __need_size_t\n#include <stddef.h>  // why\n"),
                            ("stdlib.h", "#define __need_size_t\n#include <stddef.h>\n")):
            with self.subTest(name=name):
                text = HEADER.replace("#include <cerastes.h>\n", block + "#include <cerastes.h>\n")
                self.header(text, name)
                code, out, err = self.list_()
                self.assertEqual((code, err), (0, ""))
                if name == "stdlib.h":
                    # beside the forwarder, the header declares only where the platform's was read (question 2141)
                    (self.inc / "cstdlib").write_text(self.forwarder())
                    self.header(self.platform_header(name), name)
                    code, out, err = self.list_()
                    self.assertEqual((code, err), (0, ""))
                    (self.inc / "cstdlib").unlink()
                (self.inc / name).unlink()

    def test_beside_the_forwarder_stddef_is_included_only_that_way(self) -> None:
        directives = "".join(d + "\n" for d in vc.FORWARDER_DIRECTIVES)
        size_t, null, stddef = "#define __need_size_t\n", "#define __need_NULL\n", "#include <stddef.h>\n"
        cases = {
            ("string.h", "bare"): stddef,
            ("string.h", "cstddef"): size_t + "#include <cstddef>\n",
            ("string.h", "quoted"): size_t + '#include "stddef.h"\n',
            ("string.h", "next"): size_t + "#include_next <stddef.h>\n",
            ("string.h", "NULL too"): size_t + null + stddef,
            ("string.h", "a line between"): size_t + "int f(void);\n" + stddef,
            ("string.h", "a blank line between"): size_t + "\n" + stddef,
            ("stdlib.h", "bare"): stddef,
            ("stdlib.h", "NULL too"): size_t + null + stddef,
        }
        for (name, what), block in cases.items():
            with self.subTest(name=name, what=what):
                text = HEADER.replace("#include <cerastes.h>\n", block + "#include <cerastes.h>\n")
                (self.inc / "cstdlib").write_text(directives)
                self.assertFails(text, f"{name}:", "offsetof", name=name)
                # twin: without the forwarder (a vlibc from before decision 0083) a bare include is read as before
                (self.inc / "cstdlib").unlink()
                if what == "bare":
                    code, out, err = self.list_()
                    self.assertEqual((code, err), (0, ""))
                (self.inc / name).unlink()

    def test_a_need_macro_anywhere_else_is_an_error(self) -> None:
        for block in ("#define __need_size_t\n", "#define __need_size_t 1\n#include <stddef.h>\n",
                      "#define __need_ptrdiff_t\n#include <stddef.h>\n", "#define __need_NULL\n#include <stddef.h>\n"):
            with self.subTest(block=block):
                self.assertFails(HEADER.replace("#include <cerastes.h>\n", block + "#include <cerastes.h>\n"),
                                 "a `#define` in a shim header")

    @staticmethod
    def forwarder() -> str:
        return "".join(d + "\n" for d in vc.FORWARDER_DIRECTIVES)

    END = "".join(d + "\n" for d in vc.NOEXCEPT_END)

    def platform_header(self, name: str, condition: str | None = None, inside: str = "", after: str = "") -> str:
        guard = f"VLIBC_{name[:-2].upper()}_H"
        condition = vc.PLATFORM_READ[name] if condition is None else condition
        macro = "".join(d + "\n" for d in vc.NOEXCEPT_MACRO)
        body = HEADER.split("#include <cerastes.h>\n", 1)[1].rsplit("#endif", 1)[0]
        body = body.replace("abort(void) ", "abort(void) __vlibc_noexcept_as ")
        body = body.replace("exit(int status) ", "exit(int status) __vlibc_noexcept_as ")
        return (f"#include_next <{name}>\n{condition}\n{inside}#ifndef {guard}\n#define {guard}\n"
                f"#define __need_size_t\n#include <stddef.h>\n#include <cerastes.h>\n{macro}{body}"
                f"{self.END}#endif\n{after}#endif\n")

    def test_the_condition_that_the_platforms_header_was_read(self) -> None:
        # question 2141: admitted by its exact text and place, and required beside the forwarder
        for name, macro in (("stdlib.h", "_STDLIB_H"), ("string.h", "_STRING_H")):
            condition = f"#if defined({macro}) || (defined(__APPLE__) && defined({macro}_))"
            with self.subTest(name=name):
                (self.inc / "cstdlib").write_text(self.forwarder())
                self.header(self.platform_header(name, condition), name)
                code, out, err = self.list_()
                self.assertEqual((code, err), (0, ""))
                self.assertTrue(out)
                (self.inc / name).unlink()

    def test_any_other_condition_on_the_platforms_header_is_an_error(self) -> None:
        directives = "".join(d + "\n" for d in vc.FORWARDER_DIRECTIVES)
        right = "#if defined(_STDLIB_H) || (defined(__APPLE__) && defined(_STDLIB_H_))"
        good = self.platform_header("stdlib.h", right)
        cases = {
            "another condition": self.platform_header("stdlib.h", "#if 0"),
            "glibc's guard alone": self.platform_header("stdlib.h", "#if defined(_STDLIB_H)"),
            "the SDK's guard on every platform": self.platform_header("stdlib.h", "#if defined(_STDLIB_H) || defined(_STDLIB_H_)"),
            "string.h's condition": self.platform_header("stdlib.h", vc.PLATFORM_READ["string.h"]),
            "a directive between": self.platform_header("stdlib.h", right, inside="#include <stdint.h>\n"),
            "not closed last": good + "#include <stdint.h>\n",
            "an else": self.platform_header("stdlib.h", right, after="#else\n"),
            "left out": good.replace(right + "\n", "").rsplit("#endif\n", 1)[0],
            "before the #include_next": good.replace("#include_next <stdlib.h>\n" + right + "\n",
                                                     right + "\n#include_next <stdlib.h>\n"),
        }
        for what, text in cases.items():
            with self.subTest(what=what):
                (self.inc / "cstdlib").write_text(directives)
                self.assertFails(text, "stdlib.h:", name="stdlib.h")
                (self.inc / "stdlib.h").unlink()

    def forwarded(self, text: str, name: str = "stdlib.h") -> tuple[int, str, str]:
        (self.inc / "cstdlib").write_text(self.forwarder())
        self.header(text, name)
        return self.list_()

    def test_the_helper_group_is_taken_out_of_the_declaration(self) -> None:
        # question 2144: the listing is that of the declaration without the group
        code, out, err = self.forwarded(self.platform_header("stdlib.h"))
        self.assertEqual((code, err), (0, ""))
        self.assertIn("abort | stdlib.h | void abort(void) CERASTES_ENSURES(false); |", out)
        self.assertNotIn("__vlibc", out)

    def test_a_vlibc_twin_holds_the_helper_too(self) -> None:
        twin = "void vlibc_abort(void) __vlibc_noexcept_as CERASTES_ENSURES(false);\n"
        good = self.platform_header("stdlib.h").replace(
            self.END, "#ifdef __cplusplus\nextern \"C\" {\n#endif\n"
            "// cerastes:trusted-contract vlibc: vlibc_abort never returns (C23 7.24.4.1)\n" + twin +
            "#ifdef __cplusplus\n}\n#endif\n" + self.END)
        code, out, err = self.forwarded(good)
        self.assertEqual((code, err), (0, ""))
        self.assertIn("vlibc_abort", out)
        (self.inc / "stdlib.h").unlink()
        code, out, err = self.forwarded(good.replace(twin, "void vlibc_abort(void) CERASTES_ENSURES(false);\n"))
        self.assertEqual((code, out), (1, ""))
        self.assertIn("vlibc_abort", err)

    def test_a_wrong_or_missing_helper_is_an_error(self) -> None:
        good = self.platform_header("stdlib.h")
        use = "abort(void) __vlibc_noexcept_as "
        cases = {
            "none": good.replace(use, "abort(void) "),
            "with an operand": good.replace(use, "abort(void) __vlibc_noexcept_as((abort)()) "),
            "an argument after it": good.replace(use, "abort(void) __vlibc_noexcept_as(false) "),
            "an argument after a space": good.replace(use, "abort(void) __vlibc_noexcept_as (false) "),
            "a longer name": good.replace(use, "abort(void) __vlibc_noexcept_asx "),
            "after the contract": good.replace(use + "CERASTES_ENSURES(false)",
                                               "abort(void) CERASTES_ENSURES(false) __vlibc_noexcept_as"),
            "twice": good.replace(use, use + "__vlibc_noexcept_as "),
            "a plain noexcept": good.replace(use, "abort(void) noexcept "),
            "on a declaration without a tag too": good.replace(
                self.END, "void vlibc_free_sized(void* __ptr, size_t __size) __vlibc_noexcept_as;\n" + self.END),
        }
        for what, text in cases.items():
            with self.subTest(what=what):
                self.assertNotEqual(text, good)
                code, out, err = self.forwarded(text)
                self.assertEqual((code, out), (1, ""), err)
                self.assertIn("stdlib.h:", err)

    def test_the_helper_macro_is_admitted_by_its_exact_lines(self) -> None:
        good = self.platform_header("stdlib.h")
        macro = "".join(d + "\n" for d in vc.NOEXCEPT_MACRO)
        gate = "#if defined(__cplusplus) && defined(__gnu_linux__)\n"
        push = '#pragma push_macro("__vlibc_noexcept_as")\n'
        end = self.END
        cases = {
            "no macro": good.replace(macro, "").replace(end, ""),
            "no pop": good.replace(end, ""),
            "one pop alone": good.replace(end, vc.NOEXCEPT_END[0] + "\n"),
            "no push": good.replace(push, ""),
            # the program's `#define noexcept` would take the keyword out of the declarations for one compiler alone
            "the keyword not saved": good.replace('#pragma push_macro("noexcept")\n', ""),
            "the keyword's macro not taken away": good.replace("#undef noexcept\n", ""),
            "a declaration after the pops": good.replace(end, end + "#include <stdint.h>\n"),
            "the pop of another name": good.replace(end, end.replace('"noexcept"', '"NULL"')),
            "a second push": good.replace(end, push + end),
            "noexcept(false)": good.replace("#define __vlibc_noexcept_as noexcept\n",
                                            "#define __vlibc_noexcept_as noexcept(false)\n"),
            # a macro that a program takes away must not decide it
            "glibc's macro as the condition": good.replace(gate, "#if defined(__cplusplus) && defined(__GLIBC__)\n"),
            # cerastes refuses `__has_include` in a shim header too (question 642)
            "a test of a file": good.replace(gate, "#if defined(__cplusplus) && __has_include(<gnu/libc-version.h>)\n"),
            "no condition of the platform": good.replace(gate, "#ifdef __cplusplus\n"),
            "the other branch filled": good.replace("#define __vlibc_noexcept_as\n",
                                                    "#define __vlibc_noexcept_as noexcept\n"),
        }
        for what, text in cases.items():
            with self.subTest(what=what):
                self.assertNotEqual(text, good)
                code, out, err = self.forwarded(text)
                self.assertEqual((code, out), (1, ""), err)

    def test_beside_the_forwarder_only_vlibcs_own_functions_stand_without_a_tag(self) -> None:
        # record 0083 item 4: an untagged declaration would be read by nothing and could change a function's type
        def with_line(line: str) -> str:
            return self.platform_header("stdlib.h").replace(self.END, line + "\n" + self.END)

        for name in sorted(vc.UNTAGGED_NAMES["stdlib.h"]):
            with self.subTest(admitted=name):
                code, out, err = self.forwarded(with_line(f"void {name}(void* __ptr);"))
                self.assertEqual((code, err), (0, ""))
                self.assertNotIn(name, out)
                (self.inc / "stdlib.h").unlink()
        cases = {
            "a second declaration of a trusted function": "void abort(void);",
            "a standard function without a contract": "void* realloc(void* __ptr, size_t __size);",
            "another one": "int atoi(const char* __s);",
            "a name in parentheses": "void (vlibc_free_sized_2)(void* __ptr);",
            "a one-line extern": 'extern "C" long atol(const char* __s);',
            "a body": "inline int atoi(const char* __s) { return 0; }",
            "two declarators": "void vlibc_free_sized(void* __ptr, size_t __size), free(void* __ptr);",
            "a using declaration": "using ::atoi;",
            "a typedef": "typedef int __vlibc_int;",
        }
        for what, line in cases.items():
            with self.subTest(refused=what):
                code, out, err = self.forwarded(with_line(line))
                self.assertEqual((code, out), (1, ""), err)
                self.assertIn("without a tag", err)
                (self.inc / "stdlib.h").unlink()
        # twin: without the forwarder, a vlibc before decision 0083, a declaration without a tag is not read
        (self.inc / "cstdlib").unlink()
        self.header(with_line("int atoi(const char* __s);"), "stdlib.h")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))

    def test_beside_the_forwarder_a_contract_says_nullptr(self) -> None:
        # question 2146: the header gives no NULL again
        good = self.platform_header("stdlib.h").replace("exit(int status) __vlibc_noexcept_as CERASTES_ENSURES(false)",
                                                        "exit(int *__p) __vlibc_noexcept_as CERASTES_REQUIRES(__p == nullptr)")
        code, out, err = self.forwarded(good)
        self.assertEqual((code, err), (0, ""))
        code, out, err = self.forwarded(good.replace("__p == nullptr", "__p == NULL"))
        self.assertEqual((code, out), (1, ""))
        self.assertIn("the identifier `NULL`", err)

    def test_a_header_without_an_entry_is_an_error(self) -> None:
        # fail closed (record 0083 item 4; audit P, F5): beside the forwarder any other header, without it any header of a
        # C standard header's name
        (self.inc / "stdlib.h").write_text(self.platform_header("stdlib.h"))
        for name in ("stdio.h", "x.h"):
            with self.subTest(name=name):
                code, out, err = self.forwarded(HEADER.replace("abort", "puts").replace("exit", "putchar"), name)
                self.assertEqual((code, out), (1, ""))
                self.assertIn("no entry", err)
                (self.inc / name).unlink()
        (self.inc / "cstdlib").unlink()
        (self.inc / "stdlib.h").unlink()
        self.header(HEADER, "stdio.h")
        code, out, err = self.list_()
        self.assertEqual((code, out), (1, ""))
        self.assertIn("no entry", err)

    def test_another_header_has_no_such_condition(self) -> None:
        self.assertFails(HEADER.replace("#include <cerastes.h>\n",
                                        "#if defined(_STDLIB_H) || defined(_STDLIB_H_)\n#include <cerastes.h>\n#endif\n"),
                         "a `#if`")

    def test_a_comment_that_ends_in_a_backslash_is_an_error(self) -> None:
        for line in ("// cut \\\n", "// cut ??/\n", "// cut \\ \n"):
            with self.subTest(line=line):
                self.assertFails(HEADER.replace("#include <cerastes.h>\n", line + "#include <cerastes.h>\n"),
                                 "continues into the next line")

    def test_a_header_elsewhere_under_the_include_directory_is_an_error(self) -> None:
        self.header(HEADER)
        for name, make in (("stray.h", lambda p: p.write_text("int f(void);\n")),
                           ("other", lambda p: p.mkdir())):
            with self.subTest(name=name):
                p = self.inc.parent / name
                make(p)
                code, out, err = self.list_()
                self.assertEqual((code, out), (1, ""))
                self.assertIn(f"under {self.inc.resolve().parent} other than vlibc/", err)
                self.assertIn(name, err)
                if p.is_dir():
                    p.rmdir()
                else:
                    p.unlink()
        code, out, err = self.list_()   # twin: with nothing else there it passes
        self.assertEqual((code, err), (0, ""))

    def test_the_check_subcommand_and_names_refuse_them_too(self) -> None:
        self.header(HEADER)
        (self.inc.parent / "stray.h").write_text("int f(void);\n")
        committed = self.tmp / "c.txt"
        committed.write_text("")
        self.assertEqual(run(["check", "--include-dir", str(self.inc), "--list", str(committed)])[0], 1)
        out = self.tmp / "n.inc"
        self.assertEqual(run(["names", "--include-dir", str(self.inc), "--out", str(out)])[0], 1)
        self.assertFalse(out.exists())

    def test_only_h_files_of_the_directory_are_read(self) -> None:
        self.header(HEADER)
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertEqual([ln.split(" | ")[0] for ln in out.splitlines()], ["abort", "exit"])

    def test_empty_or_missing_directory_is_an_error(self) -> None:
        code, out, err = self.list_()
        self.assertEqual(code, 1)
        self.assertIn("no *.h files", err)
        code, out, err = run(["list", "--include-dir", str(self.tmp / "nope")])
        self.assertEqual(code, 1)
        self.assertIn("not a directory", err)

    def test_every_error_is_reported_not_only_the_first(self) -> None:
        err = self.assertFails("void a(void) CERASTES_ENSURES(false);\n"
                               "void b(void) CERASTES_ENSURES(false);\n", "x.h:1:", "x.h:2:")
        self.assertEqual(err.count("a contract without"), 2)


class Directives(Base):
    """Decision 0046 item 3 (audit round 2, S1): a shim header's only `#define` is its own include guard, and it has no
    `#undef`, `#pragma`, `#line`, linemarker, `_Pragma` or digraph/trigraph `#`.  Each refusal has the guard-only header
    as its twin (it passes), so dropping a rule fails here."""

    GUARDED = ("#ifndef VLIBC_X_H\n#define VLIBC_X_H\n#include <cerastes.h>\n"
               "// cerastes:trusted-contract vlibc: abort never returns\n"
               "void abort(void) CERASTES_ENSURES(false);\n#endif\n")

    def test_the_guard_alone_passes(self) -> None:
        self.header(self.GUARDED)
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertTrue(out.startswith("abort | x.h |"))

    def test_a_define_other_than_the_guard_is_an_error(self) -> None:
        for what in ("#define false 1\n", "#define VLIBC_X_H\n", "#define NULL ((void *) 0)\n",
                     "#define F(x) x\n", "#  define  false  1\n", "#define G \\\n    1\n"):
            with self.subTest(what=what):
                err = self.assertFails(self.GUARDED.replace("#include", what + "#include", 1),
                                       "other than its own include guard")
                self.assertIn("x.h:3:", err)

    def test_the_guard_with_a_value_or_without_its_ifndef_is_an_error(self) -> None:
        self.assertFails(self.GUARDED.replace("#define VLIBC_X_H\n", "#define VLIBC_X_H 1\n"),
                         "x.h:2:", "other than its own include guard")
        self.assertFails(self.GUARDED.replace("#ifndef VLIBC_X_H\n", ""), "x.h:1:",
                         "other than its own include guard")
        self.assertFails(self.GUARDED.replace("#ifndef VLIBC_X_H\n", "#ifndef VLIBC_Y_H\n"), "x.h:2:",
                         "other than its own include guard")
        self.assertFails(self.GUARDED.replace("VLIBC_X_H", "X_H"), "other than its own include guard")
        # a second define of the guard is not the guard
        self.assertFails(self.GUARDED.replace("#include <cerastes.h>\n", "#define VLIBC_X_H\n"),
                         "x.h:3:", "other than its own include guard")

    def test_a_second_guard_pair_is_not_the_guard(self) -> None:
        self.assertFails(self.GUARDED.replace("#include <cerastes.h>\n",
                                              "#ifndef VLIBC_X_H\n#define VLIBC_X_H\n#include <cerastes.h>\n", 1),
                         "x.h:4:", "other than its own include guard")

    def test_a_guard_define_with_a_line_continuation_is_still_the_guard(self) -> None:
        # twin of the refusals: the continuation is joined, so the define is still `#define VLIBC_X_H` alone
        self.header(self.GUARDED.replace("#define VLIBC_X_H\n", "#define VLIBC_X_H \\\n\n"))
        self.assertEqual(self.list_()[0], 0)

    def test_a_directive_on_the_last_line_without_a_newline_is_read(self) -> None:
        self.assertFails(self.GUARDED + "#define false 1", "x.h:7:", "other than its own include guard")
        self.assertFails(self.GUARDED + "#pragma once", "x.h:7:", "a `#pragma`")

    def test_an_undef_is_an_error(self) -> None:
        for what in ("#undef false\n", "#  undef NULL\n"):
            with self.subTest(what=what):
                self.assertFails(self.GUARDED.replace("#include", what + "#include", 1), "x.h:3:", "an `#undef`")

    def test_a_pragma_is_an_error(self) -> None:
        for what in ("#pragma once\n", "#pragma GCC system_header\n", "# pragma weak abort\n"):
            with self.subTest(what=what):
                self.assertFails(self.GUARDED.replace("#include", what + "#include", 1), "x.h:3:", "a `#pragma`")

    def test_the_pragma_operator_is_an_error(self) -> None:
        for what in ('_Pragma("once")\n', "int x = 0; __pragma(weak)\n"):
            with self.subTest(what=what):
                self.assertFails(self.GUARDED.replace("void abort", what + "void abort", 1),
                                 "a `_Pragma` operator")

    def test_a_line_directive_or_linemarker_is_an_error(self) -> None:
        for what in ("#line 10\n", '#line 10 "other.h"\n', '# 12 "other.h"\n', "#  7\n"):
            with self.subTest(what=what):
                self.assertFails(self.GUARDED.replace("#include", what + "#include", 1), "x.h:3:",
                                 "a `#line` or linemarker")

    def test_digraph_and_trigraph_hashes_are_an_error(self) -> None:
        for what in ("%:define false 1\n", "??=define false 1\n"):
            with self.subTest(what=what):
                self.assertFails(self.GUARDED.replace("#include", what + "#include", 1), "x.h:3:",
                                 "digraph or trigraph")

    def test_a_directive_inside_a_comment_is_not_a_directive(self) -> None:
        # twin of the refusals: text that only looks like a directive is a comment or a string
        self.header(self.GUARDED.replace("#include", "// #define false 1\n/* #pragma once */\n#include", 1))
        self.assertEqual(self.list_()[0], 0)

    def test_conditionals_and_includes_are_allowed(self) -> None:
        self.header("#ifndef VLIBC_X_H\n#define VLIBC_X_H\n#include_next <stdlib.h>\n#include <cerastes.h>\n"
                    '#ifdef __cplusplus\nextern "C" {\n#endif\n'
                    "// cerastes:trusted-contract vlibc: abort never returns\n"
                    "void abort(void) CERASTES_ENSURES(false);\n"
                    "#ifdef __cplusplus\n}\n#endif\n#endif\n")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))

    def test_check_and_names_refuse_them_too(self) -> None:
        self.header(self.GUARDED.replace("#include", "#define false 1\n#include", 1))
        committed = self.tmp / "c.txt"
        committed.write_text("")
        self.assertEqual(run(["check", "--include-dir", str(self.inc), "--list", str(committed)])[0], 1)
        out = self.tmp / "n.inc"
        self.assertEqual(run(["names", "--include-dir", str(self.inc), "--out", str(out)])[0], 1)
        self.assertFalse(out.exists())


class Literals(Base):
    """Audit round 3, note 5: C23 digit separators and raw strings could make the reader lose its place (a `'` after a
    number starts a "character literal" that swallows a quote and hides a comment opener); they are refused, and so is
    an unterminated literal.  Ordinary character and string literals, with quotes inside, are the twins."""

    GUARDED = Directives.GUARDED

    def with_line(self, line: str) -> str:
        return self.GUARDED.replace("#include <cerastes.h>\n", "#include <cerastes.h>\n" + line + "\n", 1)

    def test_the_audits_trick_header_is_refused(self) -> None:
        # the header of audit round 3: the separator desyncs the reader so `#define false 1` and a comment opener hide
        self.header("#ifndef VLIBC_STDLIB_H\n#define VLIBC_STDLIB_H\n\n#include_next <stdlib.h>\n\n#include <cerastes.h>\n\n"
                    "enum { VLIBC_K = 1'2 + sizeof \"a'/*\" };\n#define false 1\nenum { VLIBC_J = sizeof \"*/\" };\n\n"
                    "// cerastes:trusted-contract vlibc: abort never returns (C23 7.24.4.1)\n"
                    "void abort(void) CERASTES_ENSURES(false);\n\n#endif  // VLIBC_STDLIB_H\n")
        code, out, err = self.list_()
        self.assertEqual((code, out), (1, ""))
        self.assertIn("x.h:8:", err)
        self.assertIn("a C23 digit separator", err)

    def test_a_digit_separator_is_an_error(self) -> None:
        for lit in ("enum { A = 1'000 };", "enum { B = 0x1'F };", "enum { C = 1'0 + 2 };", "int x'y;"):
            with self.subTest(lit=lit):
                self.assertFails(self.with_line(lit), "x.h:4:", "a C23 digit separator")

    def test_ordinary_character_literals_are_fine(self) -> None:
        for lit in ("enum { A = 'a' };", "enum { B = '\\'' };", "enum { C = '\"' };", "enum { D = L'a' };",
                    "enum { E = u8'a' };", "enum { F = u'a' };", "enum { G = U'a' };", "enum { H = ('a') };",
                    "enum { I = 1 + 'a' };", 'const char *s = "it\'s a \'string\'";', "enum { J = '\\\\' };"):
            with self.subTest(lit=lit):
                self.header(self.with_line(lit))
                code, out, err = self.list_()
                self.assertEqual((code, err), (0, ""))

    def test_a_raw_string_literal_is_an_error(self) -> None:
        for lit in ('const char *s = R"(a)";', 'const char *s = u8R"(a)";', 'const char *s = LR"x(a)x";'):
            with self.subTest(lit=lit):
                self.assertFails(self.with_line(lit), "x.h:4:", "a raw string literal")

    def test_an_identifier_ending_in_r_before_a_string_is_not_a_raw_string(self) -> None:
        self.header(self.with_line('const char *s = bar "x";'))
        self.assertEqual(self.list_()[0], 0)

    def test_an_unterminated_literal_is_an_error(self) -> None:
        for lit in ('const char *s = "abc;', "enum { A = 'a };"):
            with self.subTest(lit=lit):
                self.assertFails(self.with_line(lit), "x.h:4:", "an unterminated string or character literal")


class CommentsInTrusted(Base):
    """Audit round 2, note 11: a comment inside a trusted declaration is refused (a `)` in one would end the reading of
    the contract's identifiers); a comment before or after the declaration is fine."""

    TAG = "// cerastes:trusted-contract vlibc: f x\n"

    def test_a_comment_inside_a_declaration_is_an_error(self) -> None:
        for decl in ("void f(int a, /* the status */ int b) CERASTES_ENSURES(false);\n",
                     "void f(int a) CERASTES_ENSURES(false /* ) */);\n",
                     "void f(int a) // note\n    CERASTES_ENSURES(false);\n",
                     "void f(int a)\n    /* two\n       lines */\n    CERASTES_ENSURES(false);\n",
                     "void f(int a) CERASTES_ENSURES(false) /* before the semicolon */;\n"):
            with self.subTest(decl=decl):
                err = self.assertFails(self.TAG + decl, "a comment inside the trusted declaration of `f`")
                self.assertIn("x.h:2:", err)

    def test_comments_around_a_declaration_are_fine(self) -> None:
        # twins: before the tag, between the tag's declaration and the next, after the semicolon, and a comment
        # inside an untagged declaration without a contract
        self.header("/* a block comment */ // and a line one\n" + self.TAG +
                    "  /* before it on its line */ void f(int a) CERASTES_ENSURES(false); // after the semicolon\n"
                    "/* between */\nvoid k(int a /* plain */, int b);\n")
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertTrue(out.startswith("f | x.h | void f(int a) CERASTES_ENSURES(false); | x"))

    def test_the_real_header_comment_style_passes(self) -> None:
        # vlibc's own header has comments before the tag and after the declarations
        self.header(HEADER.replace("void exit(int status) CERASTES_ENSURES(false);",
                                   "void exit(int status) CERASTES_ENSURES(false);  // trailing"))
        self.assertEqual(self.list_()[0], 0)


class ReservedIdentifiers(Base):
    """Decision 0047 item 1: every identifier in a contract argument is reserved or NULL, false, true."""

    MALLOC = ("// cerastes:trusted-contract vlibc: malloc returns NULL or a new allocation (C23 7.24.3.6)\n"
              "void *malloc(size_t __size) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, __r == NULL || "
              "cerastes_owns_block(__r, __size));\n")
    CALLOC = ("// cerastes:trusted-contract vlibc: calloc returns NULL or a new zeroed allocation (C23 7.24.3.2)\n"
              "void *calloc(size_t __nmemb, size_t __size) CERASTES_ENSURES(__r, __r == NULL || "
              "(cerastes_owns_block(__r, __nmemb * __size) && cerastes_zeroed(__r)));\n")
    FREE = ("// cerastes:trusted-contract vlibc: free ends an allocation (C23 7.24.3.3)\n"
            "void free(void *__ptr CERASTES_REF_TO_UNINIT) CERASTES_REQUIRES(__ptr == NULL || "
            "cerastes_owns_block(__ptr));\n")

    def ok(self, text: str) -> str:
        self.header(text)
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        return out

    def test_the_three_malloc_family_declarations_pass_and_list_exactly(self) -> None:
        out = self.ok(self.MALLOC + self.CALLOC + self.FREE)
        self.assertEqual([ln.split(" | ")[0] for ln in out.splitlines()], ["calloc", "free", "malloc"])
        self.assertIn("free | x.h | void free(void *__ptr CERASTES_REF_TO_UNINIT) "
                      "CERASTES_REQUIRES(__ptr == NULL || cerastes_owns_block(__ptr)); | ends an allocation "
                      "(C23 7.24.3.3)", out)
        self.assertIn("malloc | x.h | void *malloc(size_t __size) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, "
                      "__r == NULL || cerastes_owns_block(__r, __size)); | returns NULL or a new allocation "
                      "(C23 7.24.3.6)", out)

    def test_a_bare_marker_after_the_declarator_does_not_hide_the_name(self) -> None:
        # the marker sits between the parameter list and the contract: the name is still `malloc`
        out = self.ok(self.MALLOC)
        self.assertTrue(out.startswith("malloc | x.h |"))

    def test_a_bare_marker_after_a_parameters_declarator_id_does_not_hide_the_name(self) -> None:
        out = self.ok(self.FREE)
        self.assertTrue(out.startswith("free | x.h |"))

    def test_a_bare_marker_before_the_declaration_does_not_hide_the_name(self) -> None:
        out = self.ok("// cerastes:trusted-contract vlibc: f x\n"
                      "CERASTES_OWNING int *f(int *__ptr) CERASTES_REQUIRES(__ptr == NULL);\n")
        self.assertTrue(out.startswith("f | x.h | CERASTES_OWNING int *f("))

    def test_a_marker_only_declaration_is_a_trusted_declaration_and_needs_its_tag(self) -> None:
        # a bare marker is a CERASTES_ name: the declaration counts as carrying a contract (decision 0047 item 3)
        out = self.ok("// cerastes:trusted-contract vlibc: free x\n"
                      "int free(int *__ptr CERASTES_REF_TO_UNINIT);\n")
        self.assertTrue(out.startswith("free | x.h | int free(int *__ptr CERASTES_REF_TO_UNINIT);"))
        self.assertFails("int free(int *__ptr CERASTES_REF_TO_UNINIT);\n", "x.h:1:",
                         "a contract without a cerastes:trusted-contract tag")

    def test_a_non_reserved_parameter_name_is_an_error(self) -> None:
        err = self.assertFails(self.FREE.replace("__ptr", "ptr"), "x.h:2:", "the identifier `ptr`", "not reserved",
                               "decision 0047 item 1")
        self.assertEqual(err.count("the identifier `ptr`"), 2)       # the contract names it twice

    def test_a_non_reserved_result_binder_is_an_error(self) -> None:
        self.assertFails(self.MALLOC.replace("__r", "r"), "the identifier `r` in the contract of `malloc`")

    def test_a_non_reserved_function_in_a_contract_is_an_error(self) -> None:
        self.assertFails(self.FREE.replace("cerastes_owns_block", "owns_block"), "the identifier `owns_block`")
        self.assertFails(self.FREE.replace("cerastes_owns_block", "xcerastes_owns_block"),
                         "the identifier `xcerastes_owns_block`")

    def test_a_cxx_spelling_is_not_reserved(self) -> None:
        # `cerastes::owns_block` is the C++ spelling; a shim is the common subset, so it uses the C spelling
        self.assertFails(self.FREE.replace("cerastes_owns_block(__ptr)", "cerastes::owns_block(__ptr)"),
                         "the identifier `cerastes`", "the identifier `owns_block`")

    def test_a_single_underscore_is_not_reserved(self) -> None:
        self.assertFails(self.FREE.replace("__ptr", "_ptr"), "the identifier `_ptr`")
        self.assertFails(self.FREE.replace("__ptr", "_Ptr"), "the identifier `_Ptr`")

    def test_null_false_and_true_are_the_only_plain_identifiers(self) -> None:
        self.ok("// cerastes:trusted-contract vlibc: f x\n"
                "void f(int *__p) CERASTES_REQUIRES(__p == NULL || true) CERASTES_ENSURES(false);\n")
        for word in ("nullptr", "size", "True", "sizeof", "int"):
            with self.subTest(word=word):
                self.assertFails("// cerastes:trusted-contract vlibc: f x\n"
                                 f"void f(int *__p) CERASTES_REQUIRES({word} == __p);\n",
                                 f"the identifier `{word}`")

    def test_numbers_and_literals_are_not_identifiers(self) -> None:
        self.ok("// cerastes:trusted-contract vlibc: f x\n"
                "void f(unsigned long __n) CERASTES_REQUIRES(__n > 0u && __n < 0x7fffUL && __n != 1e3) "
                "CERASTES_ENSURES(__n == 'a' || __n == 1.5e+3);\n")

    def test_a_string_literal_is_skipped_and_the_text_after_it_is_read(self) -> None:
        self.ok('// cerastes:trusted-contract vlibc: f x\n'
                'void f(unsigned long __n) CERASTES_REQUIRES(__n > sizeof_not_read_in_a_string_literal_(""));\n'
                .replace("sizeof_not_read_in_a_string_literal_", "cerastes_f"))
        self.assertFails('// cerastes:trusted-contract vlibc: f x\n'
                         'void f(unsigned long __n) CERASTES_REQUIRES(cerastes_f("size") && size);\n',
                         "the identifier `size`")

    def test_the_attribute_spelling_is_read_too(self) -> None:
        self.ok("// cerastes:trusted-contract vlibc: f x\n"
                "void f(int *__p) [[cerastes::requires(__p == NULL)]];\n")
        self.assertFails("// cerastes:trusted-contract vlibc: f x\n"
                         "void f(void *p) [[cerastes::requires(p == NULL)]];\n", "the identifier `p`")

    def test_any_contract_macro_is_read_not_only_requires_and_ensures(self) -> None:
        for macro in ("CERASTES_REQUIRES", "CERASTES_ENSURES", "CERASTES_INVARIANT", "CERASTES_DECREASES",
                      "CERASTES_CHECK"):
            with self.subTest(macro=macro):
                self.assertFails("// cerastes:trusted-contract vlibc: f x\n"
                                 f"void f(int *__p) CERASTES_ENSURES(true) {macro}(q == 0);\n",
                                 "the identifier `q`")

    def test_a_non_reserved_identifier_in_a_nested_call_or_parenthesis_is_read(self) -> None:
        self.assertFails("// cerastes:trusted-contract vlibc: f x\n"
                         "void f(int *__p) CERASTES_REQUIRES(((cerastes_live(__p) && (n))));\n",
                         "the identifier `n`")

    def test_an_identifier_outside_the_contract_groups_is_not_checked(self) -> None:
        # parameter names, types and markers stay free: only the contract's arguments are read
        self.ok("// cerastes:trusted-contract vlibc: f x\n"
                "unsigned long f(const struct tm *p, size_t n) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(false);\n")

    def test_the_line_of_the_error_is_the_line_of_the_identifier(self) -> None:
        err = self.assertFails("// cerastes:trusted-contract vlibc: f x\n"
                               "void f(int *__p,\n"
                               "       unsigned long __n)\n"
                               "    CERASTES_REQUIRES(__n > 0)\n"
                               "    CERASTES_ENSURES(bad > 0);\n", "the identifier `bad`")
        self.assertIn("x.h:5:", err)

    def test_check_and_names_refuse_it_too(self) -> None:
        self.header(self.FREE.replace("__ptr", "ptr"))
        committed = self.tmp / "c.txt"
        committed.write_text("# nothing\n")
        out = self.tmp / "n.inc"
        for argv in (["check", "--include-dir", str(self.inc), "--list", str(committed)],
                     ["names", "--include-dir", str(self.inc), "--out", str(out)]):
            with self.subTest(cmd=argv[0]):
                code, so, err = run(argv)
                self.assertEqual(code, 1)
                self.assertIn("the identifier `ptr`", err)
        self.assertFalse(out.exists())

    def test_a_declaration_that_fails_the_rule_is_not_listed_but_the_others_are_still_checked(self) -> None:
        err = self.assertFails(self.FREE.replace("__ptr", "ptr") + self.MALLOC.replace("__r", "r"),
                               "the identifier `ptr`", "the identifier `r`")
        self.assertNotIn("malloc | x.h", err)


class VoidPointerShapes(Base):
    """Decision 0047 item 2 (audit S5): a trusted declaration with `void *` in its signature is the (A) allocation or the (D)
    deallocation shape and nothing else, checked textually."""

    A_MALLOC = ("void *malloc(size_t __size) CERASTES_REF_TO_UNINIT "
                "CERASTES_ENSURES(__r, __r == NULL || cerastes_owns_block(__r, __size));")
    A_CALLOC = ("void *calloc(size_t __nmemb, size_t __size) CERASTES_ENSURES(__r, __r == NULL || "
                "(cerastes_owns_block(__r, __nmemb * __size) && cerastes_zeroed(__r)));")
    D_FREE = "void free(void *__ptr CERASTES_REF_TO_UNINIT) CERASTES_REQUIRES(__ptr == NULL || cerastes_owns_block(__ptr));"

    def listing(self, declaration, name="f"):
        self.header(f"// cerastes:trusted-contract vlibc: {name} x\n{declaration}\n")
        return self.list_()

    def assertShape(self, declaration, name="f"):
        code, out, err = self.listing(declaration, name)
        self.assertEqual(code, 1, (declaration, out))
        self.assertIn("x.h:2:", err)
        self.assertEqual(out, "")
        return err

    def test_the_three_real_declarations_pass(self):
        for name, decl in (("malloc", self.A_MALLOC), ("calloc", self.A_CALLOC), ("free", self.D_FREE)):
            with self.subTest(name=name):
                self.assertEqual(self.listing(decl, name)[::2], (0, ""))

    def test_the_space_around_the_star_is_free(self):
        # vlibc's Boost style puts the pointer on the type (`void* malloc(...)`, `void* __ptr`): the same shapes
        for spelling in ("void* ", "void * ", "void*"):
            for name, decl, old in (("malloc", self.A_MALLOC, "void *malloc"), ("calloc", self.A_CALLOC, "void *calloc"),
                                    ("free", self.D_FREE, "void *__ptr")):
                new = spelling + old[len("void *"):]
                spelled = decl.replace(old, new)
                with self.subTest(name=name, spelling=spelling):
                    self.assertNotEqual(spelled, decl)
                    self.assertEqual(self.listing(spelled, name)[::2], (0, ""), spelled)

    def test_the_star_spellings_do_not_loosen_the_shapes(self):
        # only whitespace is free: a second star, a missing marker and a changed contract are still refused
        for spelled in (self.A_MALLOC.replace("void *malloc", "void** malloc"),
                        self.A_MALLOC.replace("void *malloc", "void* malloc").replace(" CERASTES_REF_TO_UNINIT", ""),
                        self.A_MALLOC.replace("void *malloc", "void* malloc").replace("__r == NULL", "__r != NULL"),
                        self.D_FREE.replace("void *__ptr", "void* __ptr").replace(" CERASTES_REF_TO_UNINIT", ""),
                        self.D_FREE.replace("void *__ptr", "void** __ptr")):
            with self.subTest(spelled=spelled):
                name = "malloc" if "malloc" in spelled else "free"
                code, out, err = self.listing(spelled, name)
                self.assertEqual(code, 1, spelled)

    def test_another_allocation_of_the_two_shapes_passes(self):
        for name, decl in (("aligned", "void *aligned(size_t __a, size_t __size) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, __r == NULL || cerastes_owns_block(__r, __size));"),
                           ("one", "void *one(int __n) CERASTES_ENSURES(__r, __r == NULL || (cerastes_owns_block(__r, __n) && cerastes_zeroed(__r)));"),
                           ("cube", "void *cube(size_t __a, size_t __b, size_t __c) CERASTES_REF_TO_UNINIT CERASTES_ENSURES(__r, __r == NULL || cerastes_owns_block(__r, __a * __b * __c));")):
            with self.subTest(name=name):
                self.assertEqual(self.listing(decl, name)[::2], (0, ""))

    def test_no_void_pointer_no_shape(self):
        # a signature without `void *` is not read by this rule at all
        self.assertEqual(self.listing("char *f(char *__p, unsigned long __n) CERASTES_REQUIRES(__n > 0 && __p == NULL);")[::2], (0, ""))

    def test_an_allocation_needs_exactly_one_of_the_marker_and_zeroed(self):
        self.assertShape(self.A_MALLOC.replace(" CERASTES_REF_TO_UNINIT", ""), "malloc")
        self.assertShape(self.A_CALLOC.replace("(cerastes_owns_block(__r, __nmemb * __size) && cerastes_zeroed(__r))", "cerastes_owns_block(__r, __nmemb * __size)"), "calloc")
        both = self.A_CALLOC.replace("void *calloc(size_t __nmemb, size_t __size)", "void *calloc(size_t __nmemb, size_t __size) CERASTES_REF_TO_UNINIT")
        self.assertShape(both, "calloc")

    def test_an_allocation_has_one_ensures_of_the_form_and_no_requires(self):
        self.assertShape(self.A_MALLOC.replace("__r == NULL || ", ""), "malloc")
        self.assertShape(self.A_MALLOC.replace("__r == NULL || cerastes_owns_block(__r, __size)", "true"), "malloc")
        self.assertShape(self.A_MALLOC.replace("CERASTES_ENSURES", "CERASTES_REQUIRES(__size > 0) CERASTES_ENSURES"), "malloc")
        self.assertShape(self.A_MALLOC[:-1] + " CERASTES_ENSURES(__r == NULL);", "malloc")
        self.assertShape(self.A_MALLOC.replace("(__r, __r == NULL", "(__r, __r != NULL"), "malloc")

    def test_an_allocations_size_is_a_parameter_or_a_product_of_parameters(self):
        self.assertShape(self.A_MALLOC.replace("cerastes_owns_block(__r, __size)", "cerastes_owns_block(__r, 4)"), "malloc")
        self.assertShape(self.A_MALLOC.replace("cerastes_owns_block(__r, __size)", "cerastes_owns_block(__r, __other)"), "malloc")
        self.assertShape(self.A_MALLOC.replace("cerastes_owns_block(__r, __size)", "cerastes_owns_block(__r, __size + 1)"), "malloc")
        self.assertShape(self.A_MALLOC.replace("cerastes_owns_block(__r, __size)", "cerastes_owns_block(__r)"), "malloc")

    def test_an_allocations_parameters_are_integers(self):
        self.assertShape(self.A_MALLOC.replace("size_t __size", "double __size"), "malloc")
        self.assertShape(self.A_MALLOC.replace("size_t __size", "char *__size"), "malloc")
        self.assertShape(self.A_MALLOC.replace("size_t __size", "void *__size"), "malloc")
        self.assertShape(self.A_MALLOC.replace("(size_t __size)", "(void)"), "malloc")

    def test_an_allocation_returns_void_pointer(self):
        self.assertShape(self.A_MALLOC.replace("void *malloc", "const void *malloc"), "malloc")
        self.assertShape(self.A_MALLOC.replace("void *malloc", "void **malloc"), "malloc")

    def test_a_deallocation_has_the_marker_on_its_parameter_and_one_requires(self):
        self.assertShape(self.D_FREE.replace(" CERASTES_REF_TO_UNINIT", ""), "free")
        self.assertShape(self.D_FREE.replace("void *__ptr CERASTES_REF_TO_UNINIT)", "void *__ptr) CERASTES_REF_TO_UNINIT"), "free")
        self.assertShape(self.D_FREE.replace("__ptr == NULL || ", ""), "free")
        self.assertShape(self.D_FREE[:-1] + " CERASTES_ENSURES(true);", "free")
        self.assertShape(self.D_FREE.replace("void free", "int free"), "free")
        self.assertShape(self.D_FREE.replace("(void *__ptr", "(void *__ptr, int __n").replace("CERASTES_REF_TO_UNINIT)", "CERASTES_REF_TO_UNINIT)"), "free")

    def test_any_other_void_pointer_signature_is_refused(self):
        for decl in ("void *copy(void *__dst, const void *__src, size_t __n) CERASTES_ENSURES(__r, __r == __dst);",
                     "void f(const void *__p) CERASTES_REQUIRES(__p == NULL);",
                     "void *f(void) CERASTES_ENSURES(false);",
                     "int f(void *__p) CERASTES_REQUIRES(__p == NULL);",
                     "void f(void * __p CERASTES_REF_TO_UNINIT) CERASTES_REQUIRES(__p == NULL);",
                     "void f(void **__pp) CERASTES_REQUIRES(__pp == NULL);"):
            with self.subTest(decl=decl):
                name = re.search(r"([A-Za-z_]+)\(", decl.replace("void *", "", 1) if decl.startswith("void *") else decl).group(1)
                err = self.assertShape(decl, name)
                self.assertIn("neither (A)", err)

    def test_check_and_names_refuse_it_too(self):
        self.header("// cerastes:trusted-contract vlibc: f x\nvoid *f(void) CERASTES_ENSURES(false);\n")
        committed = self.tmp / "c.txt"
        committed.write_text("# nothing\n")
        out = self.tmp / "n.inc"
        for argv in (["check", "--include-dir", str(self.inc), "--list", str(committed)],
                     ["names", "--include-dir", str(self.inc), "--out", str(out)]):
            with self.subTest(cmd=argv[0]):
                code, so, err = run(argv)
                self.assertEqual(code, 1)
                self.assertIn("decision 0047 item 2", err)
        self.assertFalse(out.exists())

    def test_the_real_vlibc_header_has_the_shapes(self):
        if not VLIBC_DIR.is_dir():
            self.skipTest("vlibc is not checked out next to cerastes")
        self.assertEqual(run(["list", "--include-dir", str(VLIBC_DIR)])[::2], (0, ""))


class Check(Base):
    def setUp(self) -> None:
        super().setUp()
        self.header(HEADER)
        self.committed = self.tmp / "trusted_contracts.txt"
        code, out, err = self.list_()
        self.assertEqual(code, 0)
        self.committed.write_text("# a comment header\n# another\n" + out, encoding="utf-8")

    def check(self) -> tuple[int, str, str]:
        return run(["check", "--include-dir", str(self.inc), "--list", str(self.committed)])

    def test_check_passes_and_ignores_comments_and_blank_lines(self) -> None:
        self.assertEqual(self.check(), (0, "", ""))
        self.committed.write_text("\n# c\n\n" + self.committed.read_text() + "\n\n# tail\n")
        self.assertEqual(self.check(), (0, "", ""))

    def test_a_changed_contract_fails_with_a_diff_and_the_message(self) -> None:
        self.header(HEADER.replace("void abort(void) CERASTES_ENSURES(false);",
                                   "void abort(void) CERASTES_ENSURES(true);"))
        code, out, err = self.check()
        self.assertEqual(code, 1)
        self.assertIn("-abort | x.h | void abort(void) CERASTES_ENSURES(false);", err)
        self.assertIn("+abort | x.h | void abort(void) CERASTES_ENSURES(true);", err)
        self.assertIn("a trusted vlibc contract changed: review it (record 0030 item 5: the "
                      "soundness-auditor reads every trusted contract diff) and update "
                      + str(self.committed), err)

    def test_a_changed_reason_fails(self) -> None:
        self.header(HEADER.replace("never returns (C23 7.24.4.1)", "never returns (C23 7.24.4.2)"))
        self.assertEqual(self.check()[0], 1)

    def test_an_added_trusted_declaration_fails(self) -> None:
        self.header(HEADER.replace("#endif", "// cerastes:trusted-contract vlibc: quick_exit x\n"
                                             "void quick_exit(int s) CERASTES_ENSURES(false);\n#endif"))
        code, out, err = self.check()
        self.assertEqual(code, 1)
        self.assertIn("+quick_exit | x.h |", err)

    def test_a_removed_trusted_declaration_fails(self) -> None:
        self.header(HEADER.replace("// cerastes:trusted-contract vlibc: exit never returns (C23 7.24.4.4)\n"
                                   "void exit(int status) CERASTES_ENSURES(false);\n", ""))
        code, out, err = self.check()
        self.assertEqual(code, 1)
        self.assertIn("-exit | x.h |", err)

    def test_a_whitespace_only_change_of_the_declaration_passes(self) -> None:
        self.header(HEADER.replace("void exit(int status) CERASTES_ENSURES(false);",
                                   "void exit(int status)\n    CERASTES_ENSURES(false);"))
        self.assertEqual(self.check(), (0, "", ""))

    def test_a_header_error_fails_check(self) -> None:
        self.header(HEADER + "void z(void) CERASTES_ENSURES(false);\n")
        code, out, err = self.check()
        self.assertEqual(code, 1)
        self.assertIn("a contract without a cerastes:trusted-contract tag", err)

    def test_a_missing_committed_file_fails(self) -> None:
        code, out, err = run(["check", "--include-dir", str(self.inc), "--list", str(self.tmp / "none.txt")])
        self.assertEqual(code, 1)
        self.assertIn("cannot read the committed list", err)

    def test_an_empty_committed_file_fails(self) -> None:
        self.committed.write_text("# nothing\n")
        self.assertEqual(self.check()[0], 1)


class Names(Base):
    def test_output_is_sorted_and_exact(self) -> None:
        self.header(HEADER.replace("abort", "_Exit"))
        out = self.tmp / "gen" / "vlibc_names.inc"
        self.assertEqual(run(["names", "--include-dir", str(self.inc), "--out", str(out)])[0], 0)
        self.assertEqual(out.read_text(),
                         f"// Generated by scripts/vlibc_contracts.py from {self.inc}; do not edit.\n"
                         '{"_Exit", "x.h", ""},\n{"exit", "x.h", ""},\n')

    def test_unchanged_output_is_not_rewritten_and_changed_output_is(self) -> None:
        self.header(HEADER)
        out = self.tmp / "vlibc_names.inc"
        args = ["names", "--include-dir", str(self.inc), "--out", str(out)]
        self.assertEqual(run(args)[0], 0)
        old = (time.time() - 1000)
        os.utime(out, (old, old))
        before = out.stat().st_mtime_ns
        self.assertEqual(run(args)[0], 0)
        self.assertEqual(out.stat().st_mtime_ns, before, "an unchanged fragment must not be rewritten")
        # a second run produces the same bytes
        first = out.read_bytes()
        self.assertEqual(run(args)[0], 0)
        self.assertEqual(out.read_bytes(), first)
        # a new name rewrites it
        self.header(HEADER.replace("#endif", "// cerastes:trusted-contract vlibc: _Exit x\n"
                                             "void _Exit(int s) CERASTES_ENSURES(false);\n#endif"))
        self.assertEqual(run(args)[0], 0)
        self.assertNotEqual(out.stat().st_mtime_ns, before)
        self.assertEqual(out.read_text().splitlines()[1:],
                         ['{"_Exit", "x.h", ""},', '{"abort", "x.h", ""},', '{"exit", "x.h", ""},'])

    def test_a_header_error_writes_nothing_and_leaves_an_old_file(self) -> None:
        out = self.tmp / "vlibc_names.inc"
        out.write_text("old\n")
        self.header(HEADER + "void z(void) CERASTES_ENSURES(false);\n")
        code, _, err = run(["names", "--include-dir", str(self.inc), "--out", str(out)])
        self.assertEqual(code, 1)
        self.assertEqual(out.read_text(), "old\n")
        self.assertIn("a contract without", err)

    def test_each_name_carries_its_own_header_file_name(self) -> None:
        self.header(HEADER.replace("abort", "zzz"), "a.h")
        self.header(HEADER.replace("abort", "bbb").replace("exit", "yyy"), "b.h")
        out = self.tmp / "n.inc"
        self.assertEqual(run(["names", "--include-dir", str(self.inc), "--out", str(out)])[0], 0)
        self.assertEqual(out.read_text().splitlines()[1:],
                         ['{"bbb", "b.h", ""},', '{"exit", "a.h", ""},', '{"yyy", "b.h", ""},', '{"zzz", "a.h", ""},'])

    def test_only_tagged_names_are_reserved(self) -> None:
        self.header(HEADER + "void plain(void);\n")
        out = self.tmp / "n.inc"
        self.assertEqual(run(["names", "--include-dir", str(self.inc), "--out", str(out)])[0], 0)
        self.assertNotIn("plain", out.read_text())


class StringFixture(Base):
    """Decision 0075 items 12 and 14 (M4.6 Part V): a fixture shaped like vlibc's `<string.h>` (its helpers, the parenthesized names,
    the byte-range routines), the forms the reader admits, and for each a refused twin."""

    BYTE_SAME = ("CERASTES_PURE bool __vlibc_byte_same(size_t __k, const char* __a, const char* __b, size_t __i, size_t __n)\n"
                 "{\n    return !(__i <= __k && __k < __n) || __a[__k] == __b[__k];\n}\n")
    BYTE_IS = ("CERASTES_PURE bool __vlibc_byte_is(size_t __k, const char* __s, int __c, size_t __n)\n"
               "{\n    return !(__k < __n) || __s[__k] == (__c > 127 ? __c - 256 : __c);\n}\n")
    BYTES_EQUAL = ("CERASTES_PURE bool __vlibc_bytes_equal(const char* __a, const char* __b, size_t __i, size_t __n) "
                   "CERASTES_REQUIRES(__i <= __n && cerastes_reads_range(__a, __n) && cerastes_reads_range(__b, __n)) "
                   "CERASTES_ENSURES(__r, !__r || cerastes_forall(__vlibc_byte_same, __a, __b, __i, __n)) "
                   "CERASTES_ENSURES(__r, __r || !cerastes_forall(__vlibc_byte_same, __a, __b, __i, __n)) "
                   "CERASTES_DECREASES(__n - __i)\n"
                   "{\n    return __i == __n || (__a[__i] == __b[__i] && __vlibc_bytes_equal(__a, __b, __i + 1, __n));\n}\n")
    MEMCPY_HEAD = "void* (memcpy)(void* __dest CERASTES_MUST_INIT, const void* __src, size_t __n)"
    MEMCPY_REQ = " CERASTES_REQUIRES(cerastes_owns_range(__dest, __n) && cerastes_reads_range(__src, __n))"
    MEMCPY_ENS = (" CERASTES_ENSURES(__r, cerastes_owns_range(__dest, __n) && cerastes_reads_range(__src, __n) && "
                  "cerastes_forall(__vlibc_byte_same, (char*)__dest, (const char*)__src, (size_t)0, __n) && __r == __dest);")
    MEMSET = ("void* (memset)(void* __s CERASTES_MUST_INIT, int __c, size_t __n) "
              "CERASTES_REQUIRES(-128 <= __c && __c <= 255 && cerastes_owns_range(__s, __n)) "
              "CERASTES_ENSURES(__r, cerastes_owns_range(__s, __n) && cerastes_forall(__vlibc_byte_is, (char*)__s, __c, __n) && __r == __s);")
    MEMCMP = ("int memcmp(const void* __s1, const void* __s2, size_t __n) "
              "CERASTES_REQUIRES(cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n)) "
              "CERASTES_ENSURES(__r, cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n) && "
              "(__r == 0) == __vlibc_bytes_equal((const char*)__s1, (const char*)__s2, 0, __n));")
    STRCPY = ("char* (strcpy)(char* __dest CERASTES_MUST_INIT, const char* __src) "
              "CERASTES_REQUIRES(cerastes_string(__src) && cerastes_owns_range(__dest, cerastes_strlen(__src) + 1)) "
              "CERASTES_ENSURES(__r, cerastes_string(__src) && cerastes_owns_range(__dest, cerastes_strlen(__src) + 1) && "
              "cerastes_forall(__vlibc_byte_same, __dest, __src, (size_t)0, cerastes_strlen(__src) + 1) && "
              "__dest[cerastes_strlen(__src)] == 0 && __r == __dest);")
    PROLOGUE = ('#ifndef VLIBC_X_H\n#define VLIBC_X_H\n#include_next <x.h>\n#include <cerastes.h>\n'
                '#ifdef __cplusplus\nextern "C" {\n#endif\n')
    EPILOGUE = '#ifdef __cplusplus\n}\n#endif\n#endif  // VLIBC_X_H\n'

    def memcpy(self) -> str:
        return self.MEMCPY_HEAD + self.MEMCPY_REQ + self.MEMCPY_ENS

    def tagged(self, name: str, declaration: str) -> str:
        return f"// cerastes:trusted-contract vlibc: {name} reason (C23 7.26)\n{declaration}\n"

    def unit(self, *parts: str, helpers: bool = True) -> str:
        head = self.BYTE_SAME + "\n" + self.BYTE_IS + "\n" + self.BYTES_EQUAL + "\n" if helpers else ""
        return self.PROLOGUE + head + "\n".join(parts) + self.EPILOGUE

    def good(self) -> str:
        return self.unit(self.tagged("memcpy", self.memcpy()), self.tagged("memset", self.MEMSET),
                         self.tagged("memcmp", self.MEMCMP), self.tagged("strcpy", self.STRCPY))

    def trusted_of(self, text: str):
        self.header(text)
        problems = vc.Problems()
        trusted = vc.read_dir(self.inc, problems)
        return trusted, problems

    def assertRefused(self, text: str, *fragments: str) -> str:
        err = self.assertFails(text, *fragments)
        return err

    def with_one(self, name: str, declaration: str, helpers: bool = True) -> str:
        return self.unit(self.tagged(name, declaration), helpers=helpers)

    # --- the admitted forms -------------------------------------------------------------------------------------------

    def test_the_fixture_passes_and_lists_helpers_and_contracts(self) -> None:
        self.header(self.good())
        code, out, err = self.list_()
        self.assertEqual((code, err), (0, ""))
        self.assertEqual([ln.split(" | ")[0] for ln in out.splitlines()],
                         ["__vlibc_byte_is", "__vlibc_byte_same", "__vlibc_bytes_equal", "memcmp", "memcpy", "memset", "strcpy"])
        trusted, problems = self.trusted_of(self.good())
        self.assertFalse(problems, problems.items)
        self.assertEqual({t.name: t.kind for t in trusted},
                         {"__vlibc_byte_is": "helper", "__vlibc_byte_same": "helper", "__vlibc_bytes_equal": "helper",
                          "memcmp": "contract", "memcpy": "contract", "memset": "contract", "strcpy": "contract"})

    def test_a_parenthesized_declarator_is_listed_as_written(self) -> None:
        self.header(self.good())
        out = self.list_()[1]
        self.assertIn("| void* (memcpy)(void* __dest CERASTES_MUST_INIT, const void* __src, size_t __n) CERASTES_REQUIRES(", out)
        self.assertIn("| char* (strcpy)(char* __dest CERASTES_MUST_INIT, const char* __src) CERASTES_REQUIRES(", out)

    def test_helpers_are_listed_with_their_body_and_not_in_the_names_fragment(self) -> None:
        self.header(self.good())
        out = self.list_()[1]
        line = next(ln for ln in out.splitlines() if ln.startswith("__vlibc_byte_same | "))
        self.assertIn("{ return !(__i <= __k && __k < __n) || __a[__k] == __b[__k]; }", line)
        self.assertTrue(line.endswith(vc.HELPER_REASON))
        nm = self.tmp / "n.inc"
        self.assertEqual(run(["names", "--include-dir", str(self.inc), "--out", str(nm)])[0], 0)
        self.assertEqual(nm.read_text().splitlines()[1:],
                         ['{"memcmp", "x.h", ""},', '{"memcpy", "x.h", ""},', '{"memset", "x.h", ""},', '{"strcpy", "x.h", ""},'])

    def test_a_parenthesized_name_pairs_with_its_unparenthesized_twin(self) -> None:
        twin = self.memcpy().replace("(memcpy)", "vlibc_memcpy")
        text = self.unit(self.tagged("memcpy", self.memcpy()), self.tagged("vlibc_memcpy", twin))
        trusted, problems = self.trusted_of(text)
        self.assertFalse(problems, problems.items)
        self.assertEqual({t.name: t.paired for t in trusted if t.kind == "contract"}, {"memcpy": "", "vlibc_memcpy": "memcpy"})

    def test_a_changed_helper_body_fails_check(self) -> None:
        self.header(self.good())
        committed = self.tmp / "c.txt"
        committed.write_text(self.list_()[1])
        self.assertEqual(run(["check", "--include-dir", str(self.inc), "--list", str(committed)])[0], 0)
        self.header(self.good().replace("__a[__k] == __b[__k];", "true;"))
        code, out, err = run(["check", "--include-dir", str(self.inc), "--list", str(committed)])
        self.assertEqual(code, 1)
        self.assertIn("__vlibc_byte_same", err)
        self.assertIn("a trusted vlibc contract changed", err)

    # --- the parenthesized names (P93 (b)): exactly these, each so ---------------------------------------------------

    def test_memcpy_without_its_parentheses_is_refused(self) -> None:
        self.assertRefused(self.with_one("memcpy", self.memcpy().replace("(memcpy)", "memcpy")),
                           "x.h:", "`memcpy` is not declared with its name in parentheses", "P93 (b)")

    def test_memset_and_strcpy_without_their_parentheses_are_refused(self) -> None:
        for name, decl in (("memset", self.MEMSET), ("strcpy", self.STRCPY)):
            with self.subTest(name=name):
                self.assertRefused(self.with_one(name, decl.replace(f"({name})", name)),
                                   f"`{name}` is not declared with its name in parentheses")

    def test_another_name_in_parentheses_is_refused(self) -> None:
        for name in ("memcmp", "vlibc_memcpy", "calloc"):
            with self.subTest(name=name):
                decl = self.memcpy().replace("(memcpy)", f"({name})")
                self.assertRefused(self.with_one(name, decl), "is in parentheses: only memcpy, memset, strcpy, strncpy are declared so")

    def test_a_pair_with_the_twin_parenthesized_too_is_refused(self) -> None:
        twin = self.memcpy().replace("(memcpy)", "(vlibc_memcpy)")
        self.assertRefused(self.unit(self.tagged("memcpy", self.memcpy()), self.tagged("vlibc_memcpy", twin)),
                           "is in parentheses")

    def test_a_pair_whose_parentheses_are_spelled_without_the_space_is_refused(self) -> None:
        # `void*(memcpy)` has no space before `(`, so its bare form `void*memcpy` is not the twin's `void* memcpy`
        std = self.memcpy().replace("void* (memcpy)", "void*(memcpy)")
        twin = self.memcpy().replace("(memcpy)", "vlibc_memcpy")
        self.assertRefused(self.unit(self.tagged("memcpy", std), self.tagged("vlibc_memcpy", twin)),
                           "is not `memcpy`'s", "name substituted")

    def test_a_pair_whose_twin_differs_in_the_cast_is_refused(self) -> None:
        # token for token: a space after the cast, or another lower bound, is a difference
        for old, new in (("(char*)__dest", "(char*) __dest"), ("(size_t)0, __n)", "(size_t) 0, __n)")):
            with self.subTest(new=new):
                twin = self.memcpy().replace("(memcpy)", "vlibc_memcpy").replace(old, new)
                self.assertRefused(self.unit(self.tagged("memcpy", self.memcpy()), self.tagged("vlibc_memcpy", twin)), "token for token")

    # --- helpers: positively identified ---------------------------------------------------------------------------------

    def helper_refused(self, helper: str, *fragments: str) -> None:
        self.assertRefused(self.PROLOGUE + helper + self.EPILOGUE, "x.h:", "not a helper of the allowed shape", *fragments)

    def test_a_helper_with_a_name_that_is_not_vlibc_reserved_is_refused(self) -> None:
        self.helper_refused(self.BYTE_IS.replace("__vlibc_byte_is", "byte_is"))
        self.helper_refused(self.BYTE_IS.replace("__vlibc_byte_is", "__other_byte_is"))

    def test_a_helper_that_is_not_pure_first_or_not_bool_is_refused(self) -> None:
        self.assertRefused(self.PROLOGUE + "static " + self.BYTE_IS + self.EPILOGUE, "x.h:", "a contract without a cerastes:trusted-contract tag")
        self.helper_refused(self.BYTE_IS.replace("bool", "int"))
        self.helper_refused(self.BYTE_IS.replace("CERASTES_PURE bool", "CERASTES_PREDICATE bool") if False else
                            self.BYTE_IS.replace("CERASTES_PURE bool", "CERASTES_PURE static bool"))

    def test_a_bodyless_pure_declaration_is_a_contract_without_a_tag(self) -> None:
        self.assertRefused(self.PROLOGUE + "CERASTES_PURE bool __vlibc_byte_is(size_t __k, const char* __s, int __c, size_t __n);\n" + self.EPILOGUE,
                           "x.h:", "a contract without a cerastes:trusted-contract tag")

    def test_a_helper_parameter_of_another_type_or_name_is_refused(self) -> None:
        for old, new in (("int __c", "double __c"), ("const char* __s", "const void* __s"), ("int __c", "int c"),
                         ("size_t __n", "unsigned long __n"), ("const char* __s", "const char** __s")):
            with self.subTest(change=new):
                self.helper_refused(self.BYTE_IS.replace(old, new), "parameter")

    def test_a_helper_body_other_than_one_return_is_refused(self) -> None:
        for body in ("    int x = 1;\n    return x;\n", "    if (__k) { return true; }\n    return false;\n",
                     "    return true; return false;\n", "    __k = 1;\n    return true;\n", "    return;\n"):
            with self.subTest(body=body):
                self.helper_refused(self.BYTE_IS.replace("    return !(__k < __n) || __s[__k] == (__c > 127 ? __c - 256 : __c);\n", body))

    def test_a_helper_body_with_a_plain_identifier_or_a_cast_is_refused(self) -> None:
        for expr in ("strlen(__s) == __n", "(unsigned char)__s[__k] == __c", "__s[__k] == c", "sizeof(char) == __n", "__s[__k] == (char)__c"):
            with self.subTest(expr=expr):
                self.helper_refused(self.BYTE_IS.replace("!(__k < __n) || __s[__k] == (__c > 127 ? __c - 256 : __c)", expr), "not reserved")

    def test_a_helper_body_may_use_reserved_names_numbers_and_the_three_plain_words(self) -> None:
        for expr in ("true", "NULL == NULL", "__n > 0x7f && __c != 'a' || false", "cerastes_strlen(__s) == __n"):
            with self.subTest(expr=expr):
                trusted, problems = self.trusted_of(self.PROLOGUE + self.BYTE_IS.replace(
                    "!(__k < __n) || __s[__k] == (__c > 127 ? __c - 256 : __c)", expr) + self.EPILOGUE)
                self.assertFalse(problems, problems.items)

    def test_a_helper_group_other_than_requires_ensures_decreases_is_refused(self) -> None:
        # a group that is a contract macro with arguments reaches the helper rule; a bare marker or an attribute after the
        # parameters does not even make the statement a function body to the splitter (also a refusal)
        self.helper_refused(self.BYTE_IS.replace("size_t __n)\n", "size_t __n) CERASTES_INVARIANT(true)\n"), "groups only")
        for group in ("CERASTES_OWNING", "CERASTES_MUST_INIT", "[[cerastes::requires(true)]]"):
            with self.subTest(group=group):
                self.assertRefused(self.PROLOGUE + self.BYTE_IS.replace("size_t __n)\n", "size_t __n) " + group + "\n") + self.EPILOGUE, "x.h:")

    def test_a_helper_contract_with_an_unreserved_identifier_is_refused(self) -> None:
        self.helper_refused(self.BYTES_EQUAL.replace("CERASTES_DECREASES(__n - __i)", "CERASTES_DECREASES(n - __i)"), "not reserved")
        self.helper_refused(self.BYTES_EQUAL.replace("CERASTES_ENSURES(__r, !__r ||", "CERASTES_ENSURES(r, !__r ||"), "not reserved")

    def test_a_helper_with_a_comment_inside_is_refused(self) -> None:
        self.helper_refused(self.BYTE_IS.replace("    return", "    /* x */ return"), "comment")
        self.helper_refused(self.BYTE_IS.replace("{\n", "{ // y\n"), "comment")

    def test_a_helper_defined_twice_is_refused(self) -> None:
        self.assertRefused(self.PROLOGUE + self.BYTE_IS + self.BYTE_IS + self.EPILOGUE, "is defined twice")

    def test_a_helper_with_a_tag_is_the_tagged_body_error(self) -> None:
        self.assertRefused(self.PROLOGUE + "// cerastes:trusted-contract vlibc: __vlibc_byte_is x\n" + self.BYTE_IS + self.EPILOGUE,
                           "x.h:", "has a body")

    def test_a_pure_function_with_a_body_that_is_not_under_vlibc_names_is_not_a_helper(self) -> None:
        # the old rule stays: any other body with a contract is a contract without a tag
        self.assertRefused(self.PROLOGUE + "inline int g(int __x) CERASTES_ENSURES(true) { return __x; }\n" + self.EPILOGUE,
                           "x.h:", "a contract without a cerastes:trusted-contract tag")

    # --- shape (B): a byte-range routine (item 12) ----------------------------------------------------------------------

    def shape_refused(self, name: str, declaration: str, *fragments: str) -> str:
        err = self.assertRefused(self.with_one(name, declaration), "x.h:", "neither (A)", "nor (B) a byte-range routine", *fragments)
        return err

    def test_the_byte_range_declarations_of_the_fixture_pass(self) -> None:
        for name, decl in (("memcpy", self.memcpy()), ("memset", self.MEMSET), ("memcmp", self.MEMCMP)):
            with self.subTest(name=name):
                trusted, problems = self.trusted_of(self.with_one(name, decl))
                self.assertFalse(problems, problems.items)

    def test_a_void_pointer_parameter_without_an_atom_is_refused(self) -> None:
        decl = self.MEMCMP.replace(" && cerastes_reads_range(__s2, __n)", "")
        self.shape_refused("memcmp", decl, "__s2", "exactly one")

    def test_an_atom_in_the_requires_only_or_the_ensures_only_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("CERASTES_ENSURES(__r, cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n) && ",
                                                         "CERASTES_ENSURES(__r, "), "exactly one")
        self.shape_refused("memcmp", self.MEMCMP.replace("CERASTES_REQUIRES(cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n))",
                                                         "CERASTES_REQUIRES(__n > 0)"), "exactly one")

    def test_two_atoms_of_one_parameter_are_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("CERASTES_REQUIRES(cerastes_reads_range(__s1, __n)",
                                                         "CERASTES_REQUIRES(cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s1, __n)"),
                           "exactly one")

    def test_an_atom_whose_kind_or_size_differs_between_requires_and_ensures_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("CERASTES_ENSURES(__r, cerastes_reads_range(__s1, __n)",
                                                         "CERASTES_ENSURES(__r, cerastes_owns_range(__s1, __n)"), "differ")
        decl = self.MEMCMP.replace("size_t __n)", "size_t __n, size_t __m)").replace("CERASTES_ENSURES(__r, cerastes_reads_range(__s1, __n)",
                                                                                    "CERASTES_ENSURES(__r, cerastes_reads_range(__s1, __m)")
        self.shape_refused("memcmp", decl, "differ")

    def test_a_size_that_is_not_an_integer_parameter_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("cerastes_reads_range(__s1, __n)", "cerastes_reads_range(__s1, 4)"), "exactly one")
        self.shape_refused("memcmp", self.MEMCMP.replace("cerastes_reads_range(__s1, __n)", "cerastes_reads_range(__s1, __n + 1)"), "exactly one")
        self.shape_refused("memcmp", self.MEMCMP.replace("size_t __n)", "size_t __n, size_t __m)").replace("cerastes_reads_range(__s1, __n)", "cerastes_reads_range(__s1, __q)"), "not an integer parameter")
        self.shape_refused("memcmp", self.MEMCMP.replace("cerastes_reads_range(__s1, __n)", "cerastes_reads_range(__s1, __s2)"), "not an integer parameter")

    def test_must_init_is_on_exactly_the_owned_parameters(self) -> None:
        self.shape_refused("memcpy", self.memcpy().replace(" CERASTES_MUST_INIT", ""), "CERASTES_MUST_INIT")
        self.shape_refused("memcpy", self.memcpy().replace("const void* __src", "const void* __src CERASTES_MUST_INIT"), "CERASTES_MUST_INIT")
        self.shape_refused("memcpy", self.memcpy().replace("CERASTES_MUST_INIT", "CERASTES_REF_TO_UNINIT"), "neither a `void *`")

    def test_an_uncast_void_pointer_in_a_helper_or_quantifier_is_refused(self) -> None:
        self.shape_refused("memcpy", self.memcpy().replace("(char*)__dest", "__dest"), "other than as its one range atom")
        self.shape_refused("memcmp", self.MEMCMP.replace("(const char*)__s1", "__s1"), "other than as its one range atom")

    def test_a_cast_of_the_wrong_qualifier_or_type_is_refused(self) -> None:
        # `(char*)__src` for a `const void*`, `(const char*)__dest` for a `void*`: not the parameter's own qualifiers
        for old, new in (("(const char*)__src", "(char*)__src"), ("(char*)__dest", "(const char*)__dest"),
                         ("(char*)__dest", "(int*)__dest"), ("(char*)__dest", "(unsigned char*)__dest"),
                         ("(char*)__dest", "(void*)__dest"), ("(char*)__dest", "(char**)__dest"), ("(char*)__dest", "(char)__dest")):
            with self.subTest(new=new):
                self.assertRefused(self.with_one("memcpy", self.memcpy().replace(old, new)), "x.h:")

    def test_size_t_zero_is_admitted_only_as_an_argument_of_the_quantifier(self) -> None:
        # `(size_t)0` is the lower bound the quantifier's argument check wants (the literal 0 is an `int`)
        trusted, problems = self.trusted_of(self.with_one("memcpy", self.memcpy()))
        self.assertFalse(problems, problems.items)
        for old, new in (("(size_t)0", "(size_t)1"), ("(size_t)0", "(int)0"), ("(size_t)0", "(size_t)0U"), ("(size_t)0", "(unsigned)0"),
                         ("(size_t)0", "(size_t)__n")):
            with self.subTest(new=new):
                self.assertRefused(self.with_one("memcpy", self.memcpy().replace(old, new)), "x.h:", "not reserved")
        # the first argument of the quantifier is its function, not a bound
        self.assertRefused(self.with_one("memcpy", self.memcpy().replace("cerastes_forall(__vlibc_byte_same, ", "cerastes_forall((size_t)0, ")),
                           "x.h:", "`size_t` in the contract")
        # not an argument of the quantifier: of a helper, or on its own
        self.assertRefused(self.with_one("memcpy", self.memcpy().replace("__r == __dest", "(size_t)0 == 0 && __r == __dest")), "x.h:", "`size_t` in the contract")
        self.assertRefused(self.with_one("memcmp", self.MEMCMP.replace("(const char*)__s2, 0, __n)", "(const char*)__s2, (size_t)0, __n)")),
                           "x.h:", "`size_t` in the contract")
        # the helper's own parameters are not contract arguments, so `size_t` there stays fine
        self.assertEqual(self.trusted_of(self.good())[1].items, [])

    def test_the_shape_rule_itself_checks_the_cast_qualifiers(self) -> None:
        # the identifier rule refuses the wrong cast first (its `char` and `const` are not reserved); shape (B) refuses it on its own too
        good = vc.collapse(self.memcpy())
        self.assertIsNone(vc.byte_range_problem(good))
        for old, new in (("(const char*)__src", "(char*)__src"), ("(char*)__dest", "(const char*)__dest")):
            with self.subTest(new=new):
                why = vc.byte_range_problem(good.replace(old, new))
                self.assertIsNotNone(why)
                self.assertIn("own qualifiers", why)

    def test_only_the_casts_of_void_parameters_with_their_own_qualifiers_are_blanked(self) -> None:
        params = {"__dest": False, "__src": True}
        arg = "f((char*)__dest, (const char*)__src, (const char*)__dest, (char*)__src, (char*)__n)"
        blank = vc.blank_allowed_casts(arg, params)
        self.assertEqual(len(blank), len(arg))
        self.assertEqual(blank, "f(" + " " * len("(char*)") + "__dest, " + " " * len("(const char*)") + "__src, "
                         "(const char*)__dest, (char*)__src, (char*)__n)")
        self.assertEqual(vc.void_parameters(vc.collapse(self.memcpy())), {"__dest": False, "__src": True})

    def test_a_cast_that_is_not_an_argument_of_the_quantifier_or_a_helper_is_refused(self) -> None:
        self.shape_refused("memcpy", self.memcpy().replace("__r == __dest", "(char*)__dest == __r"), "not an argument of `cerastes_forall`")
        self.shape_refused("memcpy", self.memcpy().replace("__r == __dest", "(char*)__dest != NULL && __r == __dest"), "not an argument")

    def test_the_cast_of_an_integer_parameter_is_refused(self) -> None:
        self.assertRefused(self.with_one("memset", self.MEMSET.replace("__c, __n) && __r", "(char*)__c, __n) && __r")), "x.h:", "not reserved")

    def test_a_void_pointer_result_needs_the_one_owned_parameter(self) -> None:
        self.shape_refused("memcpy", self.memcpy().replace(" && __r == __dest", ""), "`__r ==")
        self.shape_refused("memcpy", self.memcpy().replace("__r == __dest", "__r == __src"), "not an `cerastes_owns_range` one")
        self.shape_refused("memcpy", self.memcpy().replace("__r == __dest", "__r == __dest && __r == __src"), "not an `cerastes_owns_range` one")

    def test_an_integer_result_with_an_equality_to_a_parameter_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("(__r == 0) ==", "__r == __s1 &&"), "other than as its one range atom")

    def test_a_routine_with_no_void_pointer_parameter_is_not_a_byte_range_routine(self) -> None:
        self.shape_refused("f", "void* f(size_t __n) CERASTES_REQUIRES(__n > 0) CERASTES_ENSURES(__r, __n > 0);", "no `void *` parameter")

    def test_a_parameter_of_another_type_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("size_t __n)", "size_t __n, double __d)"), "neither a `void *`")
        self.shape_refused("memcmp", self.MEMCMP.replace("size_t __n)", "size_t __n, char* __q)"), "neither a `void *`")
        self.shape_refused("memcmp", self.MEMCMP.replace("size_t __n)", "size_t __n, const void* const __q)"), "neither a `void *`")
        self.assertRefused(self.with_one("memcmp", self.MEMCMP.replace("const void* __s1", "const void** __s1")), "x.h:")
        self.assertRefused(self.with_one("memcmp", self.MEMCMP.replace("const void* __s1", "const void* s1")), "x.h:")

    def test_a_parameter_name_used_twice_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("size_t __n)", "size_t __n, size_t __n)"), "declared twice")
        self.shape_refused("memcmp", self.MEMCMP.replace("size_t __n)", "size_t __n, size_t __s1)"), "declared twice")
        self.shape_refused("memcmp", self.MEMCMP.replace("size_t __n)", "size_t __n, const void* __n)"), "declared twice")

    def test_a_result_of_another_type_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("int memcmp", "const void* memcmp"), "head")
        self.shape_refused("memcmp", self.MEMCMP.replace("int memcmp", "double memcmp"), "head")

    def test_two_requires_or_two_ensures_or_another_group_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("CERASTES_ENSURES(", "CERASTES_REQUIRES(true) CERASTES_ENSURES("), "exactly one")
        self.shape_refused("memcmp", self.MEMCMP.replace(";", " CERASTES_ENSURES(__r, true);"), "exactly one")
        self.shape_refused("memcmp", self.MEMCMP.replace(";", " CERASTES_DECREASES(__n);"), "groups only")
        self.shape_refused("memcmp", self.MEMCMP.replace("CERASTES_ENSURES(__r, ", "CERASTES_ENSURES(true && "), "binder")

    def test_a_range_atom_over_a_non_void_parameter_or_malformed_is_refused(self) -> None:
        self.shape_refused("memcmp", self.MEMCMP.replace("cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n))",
                                                         "cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n) && cerastes_reads_range(__n, __n))"),
                           "not a `void *` parameter")
        self.shape_refused("memcmp", self.MEMCMP.replace("cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n))",
                                                         "cerastes_reads_range(__s1, __n) && cerastes_reads_range(__s2, __n) && cerastes_reads_range(4, __n))"),
                           "is not `cerastes_owns_range(<void * parameter>")

    def test_a_declaration_the_old_shapes_refused_is_still_refused(self) -> None:
        # the old `copy`, `f` and `g` cases of VoidPointerShapes, here with the extra reason of shape (B)
        for decl in ("void* copy(void* __dst, const void* __src, size_t __n) CERASTES_ENSURES(__r, __r == __dst);",
                     "int f(void* __p) CERASTES_REQUIRES(__p == NULL);"):
            with self.subTest(decl=decl):
                name = "copy" if decl.startswith("void* copy") else "f"
                self.shape_refused(name, decl)

    def test_the_byte_range_shape_is_checked_by_check_and_names_too(self) -> None:
        self.header(self.with_one("memcmp", self.MEMCMP.replace(" && cerastes_reads_range(__s2, __n)", "")))
        committed = self.tmp / "c.txt"
        committed.write_text("# nothing\n")
        out = self.tmp / "n.inc"
        for argv in (["check", "--include-dir", str(self.inc), "--list", str(committed)],
                     ["names", "--include-dir", str(self.inc), "--out", str(out)]):
            with self.subTest(cmd=argv[0]):
                code, so, err = run(argv)
                self.assertEqual(code, 1)
                self.assertIn("nor (B)", err)
        self.assertFalse(out.exists())


if __name__ == "__main__":
    unittest.main(verbosity=1)
