#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for scripts/shim_fingerprint.py (decision 0083 item 4).

Each test is a twin for the check itself: it fails if what it covers is weakened.  The first classes need no toolchain (the
readers are stand-ins).  `FaultyShimTests` runs the real front end and compilers over a copy of the build's vlibc with one
fault each that was found while the shim's text was made, or by the audit of it (Audit P: the lost `noexcept`, NULL defined
again, the other platform's guard name, a shim header without an entry); each copy must be red, and the unchanged copy
green.  It is skipped where build/env.sh or a libstdc++ row is missing, and on macOS (the faults change nothing without libstdc++), unless
CERASTES_REQUIRE_E2E=1 on Linux, where it fails instead."""

from __future__ import annotations

import contextlib
import io
import os
import re
import shutil
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402
import shim_fingerprint as sf  # noqa: E402


def row(name="libstdc++", major="16", gcc=()):
    return sf.Row(name, name != "C", (), (), gcc, major)


def form(name, *lines, cxx=True):
    return sf.Form(name, lines, cxx)


class FakeReaders:
    """The readers of one form: `probes` and `macros` by reader ("front end", "without", "clang", "gcc"), and `reference` for the
    unit that `shim_macros` preprocesses itself."""

    def __init__(self, probes=None, macros=None, reference=None):
        self.probes, self.macros, self.reference = probes or {}, macros or {}, reference
        self.asked = []

    def front_probes(self, r, f):
        return self.probes.get("front end", probes_ok())

    def compiler_probes(self, r, f, which):
        return self.probes.get(which, probes_ok())

    def front_macros(self, r, f, without):
        if without and "#define __need_size_t" in f.lines:
            self.asked.append(f.lines)
            return self.reference
        return self.macros.get("without" if without else "front end", sf.Result(True, value={}))

    def compiler_macros(self, r, f, which):
        return self.macros.get(which, self.macros.get("front end", sf.Result(True, value={})))


def ok(**values):
    return sf.Result(True, value=values)


# every function of the shim's declared, so that no plain form's probe is dead
ALL_DECLARED = {f"fn{std}_{f}": 1 for f in sf.FUNCTIONS for std in ("", "_std")}


def probes_ok(**values):
    return sf.Result(True, value={**ALL_DECLARED, **values})


def macros(*names, text="1"):
    return {name: (None, (text,)) for name in names}


class ProbeTextTests(unittest.TestCase):
    AT = {3: "a", 4: "b"}
    GOOD = ('"t.cpp", line 3: error #144-D: a value of type "int" cannot be used to initialize an entity of type "char (*)[2]"\n'
            "t.cpp:4:7: error: invalid conversion from 'int' to 'char (*)[1]'\n")

    def test_every_probe_line_answers(self):
        self.assertEqual(sf.parse_probes(self.GOOD, self.AT).value, {"a": 1, "b": 0})

    def test_an_error_elsewhere_fails_the_reader_and_a_missing_answer_too(self):
        elsewhere = sf.parse_probes(self.GOOD + '"/usr/include/x.h", line 9: error #20: identifier "y" is undefined\n', self.AT)
        self.assertFalse(elsewhere.ok)
        self.assertTrue(sf.fails_in_a_header(elsewhere.error))
        missing = sf.parse_probes(self.GOOD.splitlines()[0] + "\n", self.AT)
        self.assertFalse(missing.ok)
        self.assertFalse(sf.fails_in_a_header(missing.error))
        own = sf.parse_probes('"t.cpp", line 1: error #5: could not open\n', self.AT)
        self.assertFalse(sf.fails_in_a_header(own.error))
        self.assertFalse(sf.fails_in_a_header("t.c:2:1: error: x"))

    def test_a_name_that_a_reader_calls_undeclared_is_zero_whatever_else_it_says(self):
        messages = (('"t.cpp", line 3: error #2730: the global scope has no "labs"', '"t.cpp", line 4: error: namespace "std" has no member "labs"'),
                    ('"t.c", line 3: error #20: identifier "labs" is undefined',
                     "t.cpp:4:31: error: no member named 'labs' in namespace 'std'"),
                    ("t.cpp:3:28: error: no member named 'labs' in the global namespace",
                     "t.c:4:25: error: call to undeclared library function 'labs' with type 'long (long)'"),
                    ("t.c:3:25: error: use of undeclared identifier 'labs'", "t.cpp:4:31: error: ‘labs’ is not a member of ‘std’"),
                    ("t.cpp:3:28: error: ‘::labs’ has not been declared", "t.c:4:25: error: ‘labs’ undeclared here (not in a function)"),
                    ("t.c:3:1: error: built-in function ‘labs’ must be directly called",
                     "t.cpp:4:55: error: reference to unresolved using declaration"))
        at = {3: "fn_labs", 4: "fn_std_labs"}
        for first, second in messages:
            text = f"{first}\n{second}\n" "t.c:4:8: error: incompatible 'char (*)[3]'\n"
            self.assertEqual(sf.parse_probes(text, at).value, {"fn_labs": 0, "fn_std_labs": 0}, text)

    def test_another_function_another_line_and_another_error_are_no_absence(self):
        declared = "t.cpp:4:31: error: cannot initialize 'char (*)[2]'"
        for text in ('"t.cpp", line 3: error: the global scope has no "labs2"',
                     '"t.cpp", line 3: error: no instance of function "shim_k_labs" matches the argument list',
                     "t.cpp:3:1: error: ‘abs’ undeclared"):
            self.assertFalse(sf.parse_probes(f"{text}\n{declared}\n", {3: "fn_labs", 4: "fn_std_labs"}).ok, text)
        # a line of the other comparisons takes no absence
        self.assertFalse(sf.parse_probes("t.cpp:3:1: error: ‘exit’ undeclared\n", {3: "exit"}).ok)

    def test_every_function_of_the_shim_has_a_probe_of_its_exact_type(self):
        self.assertEqual(len(sf.FUNCTIONS), 17)
        for cxx in (True, False):
            decls, probes = sf.type_probes(cxx)
            names = [name for name, _c in probes]
            for f in sf.FUNCTIONS:
                self.assertIn(f"fn_{f}", names)
                self.assertEqual(f"fn_std_{f}" in names, cxx)
            source, at = sf.probe_source(form("<stdlib.h>", "#include <stdlib.h>", cxx=cxx))
            self.assertEqual(sorted(n for n in at.values() if n.startswith("fn_")), sorted(names))
        decls, probes = sf.type_probes(True)
        self.assertIn("char (&shim_k_labs(long (*)(long) noexcept, int))[3];", decls)
        self.assertIn("char (&shim_k_labs(long (*)(long), long))[2];", decls)
        self.assertIn(("fn_std_labs", "sizeof(shim_k_labs(&std::labs, 0)) - 1"), probes)
        c = dict(sf.type_probes(False)[1])
        self.assertEqual(c["fn_strlen"], "_Generic(&strlen, __SIZE_TYPE__ (*)(const char*): 1, default: 2)")
        self.assertEqual(c["fn_abort"], "_Generic(&abort, void (*)(void): 1, default: 2)")

    def test_a_declaration_of_a_shim_header_is_found_however_it_stands(self):
        text = ("void abort(void) x();\nlong long llabs(long long __j);\nvoid* (memcpy)(void* d);\n// void free(void* p);\n"
                "CERASTES_PURE bool __vlibc_byte(int);\n#define __vlibc_noexcept_as(__call) noexcept(__call)\n    f(x);\n"
                "size_t strlen(const char* __s) __x((strlen)(__s));\n")
        self.assertEqual(sf.DECLARED.findall(text), ["abort", "llabs", "memcpy", "strlen"])

    def test_the_first_line_of_the_front_end_moves_the_probes_with_it(self):
        f = form("<stdlib.h>", "#include <stdlib.h>")
        plain, at = sf.probe_source(f)
        moved, moved_at = sf.probe_source(f, ("#define _FORTIFY_SOURCE 0",))
        self.assertEqual(moved, "#define _FORTIFY_SOURCE 0\n" + plain)
        self.assertEqual({line + 1: name for line, name in at.items()}, moved_at)


class AllowedTests(unittest.TestCase):
    def difference(self, form_name, name="exit", row_name="libstdc++", major="16", detail="front end 1, clang 0"):
        return sf.Difference("overload", row_name, form_name, name, detail, major)

    def test_a_guard_entry_covers_more_guards_and_counts_only_its_own(self):
        entry = sf.Allowed("overload", "exit", "r", guards=frozenset({"_STDLIB_H"}))
        one, two = "def _STDLIB_H <stdlib.h>", "def _STDLIB_H def _LIBCPP_STDLIB_H <stdlib.h>"
        self.assertTrue(entry.covers(self.difference(one)) and entry.used_by(self.difference(one)))
        self.assertTrue(entry.covers(self.difference(two)))
        self.assertFalse(entry.used_by(self.difference(two)))
        for name in ("<stdlib.h>", "def _LIBCPP_STDLIB_H <stdlib.h>", "def _STDLIB_HX <stdlib.h>"):
            self.assertFalse(entry.covers(self.difference(name)), name)
        # vlibc's guards, the pass-through macro and EXIT_FAILURE are no guards of a header of the platform's
        self.assertEqual(sf.guards_of("def VLIBC_STDLIB_H def _GLIBCXX_INCLUDE_NEXT_C_HEADERS def EXIT_FAILURE 1 <x>"),
                         frozenset())

    def test_name_row_detail_major_and_platform_each_narrow_an_entry(self):
        d = self.difference("<cmath>")
        self.assertTrue(sf.Allowed("overload", "exit", "r", row=r"^libstdc", detail=r"^front end 1", major="16").covers(d))
        for other in (sf.Allowed("overload", "exi", "r"), sf.Allowed("shim-macro", "exit", "r"), sf.Allowed("overload", "exit", "r", row=r"^libc\+\+$"),
                      sf.Allowed("overload", "exit", "r", detail=r"^front end 0"), sf.Allowed("overload", "exit", "r", major="14"),
                      sf.Allowed("overload", "exit", "r", form="<cstdlib>"), sf.Allowed("overload", "exit", "r", platform="nothing")):
            self.assertFalse(other.covers(d), other)

    def test_every_listed_leak_is_an_entry_of_its_own_guard_and_row_family(self):
        entries = sf.leak_entries()
        self.assertEqual(len(entries), sum(len(names.split()) for _g, _f, _c, names in sf.LEAKS))
        for entry in entries:
            self.assertTrue(entry.guards and entry.guards <= sf.GUARD_NAMES, entry)
            self.assertEqual(entry.reason, sf.Q2130)
            self.assertIn(entry.row, sf.ROW_FAMILIES.values())
        strlen = sf.Difference("overload", "libstdc++", "def _STDLIB_H <stdlib.h>", "strlen", "front end 1, clang 0")
        self.assertFalse(any(a.covers(strlen) for a in sf.ALLOWED), "a leak of <string.h>'s name under <stdlib.h>'s guard")
        public = sf.Difference("public-macro", "libc++", f"def _LIBCPP_STRING_H def {sf.STRING_GUARD} <string.h>", "offsetof",
                               "only the front end (clang)")
        self.assertFalse(any(a.covers(public) for a in sf.ALLOWED))


class PredeclaredTests(unittest.TestCase):
    """The front end's predeclared ::_Exit is allowed only where no build reads a declaration of it, and only that name."""

    def allows(self, form_name, row_name="libstdc++", name="_Exit", detail="front end 1, clang 0", check="type"):
        d = sf.Difference(check, row_name, form_name, name, detail)
        return any(a.covers(d) for a in sf.ALLOWED if a.reason == sf.PREDECLARED)

    def test_the_entry_is_bound_to_its_forms_rows_and_name(self):
        for f in ("<string.h>", "<cstring> <stddef.h>", "take(each) <cmath> <cstring>", "def _GLIBCXX_CSTDLIB <cstdlib>",
                  "<version> #undef _GLIBCXX_HOSTED #undef _GLIBCXX_USE_C99_STDLIB <cstdlib>"):
            self.assertTrue(self.allows(f), f)
        for f in ("<stdlib.h>", "<cstdlib>", "<vlibc/stdlib.h>", "def EXIT_FAILURE 1 <stdlib.h>", "<cstring> <cstdlib>",
                  "take(NULL) <cmath> <cstdlib>"):
            self.assertFalse(self.allows(f), f)
        for other in ({"name": "std::_Exit"}, {"name": "exit"}, {"detail": "front end 1, clang 2"}, {"detail": "front end 0, clang 1"},
                      {"detail": "front end 2, g++ 0"}, {"check": "shim-macro"}):
            self.assertFalse(self.allows("<string.h>", **other), other)
        self.assertTrue(self.allows("<string.h>", row_name="C"))
        self.assertFalse(self.allows("<string.h>", row_name="C", check="overload"))


class ReservedFirstTests(unittest.TestCase):
    """Question 2148, stated: behind <cmath> a request macro of <stddef.h>, or size_t's guard, differs under libstdc++."""

    FORMS = (("__need_NULL", "<cmath> def __need_NULL <cstdlib>", "only without vlibc"),
             ("__need_size_t", "<cmath> def __need_size_t <vlibc/stdlib.h>", "only without vlibc"),
             ("_SIZE_T", "<cmath> <stddef.h> #undef _SIZE_T <stdlib.h>", "only with vlibc"))

    def allows(self, name, form_name, detail, row_name="libstdc++-15", check="shim-macro"):
        d = sf.Difference(check, row_name, form_name, name, detail)
        return any(a.covers(d) for a in sf.ALLOWED if a.reason == sf.Q2148)

    def test_each_entry_is_bound_to_its_name_form_row_and_difference(self):
        for name, form_name, detail in self.FORMS:
            self.assertTrue(self.allows(name, form_name, detail), name)
            for other_name, other_form, _d in self.FORMS:
                self.assertEqual(self.allows(name, other_form, detail), name == other_name, (name, other_form))
            header = form_name.rsplit(" ", 1)[1]
            without_cmath = form_name.removeprefix("<cmath> ")
            string_form = form_name.replace(header, "<string.h>")
            for other in ({"form_name": without_cmath}, {"form_name": string_form}, {"row_name": "libc++"}, {"row_name": "C"},
                          {"check": "public-macro"}, {"detail": "another text"}):
                self.assertFalse(self.allows(**{"name": name, "form_name": form_name, "detail": detail, **other}), other)


class ShimDirectoryTests(unittest.TestCase):
    """The shim directory is listed: a header, or a declared function, that the table has no entry for is refused."""

    def refusal(self, files):
        with tempfile.TemporaryDirectory() as tmp:
            for name, text in files.items():
                path = Path(tmp) / "include" / "vlibc" / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(text)
            try:
                sf.refuse_unknown(Path(tmp))
            except rt.UsageError as err:
                return str(err)
        return ""

    def test_known_headers_and_their_vlibc_names_pass(self):
        self.assertEqual(self.refusal({"stdlib.h": "int abs(int j);\nvoid* vlibc_malloc(size_t n);\n", "string.h": "", "cstdlib": ""}), "")

    def test_a_header_without_an_entry_is_refused_wherever_it_stands(self):
        for name in ("stdio.h", "sys/types.h", "stdlib.h.bak", "cstring"):
            self.assertIn(name, self.refusal({"stdlib.h": "", name: "#include_next <x>\n"}), name)

    def test_a_function_that_has_no_type_probe_is_refused(self):
        self.assertIn("atoi", self.refusal({"stdlib.h": "int atoi(const char* s);\n"}))
        self.assertIn("strlen", self.refusal({"stdlib.h": "size_t strlen(const char* s);\n"}))

    def test_a_directory_that_is_not_there_is_refused(self):
        self.assertIn("not a vlibc source tree", self.refusal({}))


class TakeFormTests(unittest.TestCase):
    def test_the_macros_are_pushed_before_and_popped_after_the_first_include(self):
        forms = {f.name: f.lines for f in sf.take_forms(["NULL", "EXIT_SUCCESS"], True)}
        self.assertEqual(forms["take(each) <cmath> <cstdlib>"],
                         ('#pragma push_macro("NULL")', '#pragma push_macro("EXIT_SUCCESS")', "#include <cmath>",
                          '#pragma pop_macro("NULL")', '#pragma pop_macro("EXIT_SUCCESS")', "#include <cstdlib>"))
        self.assertEqual(forms["take(NULL) <cmath> <stdlib.h>"],
                         ('#pragma push_macro("NULL")', "#include <cmath>", '#pragma pop_macro("NULL")', "#include <stdlib.h>"))
        for name in ("take(NULL) <cmath> <cstdlib>", "take(each) <string.h> <string.h>", "take(NULL) <stdlib.h> <stdlib.h>"):
            self.assertIn(name, forms)
        c = {f.name for f in sf.take_forms(["NULL"], False)}
        self.assertIn("take(each) <string.h> <stdlib.h>", c)
        self.assertFalse(any("<c" in n for n in c), c)

    def test_the_macros_taken_are_the_public_ones_of_the_platforms_two_headers(self):
        class Platform:
            def __init__(self, both, empty=()):
                self.both, self.empty = both, empty

            def front_macros(self, r, f, without):
                assert without
                return sf.Result(True, value=macros(*(self.both if f.lines else self.empty)))

        self.assertEqual(sf.platform_macros(Platform(["NULL", "_R", "__P", "RAND_MAX", "unix"], ["unix"]), row()),
                         ["NULL", "RAND_MAX"])
        with self.assertRaises(rt.UsageError):
            sf.platform_macros(Platform(["RAND_MAX"]), row())


class DescribeTests(unittest.TestCase):
    def test_each_row_says_the_compilers_it_is_compared_with(self):
        env = {"CERASTES_CLANG_CXX": "/usr/bin/clang++-21", "CERASTES_GCC_CXX": "/usr/bin/g++-16"}
        with_gcc = sf.describe(env, row(gcc=()))
        self.assertIn("row libstdc++ 16: compared with clang++-21, and g++-16", with_gcc)
        without = sf.describe(env, row("libstdc++-15", "15", None))
        self.assertIn("row libstdc++-15 15: compared with clang++-21, not with g++", without)


class CheckTests(unittest.TestCase):
    """`check` and `main` over stand-in rows and differences: what is red."""

    def run_check(self, allowed, found, forms_filter="", rows=None):
        rows = rows or [row()]
        with tempfile.TemporaryDirectory() as tmp:
            vlibc = Path(tmp)
            (vlibc / "include" / "vlibc").mkdir(parents=True)
            (vlibc / "include" / "vlibc" / "stdlib.h").write_text("")
            with mock.patch.object(sf, "make_rows", return_value=(rows, vlibc, False)), \
                    mock.patch.object(sf, "platform_macros", return_value=[]), \
                    mock.patch.object(sf, "take_forms", return_value=[]), \
                    contextlib.redirect_stdout(io.StringIO()) as printed, \
                    mock.patch.object(sf, "forms", return_value=[form("<a>", "#include <a>"), form("def _STDLIB_H <a>", "x")]), \
                    mock.patch.object(sf, "compare_form", side_effect=lambda _r, r, f: [d for d in found if d.form == f.name]), \
                    mock.patch.object(sf, "unknown_guards", return_value=[]):
                result = sf.check({"CERASTES_INCLUDE_DIR": "i"}, None, forms_filter, "", 1, allowed)
                self.assertIn("shim_fingerprint: row libstdc++ 16: compared with", printed.getvalue())
                return result

    def test_a_run_compares_the_take_forms_and_refuses_an_unknown_shim_header(self):
        compared = []
        with tempfile.TemporaryDirectory() as tmp:
            shim = Path(tmp) / "include" / "vlibc"
            shim.mkdir(parents=True)
            with mock.patch.object(sf, "make_rows", return_value=([row()], Path(tmp), False)), \
                    mock.patch.object(sf, "platform_macros", return_value=["NULL", "RAND_MAX"]), \
                    mock.patch.object(sf, "compare_form", side_effect=lambda _r, _row, f: compared.append(f) or []), \
                    mock.patch.object(sf, "unknown_guards", return_value=[]), contextlib.redirect_stdout(io.StringIO()):
                sf.check({"CERASTES_INCLUDE_DIR": "i"}, None, "", "", 1, ())
                taken = [f for f in compared if f.name == "take(each) <cmath> <cstdlib>"]
                self.assertEqual(len(taken), 1)
                self.assertIn('#pragma push_macro("RAND_MAX")', taken[0].lines)
                (shim / "stdio.h").write_text("")
                with self.assertRaisesRegex(rt.UsageError, "stdio.h"):
                    sf.check({"CERASTES_INCLUDE_DIR": "i"}, None, "", "", 1, ())

    def test_an_entry_that_no_difference_used_is_stale_in_a_whole_run_only(self):
        entry = sf.Allowed("overload", "exit", "r", form="<a>")
        unallowed, stale, tasks, _runs = self.run_check((entry,), [])
        self.assertEqual((unallowed, stale, tasks), ([], [entry], 2))
        self.assertEqual(self.run_check((entry,), [], forms_filter="a")[1], [])
        d = sf.Difference("overload", "libstdc++", "<a>", "exit", "x")
        self.assertEqual(self.run_check((entry,), [d])[:2], ([], []))

    def test_a_guard_entry_used_only_by_more_guards_is_stale(self):
        entry = sf.Allowed("overload", "exit", "r", guards=frozenset({"_STDLIB_H"}))
        more = sf.Difference("overload", "libstdc++", "def _STDLIB_H def _LIBCPP_STDLIB_H <a>", "exit", "x")
        with mock.patch.object(self, "run_check", wraps=self.run_check):
            unallowed, stale, _t, _r = self.run_check((entry,), [sf.Difference("overload", "libstdc++", "def _STDLIB_H <a>", "exit", "x")])
            self.assertEqual((unallowed, stale), ([], []))
            self.assertEqual(self.run_check((entry,), [])[1], [entry])
        self.assertTrue(entry.covers(more) and not entry.used_by(more))

    def test_an_entry_of_a_row_that_is_not_there_is_not_stale(self):
        for entry in (sf.Allowed("overload", "exit", "r", row=r"^libc\+\+$"), sf.Allowed("overload", "exit", "r", major="14"),
                      sf.Allowed("overload", "exit", "r", platform="nothing")):
            self.assertEqual(self.run_check((entry,), [])[1], [], entry)

    def test_a_difference_without_an_entry_is_reported(self):
        d = sf.Difference("shim-macro", "libstdc++", "<a>", "offsetof", "only with vlibc")
        self.assertEqual(self.run_check((), [d])[0], [d])

    def status(self, unallowed, stale, reference):
        out = io.StringIO()
        with mock.patch.object(sf, "check", return_value=(unallowed, stale, 1, 1)), \
                mock.patch.object(sf, "is_reference", return_value=reference), \
                mock.patch.object(rt, "require"), mock.patch.object(rt, "load_env", return_value={}), \
                contextlib.redirect_stdout(out):
            return sf.main(["-j", "1"]), out.getvalue()

    def test_stale_entries_fail_on_the_reference_toolchain_and_differences_everywhere(self):
        entry = sf.Allowed("overload", "exit", "why not")
        d = sf.Difference("overload", "libstdc++", "<a>", "exit", "x")
        self.assertEqual(self.status([], [], True)[0], 0)
        self.assertEqual(self.status([], [entry], True)[0], 1)
        self.assertEqual(self.status([d], [], True)[0], 1)
        self.assertEqual(self.status([d], [], False)[0], 1)
        status, out = self.status([], [entry], False)
        self.assertEqual(status, 0)
        self.assertIn("STALE ALLOWED ENTRY overload exit", out)
        self.assertIn("not the reference toolchain", out)

    def test_the_reference_toolchain_is_one_platform_and_both_majors(self):
        for platform, clang, gcc, expected in (("linux", "21", "16", True), ("linux", "20", "16", False),
                                               ("linux", "21", "15", False), ("linux", "21", "", False),
                                               ("darwin", "21", "16", False)):
            with mock.patch.object(sf.sys, "platform", platform), mock.patch.object(sf, "major_of", return_value=clang), \
                    mock.patch.object(sf, "gcc_major", return_value=gcc):
                self.assertEqual(sf.is_reference({"CERASTES_CLANG_CXX": "c"}), expected, (platform, clang, gcc))

    def test_all_prints_every_name_and_every_form(self):
        found = [sf.Difference("shim-macro", "C", f"<a{f}>", f"_N{i:02}", "only with vlibc") for i in range(20) for f in range(5)]
        for every, expected in ((False, False), (True, True)):
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                sf.report(found, [], every)
            self.assertEqual("_N19" in out.getvalue(), expected, out.getvalue())
            self.assertEqual("<a4>" in out.getvalue(), expected, out.getvalue())


class CompareFormTests(unittest.TestCase):
    def compare(self, readers, r=None, f=None):
        return sf.compare_form(readers, r or row(), f or form("<stdlib.h>", "#include <stdlib.h>"))

    def test_a_fingerprint_a_macro_and_a_public_macro_each_differ(self):
        readers = FakeReaders(probes={"front end": probes_ok(exit=1), "clang": probes_ok(exit=0), "gcc": probes_ok(exit=1)},
                              macros={"front end": ok(**macros("_A", "B")), "without": ok(**macros("B")),
                                      "clang": ok(**macros("_Z")), "gcc": ok(**macros("B", text="2"))})
        found = {(d.check, d.name, d.detail) for d in self.compare(readers)}
        self.assertEqual(found, {("overload", "exit", "front end 1, clang 0"), ("shim-macro", "_A", "only with vlibc"),
                                 ("public-macro", "B", "only the front end (clang)"), ("public-macro", "B", "another text (g++)")})

    def test_a_lost_noexcept_is_a_difference_of_the_type_at_global_scope_and_in_std(self):
        lost = probes_ok(fn_labs=1, fn_std_labs=1)
        kept = probes_ok(fn_labs=2, fn_std_labs=2)
        readers = FakeReaders(probes={"front end": lost, "clang": kept, "gcc": kept})
        self.assertEqual({(d.check, d.name, d.detail) for d in self.compare(readers)},
                         {("type", "labs", "front end 1, clang 2"), ("type", "labs", "front end 1, g++ 2"),
                          ("type", "std::labs", "front end 1, clang 2"), ("type", "std::labs", "front end 1, g++ 2")})

    def test_a_plain_form_whose_type_probe_finds_nothing_is_reported(self):
        nothing = probes_ok(fn_labs=0)
        readers = FakeReaders(probes={"front end": nothing, "clang": nothing, "gcc": nothing})
        self.assertEqual([(d.check, d.name) for d in self.compare(readers)], [("type", "labs")])
        # the C++ names' header declares them in std
        nothing = probes_ok(fn_std_memcpy=0)
        readers = FakeReaders(probes={"front end": nothing, "clang": nothing, "gcc": nothing})
        self.assertEqual([(d.check, d.name) for d in self.compare(readers, f=form("<cstring>", "#include <cstring>"))],
                         [("type", "std::memcpy")])
        # another form says nothing about what must be declared
        other = form("def X <stdlib.h>", "#define X", "#include <stdlib.h>")
        nothing = probes_ok(fn_labs=0)
        readers = FakeReaders(probes={"front end": nothing, "clang": nothing, "gcc": nothing})
        self.assertEqual(self.compare(readers, f=other), [])

    def test_a_public_macro_that_only_a_compiler_has_is_a_difference_too(self):
        readers = FakeReaders(macros={"front end": ok(), "without": ok(), "clang": ok(**macros("C", "_C")), "gcc": ok()})
        self.assertEqual([(d.check, d.name, d.detail) for d in self.compare(readers)], [("public-macro", "C", "only clang")])

    def test_one_reader_that_fails_is_a_difference(self):
        readers = FakeReaders(probes={"clang": sf.Result(False, error='"/x.h", line 1: error')})
        self.assertEqual([(d.check, d.name) for d in self.compare(readers)], [("reader", "clang")])

    def test_where_no_reader_compiles_the_header_nothing_else_is_compared(self):
        bad = sf.Result(False, error='"/usr/include/x.h", line 1: error')
        readers = FakeReaders(probes={"front end": bad, "clang": bad, "gcc": bad},
                              macros={"front end": ok(**macros("_A")), "without": ok()})
        self.assertEqual([(d.check, d.name) for d in self.compare(readers)], [("reader", "no reader")])

    def test_probes_that_no_reader_answers_are_not_a_missing_build(self):
        bad = sf.Result(False, error="no answer for the probes ['exit']")
        readers = FakeReaders(probes={"front end": bad, "clang": bad, "gcc": bad},
                              macros={"front end": ok(**macros("_A")), "without": ok()})
        self.assertEqual({(d.check, d.name) for d in self.compare(readers)}, {("reader", "probes"), ("shim-macro", "_A")})

    def test_a_platform_guard_that_no_header_defines_is_reported(self):
        rows = [row()]
        guard = next(iter(sf.PLATFORM_GUARDS))
        defined = FakeReaders(macros={"without": ok(**macros(*sf.PLATFORM_GUARDS))})
        self.assertEqual(sf.unknown_guards(defined, rows), [])
        renamed = FakeReaders(macros={"without": ok(**macros(*[g for g in sf.PLATFORM_GUARDS if g != guard]))})
        self.assertEqual([(d.check, d.name) for d in sf.unknown_guards(renamed, rows)], [("guard", guard)])


class CollapseTests(unittest.TestCase):
    """What the shim's <stddef.h> brings under libc++'s and glibc's guards of <string.h> is one name, and nothing else is."""

    STRING = sf.STRING_GUARD
    GUARD = f"def _LIBCPP_STRING_H def {STRING} <string.h>"
    LINES = ("#define _LIBCPP_STRING_H", f"#define {STRING}", "#include <string.h>")

    def compare(self, with_vlibc, without, reference, r="libc++", lines=LINES, name=GUARD):
        readers = FakeReaders(reference=ok(**reference))
        found = sf.shim_macros(readers, row(r, "21", None), form(name, *lines), with_vlibc, without)
        return dict(found), readers.asked

    def test_reserved_names_of_the_reference_are_one_name(self):
        brought = macros("_R1", "_R2")
        found, asked = self.compare({**brought, **macros("_SIZE_T", "__GLIBC__")}, {}, {**brought, **macros("_SIZE_T", "__GLIBC__")})
        self.assertEqual(found, {sf.OF_STDDEF: "only with vlibc", "_SIZE_T": "only with vlibc", "__GLIBC__": "only with vlibc"})
        self.assertEqual(asked, [("#define _LIBCPP_STRING_H", f"#define {self.STRING}", "#define __need_size_t",
                                  "#include <stddef.h>")])

    def test_a_public_name_another_definition_and_a_name_outside_the_reference_stay(self):
        found, _ = self.compare({**macros("offsetof", "_R"), **macros("_OTHER", text="2"), **macros("_NEW")}, {},
                                {**macros("offsetof", "_R"), **macros("_OTHER")})
        self.assertEqual(found, {sf.OF_STDDEF: "only with vlibc", "offsetof": "only with vlibc", "_OTHER": "only with vlibc",
                                 "_NEW": "only with vlibc"})

    def test_a_name_of_the_reference_that_no_longer_comes_is_reported(self):
        found, _ = self.compare(macros("_R1"), {}, macros("_R1", "_R2"))
        self.assertEqual(found, {sf.OF_STDDEF: "only with vlibc", "_R2": "of <stddef.h> and not with vlibc"})
        # one that the side without vlibc has already is not expected from the shim
        found, _ = self.compare(macros("_R1", "_R2"), macros("_R2"), macros("_R1", "_R2"))
        self.assertEqual(found, {sf.OF_STDDEF: "only with vlibc"})

    def test_only_libcxx_both_guards_the_string_header_and_a_shim_that_is_read(self):
        brought = macros("_R")
        both = ("#define _LIBCPP_STRING_H", f"#define {self.STRING}")
        for r, lines, name in (
                ("libstdc++", self.LINES, self.GUARD),
                ("libc++", ("#define _LIBCPP_STRING_H", "#include <string.h>"), "def _LIBCPP_STRING_H <string.h>"),
                ("libc++", (f"#define {self.STRING}", "#include <string.h>"), f"def {self.STRING} <string.h>"),
                ("libc++", both + ("#include <cstring>",), f"def _LIBCPP_STRING_H def {self.STRING} <cstring>"),
                ("libc++", both + ("#define VLIBC_STRING_H", "#include <string.h>"),
                 f"def _LIBCPP_STRING_H def {self.STRING} def VLIBC_STRING_H <string.h>")):
            found, asked = self.compare(brought, {}, brought, r=r, lines=lines, name=name)
            self.assertEqual((found, asked), ({"_R": "only with vlibc"}, []), (r, name))


class FormTests(unittest.TestCase):
    def test_every_guard_and_every_pair_of_them_is_a_form(self):
        for cxx in (True, False):
            names = {f.name for f in sf.forms(cxx)}
            for h in ("stdlib.h", "string.h"):
                self.assertIn(f"<{h}>", names)
                self.assertIn(f"<{h}> <stddef.h>", names)
            self.assertIn(f"def {sf.STDLIB_GUARD} <stdlib.h>", names)
            self.assertIn(f"def {sf.STDLIB_GUARD} def EXIT_FAILURE 1 <stdlib.h>", names)
        names = {f.name for f in sf.forms(True)}
        for name in ("<cmath> #undef __THROW <cstdlib>", "<cmath> #undef __THROW #undef __GLIBC__ <cstdlib>",
                     "<cstdlib> #undef __GLIBC__ <vlibc/stdlib.h>", "<cstring> #undef __THROW #undef __GLIBC__ <vlibc/string.h>"):
            self.assertIn(name, names)
        self.assertIn(f"def {sf.OTHER_STDLIB_GUARD} <vlibc/stdlib.h>", names)
        self.assertIn(f"def {sf.OTHER_STRING_GUARD} <vlibc/string.h>", names)
        # the other platform's guard name (Audit P, N1), alone and beside the library's guard
        for name in (f"def {sf.OTHER_STDLIB_GUARD} <stdlib.h>", f"def _GLIBCXX_STDLIB_H def {sf.OTHER_STDLIB_GUARD} <stdlib.h>",
                     f"def _LIBCPP_CSTDLIB def {sf.OTHER_STDLIB_GUARD} <cstdlib>",
                     f"def {sf.OTHER_STRING_GUARD} def _LIBCPP_STRING_H <string.h>"):
            self.assertIn(name, names)
        for prior, c_names in (("<cmath> ", names), ("", {f.name for f in sf.forms(False)})):
            for first in ("def __need_NULL", "def __need_size_t", "<stddef.h> #undef _SIZE_T",
                          "def __vlibc_noexcept_as noexcept(false)"):
                first = prior + first
                self.assertIn(f"{first} <stdlib.h>", c_names)
                self.assertIn(f"{first} <string.h>", c_names)
        for guard in sorted(sf.GUARD_NAMES):
            self.assertTrue(any(guard in sf.guards_of(n) for n in names), guard)
        for name in ("def _GLIBCXX_CSTDLIB <cstdlib>", "def _GLIBCXX_CSTDLIB def EXIT_FAILURE 1 <cstdlib>",
                     "def _LIBCPP_CSTDLIB <cstdlib>", "def _GLIBCXX_INCLUDE_NEXT_C_HEADERS <cstdlib>", "def VLIBC_CSTDLIB <cstdlib>",
                     "def _GLIBCXX_CSTDLIB def _GLIBCXX_STDLIB_H <stdlib.h>",
                     "<version> #undef _GLIBCXX_HOSTED #undef _GLIBCXX_USE_C99_STDLIB <cstdlib>"):
            self.assertIn(name, names)


def real_prerequisites():
    """build/env.sh's environment where the faulty shims can be compared: Linux, the tools and a libstdc++ row."""
    if sf.DARWIN or not (rt.ROOT / "build" / "env.sh").is_file():
        return None
    env = rt.load_env()
    tools = [env.get("CERASTES_VERIFY"), env.get("CERASTES_FE"), env.get("CERASTES_CLANG_CXX"), env.get("CERASTES_GCC_CXX")]
    if not all(t and Path(t).is_file() for t in tools) or "libstdc++" not in env.get("CERASTES_CXX_LIBRARIES", "").split():
        return None
    return env


PASS = "_GLIBCXX_INCLUDE_NEXT_C_HEADERS"
KEPT_PASS = f"#ifdef {PASS}\n#include <stdlib.h>\n#else\n#define {PASS}\n#include <stdlib.h>\n#undef {PASS}\n#endif\n"
# The forwarders that were tried, by the fault each has, with the form that shows it and the line of the report.
FORWARDERS = {
    # the planning's first: the library's <stdlib.h> wrapper is read for a program that wrote only <cstdlib>
    "plain": ("#ifndef VLIBC_CSTDLIB\n#define VLIBC_CSTDLIB\n#include_next <cstdlib>\n#include <stdlib.h>\n#endif\n",
              "<cstdlib>", "overload abs_long"),
    # as approved (question 2123): the guard first, so a program that defines it reads no <cstdlib> of the library's at all.  Its
    # other fault, the macro undefined whoever set it, cannot be seen: libstdc++'s <cstdlib> (14, 15, 16) undefines the macro
    # itself before the forwarder could
    "approved": (f"#ifndef VLIBC_CSTDLIB\n#define VLIBC_CSTDLIB\n#include_next <cstdlib>\n#define {PASS}\n#include <stdlib.h>\n"
                 f"#undef {PASS}\n#endif\n", "def VLIBC_CSTDLIB <cstdlib>", "overload def_EXIT_FAILURE"),
    # the macro set and never unset: it stays defined behind <cstdlib>, where no build has it
    "left set": (f"#include_next <cstdlib>\n#ifndef VLIBC_CSTDLIB\n#define VLIBC_CSTDLIB\n#define {PASS}\n#include <stdlib.h>\n"
                 "#endif\n", "<cstdlib>", f"overload def_{PASS}"),
    # the record's first text (question 2131): the shim read in every case
    "every case": (f"#include_next <cstdlib>\n#ifndef VLIBC_CSTDLIB\n#define VLIBC_CSTDLIB\n{KEPT_PASS}#endif\n",
                   "def _GLIBCXX_CSTDLIB <cstdlib>", "overload def_EXIT_FAILURE"),
    # the guard's event alone: in libstdc++'s freestanding branch the guard is defined and no <stdlib.h> was read
    "the guard alone": ("#ifdef _GLIBCXX_CSTDLIB\n#include_next <cstdlib>\n#else\n#include_next <cstdlib>\n"
                        f"#ifdef _GLIBCXX_CSTDLIB\n#ifndef VLIBC_CSTDLIB\n#define VLIBC_CSTDLIB\n{KEPT_PASS}#endif\n#endif\n#endif\n",
                        "<version> #undef _GLIBCXX_HOSTED #undef _GLIBCXX_USE_C99_STDLIB <cstdlib>", "overload def_RAND_MAX"),
    # a test of a name in place of the guard's event: the program defines that name too
    "a name": (f"#include_next <cstdlib>\n#ifdef EXIT_FAILURE\n#ifndef VLIBC_CSTDLIB\n#define VLIBC_CSTDLIB\n{KEPT_PASS}#endif\n"
               "#endif\n", "def _GLIBCXX_CSTDLIB def EXIT_FAILURE 1 <cstdlib>", "overload def_RAND_MAX"),
}
# 0083 item 4 (d): the line by which the shim's <stdlib.h> adds its part only where the platform's header was read
PLATFORM_READ = "#if defined(_STDLIB_H) || (defined(__APPLE__) && defined(_STDLIB_H_))\n"
# 0083 item 4 (e): the helper by which a declaration keeps the platform's exception specification
KEEPS_NOEXCEPT = "#define __vlibc_noexcept_as noexcept\n"
DROPS_NOEXCEPT = "#define __vlibc_noexcept_as\n"
# where the helper says noexcept: a name that no program can take away (cerastes refuses the #undef)
GATE = "#if defined(__cplusplus) && defined(__gnu_linux__)\n"
HELPER = f"{GATE}{KEEPS_NOEXCEPT}#else\n{DROPS_NOEXCEPT}#endif\n"
# Faults of <stdlib.h>: the edit of the real text (old, new), the form and the line.
EDITS = {
    "the guard before the include_next": ((f"#include_next <stdlib.h>\n{PLATFORM_READ}#ifndef VLIBC_STDLIB_H\n#define VLIBC_STDLIB_H\n",
                                           f"#ifndef VLIBC_STDLIB_H\n#define VLIBC_STDLIB_H\n#include_next <stdlib.h>\n{PLATFORM_READ}"),
                                          "def VLIBC_STDLIB_H <stdlib.h>", "overload def_EXIT_FAILURE"),
    # 0083 item 4 (d), question 2141: the shim's part though the library's wrapper passed the platform's header by
    "the part without the platform's header": ((PLATFORM_READ, "#if 1\n"),
                                               "def _GLIBCXX_STDLIB_H <stdlib.h>", "overload malloc"),
    "the whole <stddef.h>": (("#define __need_size_t\n#include <stddef.h>", "#include <stddef.h>"),
                             "<stdlib.h>", "shim-macro offsetof"),
    # Audit P, F1: the declarations take noexcept out of the functions' types
    "no noexcept": ((KEEPS_NOEXCEPT, DROPS_NOEXCEPT), "<stdlib.h>", "type labs"),
    "no noexcept behind <cstdlib>": ((KEEPS_NOEXCEPT, DROPS_NOEXCEPT), "<cstdlib>", "type std::malloc"),
    # one function alone: no other comparison sees it
    "labs alone": (("long labs(long __j) __vlibc_noexcept_as ", "long labs(long __j) "), "<stdlib.h>", "type labs"),
    # a gate on macros that a program can take away after the platform's header was read
    "a gate the program can switch off": ((GATE, "#if defined(__cplusplus) && (defined(__THROW) || defined(__GLIBC__))\n"),
                                          "<cmath> #undef __THROW #undef __GLIBC__ <cstdlib>", "type labs"),
    # Audit P2: a program's own macro of the helper's name taken for vlibc's, and vlibc's left in its place
    "the program's helper taken": (("#undef __vlibc_noexcept_as\n" + HELPER, "#ifndef __vlibc_noexcept_as\n" + HELPER + "#endif\n"),
                                   "<cmath> def __vlibc_noexcept_as noexcept(false) <stdlib.h>", "reader front"),
    "the helper's name not given back": (('#pragma pop_macro("__vlibc_noexcept_as")\n', ""),
                                         "<cmath> def __vlibc_noexcept_as noexcept(false) <stdlib.h>", "shim-macro __vlibc_noexcept_as"),
    # Audit P, F3 (question 2146): the shim defines NULL again, which the program has taken away by a pragma
    "NULL again": (("#define __need_size_t\n", "#define __need_size_t\n#define __need_NULL\n"), "take(NULL) <cmath> <cstdlib>",
                   "shim-macro NULL"),
    "NULL again, every macro taken": (("#define __need_size_t\n", "#define __need_size_t\n#define __need_NULL\n"),
                                      "take(each) <cmath> <stdlib.h>", "public-macro NULL"),
    # Audit P, N1: the other platform's guard name taken for this one's
    "the other platform's guard": ((PLATFORM_READ, "#if defined(_STDLIB_H) || defined(_STDLIB_H_)\n"),
                                   "def _GLIBCXX_STDLIB_H def _STDLIB_H_ <stdlib.h>", "overload malloc"),
}
STRING_EDITS = {
    "no noexcept": ((KEEPS_NOEXCEPT, DROPS_NOEXCEPT), "<cstring>", "type std::strlen"),
    "no noexcept at global scope": ((KEEPS_NOEXCEPT, DROPS_NOEXCEPT), "<string.h>", "type strncpy"),
}


class FaultyShimTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.env = real_prerequisites()
        if cls.env is None:
            if os.environ.get("CERASTES_REQUIRE_E2E") == "1" and not sf.DARWIN:
                raise AssertionError("CERASTES_REQUIRE_E2E=1 but the front end, a compiler or a libstdc++ row is missing")
            raise unittest.SkipTest("needs Linux, the tools of build/env.sh and a libstdc++ row")

    def run_shim(self, forms_regex, edit=None):
        """(exit status, report) of the check over a copy of the build's vlibc, changed by `edit(shim directory)`."""
        with tempfile.TemporaryDirectory() as tmp:
            vlibc = Path(tmp) / "vlibc"
            shutil.copytree(Path(self.env["CERASTES_VLIBC_DIR"]) / "include", vlibc / "include")
            if edit:
                edit(vlibc / "include" / "vlibc")
            out = io.StringIO()
            with contextlib.redirect_stdout(out):
                status = sf.main(["--vlibc", str(vlibc), "--forms", forms_regex, "--rows", r"^libstdc\+\+$", "--all"])
            return status, out.getvalue()

    def assert_red(self, form_name, line, edit):
        """The form is red over the edited copy, with a difference of `line`'s comparison that names `line`'s name."""
        status, out = self.run_shim(f"^{re.escape(form_name)}$", edit)
        self.assertEqual(status, 1, out)
        check, name = line.split()
        self.assertRegex(out, rf"(?m)^DIFFERENCE {check} (\S+ )*{re.escape(name)}[ :]", out)
        # twin: the unchanged copy
        status, out = self.run_shim(f"^{re.escape(form_name)}$")
        self.assertEqual(status, 0, out)

    def test_every_forwarder_that_was_tried_is_red(self):
        for fault, (text, form_name, line) in FORWARDERS.items():
            with self.subTest(fault=fault):
                def edit(shim, text=text):
                    self.assertTrue((shim / "cstdlib").is_file(), "the build's vlibc has no <cstdlib> forwarder")
                    (shim / "cstdlib").write_text(text)
                self.assert_red(form_name, line, edit)

    def test_a_shim_header_with_an_old_fault_is_red(self):
        faults = [("stdlib.h", *item) for item in EDITS.items()] + [("string.h", *item) for item in STRING_EDITS.items()]
        for header, fault, ((old, new), form_name, line) in faults:
            with self.subTest(header=header, fault=fault):
                def edit(shim, header=header, old=old, new=new):
                    path = shim / header
                    text = path.read_text()
                    # the comment after `#include <stddef.h>` stays on its line
                    self.assertEqual(text.count(old), 1, f"the edit of {path} no longer applies")
                    path.write_text(text.replace(old, new))
                self.assert_red(form_name, line, edit)


    def test_the_check_lists_the_builds_shim_and_probes_every_function_it_declares(self):
        shim = Path(self.env["CERASTES_VLIBC_DIR"]) / "include" / "vlibc"
        self.assertEqual(sorted(p.name for p in shim.iterdir()), sorted(sf.SHIM_HEADERS))
        for header, functions in sf.SHIM_HEADERS.items():
            declared = {f for f in sf.DECLARED.findall((shim / header).read_text()) if not f.startswith(("vlibc_", "__"))}
            self.assertEqual(declared, set(functions), header)

    def test_a_reserved_name_form_is_red_without_its_entry(self):
        for name, form_name, _detail in ReservedFirstTests.FORMS:
            with self.subTest(form=form_name):
                only = f"^{re.escape(form_name)}$"
                with mock.patch.object(sf, "ALLOWED", tuple(a for a in sf.ALLOWED if a.reason != sf.Q2148)):
                    status, out = self.run_shim(only)
                self.assertEqual(status, 1, out)
                self.assertRegex(out, rf"(?m)^DIFFERENCE shim-macro {name}:")
                status, out = self.run_shim(only)
                self.assertEqual(status, 0, out)

    def test_a_third_shim_header_is_refused(self):
        def edit(shim):
            (shim / "stdio.h").write_text("#include_next <stdio.h>\n")
        errors = io.StringIO()
        with contextlib.redirect_stderr(errors):
            status, _out = self.run_shim("^<stdlib\\.h>$", edit)
        self.assertEqual(status, 2)
        self.assertIn("stdio.h", errors.getvalue())


if __name__ == "__main__":
    unittest.main()
