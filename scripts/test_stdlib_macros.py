#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for scripts/stdlib_macros.py (decision 0083 items 5 and 8).

Each test is a twin for the check itself: it fails if what it covers is weakened.  The first classes need no toolchain (the
readers are stand-ins).  `RealReadersTests` runs the real front end and compilers over two headers: the list as written is
green, and it is red with the closed list or the known list taken away.  It is skipped where build/env.sh or the front end
is missing, unless CERASTES_REQUIRE_E2E=1, where it fails instead."""

from __future__ import annotations

import contextlib
import io
import os
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402
import stdlib_macros as sm  # noqa: E402


def row(label="libstdc++-16", gxx=(), dirs=()):
    return sm.Row(label, (), (), gxx, "_GLIBCXX_RELEASE", dirs)


def table(**names):
    return {name: (None, (text,)) for name, text in names.items()}


def diff(row_="libstdc++-16", header="vector", name="A", side="fe"):
    return sm.Difference(row_, header, name, side)


class ParseTests(unittest.TestCase):
    def test_public_is_no_leading_underscore_and_every_cpp_feature_name(self):
        for name in ("offsetof", "errno", "__cpp_concepts", "__cpp_lib_clamp"):
            self.assertTrue(sm.public(name), name)
        for name in ("_Alignof", "__linux__", "__STDC_HOSTED__", "_GLIBCXX_RELEASE"):
            self.assertFalse(sm.public(name), name)

    def test_a_parameter_is_its_position_and_nothing_else_is(self):
        one = sm.parse_macros("#define offsetof(t, d) __builtin_offsetof(t, d)\n")
        two = sm.parse_macros("#define offsetof(TYPE, MEMBER) __builtin_offsetof (TYPE, MEMBER)\n")
        self.assertEqual(one, two)
        swapped = sm.parse_macros("#define offsetof(a, b) __builtin_offsetof(b, a)\n")
        self.assertNotEqual(one, swapped)
        other = sm.parse_macros("#define offsetof(a) __builtin_offsetof(a, a)\n")
        self.assertNotEqual(one, other)

    def test_object_like_and_function_like_and_text_differ(self):
        plain = sm.parse_macros("#define M (x)\n")
        function = sm.parse_macros("#define M(x) (x)\n")
        self.assertNotEqual(plain["M"], function["M"])
        self.assertNotEqual(sm.parse_macros("#define N 201907L\n")["N"], sm.parse_macros("#define N 202002L\n")["N"])
        self.assertEqual(sm.parse_macros("#define N 1 +  2\n")["N"], sm.parse_macros("#define N 1+2\n")["N"])

    def test_the_headers_are_listed_once(self):
        self.assertEqual(len(sm.HEADERS), len(set(sm.HEADERS)))
        for name in ("string", "vector", "cstdlib", "stdlib.h", "limits.h", "version"):
            self.assertIn(name, sm.HEADERS)

    def test_the_names_whose_presence_may_be_tested_are_read_from_the_list(self):
        tested = sm.excuses().tested
        self.assertIn("__cpp_constexpr", tested)
        self.assertNotIn("__cpp_template_auto", tested)

    def test_the_closed_list_is_read_from_the_back_end(self):
        listed = sm.closed_list()
        self.assertIn("__cpp_modules", listed)
        self.assertGreater(len(listed), 1000)
        with tempfile.TemporaryDirectory() as tmp:
            empty = Path(tmp) / "x.cpp"
            empty.write_text("// no list here\n")
            with self.assertRaises(rt.UsageError):
                sm.closed_list(paths=(empty,))

    def test_a_name_is_listed_in_its_languages_and_one_of_a_condition_apart(self):
        cxx, c = sm.closed_list("c++20"), sm.closed_list("c23")
        self.assertTrue("_Bool" in cxx and "_Bool" not in c)
        self.assertTrue("_STDATOMIC_H" in c and "_STDATOMIC_H" not in cxx)
        self.assertTrue("__cpp_concepts" in cxx and "__GNUC__" in c)
        # refused in conditions alone: it excuses no difference of the macro's text
        self.assertNotIn("toupper", c)
        self.assertIn("toupper", sm.closed_list("c23", conditions=True))
        self.assertIn("htons", sm.closed_list("c++20", conditions=True))
        self.assertNotIn("toupper", sm.closed_list("c++20", conditions=True))

    def test_the_excuses_are_read_from_the_back_end_and_the_measurement(self):
        excuse = sm.excuses()
        self.assertTrue("INT_MAX" in excuse.spelled and "NULL" not in excuse.spelled)
        self.assertEqual(len(excuse.aliases), 19)
        self.assertTrue("atomic_load" in excuse.left_off and "INT32_MAX" in excuse.presence)


class CompareTests(unittest.TestCase):
    def names(self, found):
        return [(d.name, d.side) for d in found]

    def test_each_side_and_each_text_is_a_difference(self):
        front = table(SAME="1", ONLY_FRONT="1", TEXT="1", NOT_GXX="1")
        others = {"clang": table(SAME="1", ONLY_CLANG="1", TEXT="2", NOT_GXX="1"), "g++": table(SAME="1", TEXT="1", ONLY_GXX="1")}
        found = sm.compare_unit("libstdc++-16", "vector", front, others, frozenset())
        self.assertEqual(self.names(found),
                         [("NOT_GXX", "fe"), ("ONLY_CLANG", "clang"), ("ONLY_FRONT", "fe"), ("ONLY_GXX", "g++"),
                          ("TEXT", "clang-text")])

    def test_a_listed_name_an_own_name_and_a_reserved_name_are_left_out(self):
        front = table(LISTED="1", CERASTES_H="1", cerastes_old="1", VLIBC_STDLIB_H="1", _RESERVED="1", OTHER="1")
        found = sm.compare_unit("r", "h", front, {"clang": {}}, frozenset({"LISTED"}))
        self.assertEqual(self.names(found), [("OTHER", "fe")])

    def test_a_listed_name_whose_presence_may_be_tested_is_compared_for_its_presence_alone(self):
        excuse = sm.Excuses(tested=frozenset({"TESTED"}))
        listed = frozenset({"TESTED"})
        front = table(TESTED="1")
        self.assertEqual(sm.compare_unit("r", "h", front, {"clang": table(TESTED="2")}, listed, excuse), [])
        found = sm.compare_unit("r", "h", front, {"clang": {}}, listed, excuse)
        self.assertEqual(self.names(found), [("TESTED", "fe")])


class ExcuseTests(unittest.TestCase):
    EXCUSE = sm.Excuses(frozenset({"SPELLED"}), frozenset({"ALIAS"}), frozenset({"LEFT"}), frozenset({"PRESENT"}))

    def test_a_text_is_excused_by_its_spelling_and_a_presence_by_its_measurement_and_neither_by_the_other(self):
        for name, side, want in (("SPELLED", "g++-text", True), ("SPELLED", "fe", False), ("SPELLED", "g++", False),
                                 ("ALIAS", "g++-text", True), ("ALIAS", "clang", False), ("LEFT", "g++", True),
                                 ("LEFT", "clang-text", True), ("PRESENT", "fe", True), ("PRESENT", "g++-text", False),
                                 ("_mm_add", "g++", True), ("_MM_ADD", "g++", False), ("OTHER", "g++-text", False)):
            self.assertEqual(self.EXCUSE.excused(name, side), want, (name, side))

    def test_the_wide_run_compares_the_reserved_names(self):
        front = table(_RESERVED="1", __CERASTES__="1", CERASTES_H="1")
        wide = sm.compare_unit("r", "h", front, {"clang": {}}, frozenset(), sm.Excuses(wide=True))
        self.assertEqual([(d.name, d.side) for d in wide], [("_RESERVED", "fe")])
        self.assertEqual(sm.compare_unit("r", "h", front, {"clang": {}}, frozenset()), [])

    def test_a_name_that_optimization_defines_or_changes_is_red_unless_refused(self):
        plain = table(SAME="1", CHANGED="1", _BODY="1")
        optimized = table(SAME="1", CHANGED="2", ADDED="1", REFUSED="1", _RESERVED="1", _BODY="2")
        found = sm.compare_optimized("r", "h", "g++", plain, optimized, frozenset({"REFUSED"}))
        self.assertEqual([(d.name, d.side) for d in found],
                         [("ADDED", "g++-O2"), ("CHANGED", "g++-O2"), ("_RESERVED", "g++-O2")])


class KnownTests(unittest.TestCase):
    def known(self, **changes):
        base = {"rows": "^libstdc", "headers": ("vector",), "names": "A|B", "side": "fe", "reason": "r"}
        base.update(changes)
        return sm.Known(**base)

    def test_row_header_name_and_side_each_narrow_an_entry(self):
        entry = self.known()
        self.assertTrue(sm.matches(entry, diff()))
        self.assertFalse(sm.matches(entry, diff(row_="libc++-21")))
        self.assertFalse(sm.matches(entry, diff(header="list")))
        self.assertFalse(sm.matches(entry, diff(name="AB")))
        self.assertFalse(sm.matches(entry, diff(side="clang")))
        self.assertTrue(sm.matches(self.known(headers="*"), diff(header="list")))
        self.assertTrue(sm.matches(self.known(headers=("(none)",)), diff(header="")))

    def test_an_unlisted_difference_and_an_unused_entry_are_both_reported(self):
        used, unused = self.known(), self.known(names="C")
        unlisted, stale = sm.judge([diff(), diff(name="D")], (used, unused), [row()])
        self.assertEqual([d.name for d in unlisted], ["D"])
        self.assertEqual(stale, [unused])

    def test_an_entry_that_this_run_could_not_use_is_not_stale(self):
        absent = self.known(rows="^libstdc\\+\\+-14$")
        of_gxx = self.known(side="g++")
        self.assertEqual(sm.judge([], (absent,), [row()])[1], [])
        self.assertEqual(sm.judge([], (of_gxx,), [row(gxx=None)])[1], [])
        self.assertEqual(sm.judge([], (of_gxx,), [row(gxx=())])[1], [of_gxx])
        self.assertEqual(sm.judge([], (self.known(side="g++-text"),), [row(gxx=None)])[1], [])


class FakeReaders:
    """`tables` maps (who, header) to a table, or None where that reader does not read the header."""

    def __init__(self, tables):
        self.tables = tables
        self.count = 0

    def front(self, r, header):
        return self.tables.get(("fe", header), {})

    def compiler(self, r, header, who):
        return self.tables.get((who, header), {})


class UnitTests(unittest.TestCase):
    def test_a_header_that_one_reader_does_not_read_is_a_difference_and_one_that_none_reads_is_unreadable(self):
        found, state = sm.check_unit(FakeReaders({("clang", "h"): None}), row(), "h", frozenset())
        self.assertEqual([(d.name, d.side) for d in found], [("(the header)", "clang")])
        self.assertEqual(state, "")
        readers = FakeReaders({("fe", "h"): None, ("clang", "h"): None, ("g++", "h"): None})
        self.assertEqual(sm.check_unit(readers, row(), "h", frozenset()), ([], "unreadable"))

    def test_a_header_of_the_library_defines_the_version_macro(self):
        with tempfile.TemporaryDirectory() as tmp:
            (Path(tmp) / "vector").write_text("")
            here = row(dirs=(tmp,))
            found, _ = sm.check_unit(FakeReaders({}), here, "vector", frozenset())
            self.assertEqual([(d.name, d.side) for d in found], [("_GLIBCXX_RELEASE", "fe")])
            defined = FakeReaders({("fe", "vector"): table(_GLIBCXX_RELEASE="16")})
            self.assertEqual(sm.check_unit(defined, here, "vector", frozenset())[0], [])
            # no file of the library's: the C library's own header
            self.assertEqual(sm.check_unit(FakeReaders({}), here, "limits.h", frozenset())[0], [])


class OwnHeaderUnitTests(unittest.TestCase):
    def test_a_header_of_a_compilers_own_that_a_reader_refuses_is_left_out(self):
        readers = FakeReaders({("clang", "x.h"): None})
        self.assertEqual(sm.check_unit(readers, row(), "x.h", frozenset(), sm.Excuses(own=frozenset({"x.h"}))), ([], ""))
        self.assertEqual(len(sm.check_unit(readers, row(), "x.h", frozenset())[0]), 1)

    def test_the_wide_run_reads_each_compiler_again_with_optimization(self):
        class Optimizing(FakeReaders):
            def compiler(self, r, header, who, optimize=False):
                return table(MACRO="1") if optimize else {}

        found, _ = sm.check_unit(Optimizing({}), row(), "h", frozenset(), sm.Excuses(wide=True))
        self.assertEqual([(d.name, d.side) for d in found], [("MACRO", "clang-O2"), ("MACRO", "g++-O2")])
        self.assertEqual(sm.check_unit(Optimizing({}), row(), "h", frozenset(), sm.Excuses(wide=True), frozenset({"MACRO"}))[0],
                         [])


class RunTests(unittest.TestCase):
    """check() and main() over stand-in readers."""

    def check(self, tables, known=(), unreadable=(), header_filter="", headers=("h",)):
        readers = FakeReaders(tables)
        with mock.patch.object(sm, "make_rows", return_value=[row()]), \
                mock.patch.object(sm, "Readers", return_value=readers), \
                mock.patch.object(sm, "closed_list", return_value=frozenset()):
            return sm.check({}, header_filter, "", 1, known, unreadable, headers)

    def test_a_difference_is_reported_and_a_run_of_a_part_has_no_stale_entry(self):
        entry = sm.Known(".", "*", "Z", "fe", "r")
        unlisted, stale, stale_unread, new_unread, units, _runs = self.check({("fe", "h"): table(A="1")}, (entry,))
        self.assertEqual([d.name for d in unlisted], ["A"])
        self.assertEqual((stale, stale_unread, new_unread, units), ([entry], [], [], 2))
        self.assertEqual(self.check({}, (entry,), header_filter="h")[1], [])

    def test_an_unread_header_is_red_unless_listed_and_a_listed_one_that_is_read_is_stale(self):
        nobody = {("fe", "h"): None, ("clang", "h"): None, ("g++", "h"): None}
        self.assertEqual(self.check(nobody)[3], [("libstdc++-16", "h")])
        listed = ((".", "h", "why"),)
        self.assertEqual(self.check(nobody, unreadable=listed)[3], [])
        self.assertEqual(self.check({}, unreadable=listed)[2], list(listed))

    def main(self, unlisted, stale, reference):
        results = (unlisted, stale, [], [], 1, 1)
        with mock.patch.object(rt, "load_env", return_value={}), mock.patch.object(rt, "require"), \
                mock.patch.object(sm, "check", return_value=results), \
                mock.patch.object(sm, "is_reference", return_value=reference), \
                contextlib.redirect_stdout(io.StringIO()):
            return sm.main(["-j", "1"])

    def test_differences_fail_everywhere_and_stale_entries_on_the_reference_toolchain(self):
        entry = sm.Known(".", "*", "Z", "fe", "r")
        self.assertEqual(self.main([], [], True), 0)
        self.assertEqual(self.main([diff()], [], False), 1)
        self.assertEqual(self.main([], [entry], True), 1)
        self.assertEqual(self.main([], [entry], False), 0)

    def test_a_missing_front_end_is_no_pass(self):
        with mock.patch.object(rt, "load_env", return_value={}), contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(sm.main([]), 2)


class LanguageAndOwnHeaderTests(unittest.TestCase):
    """`--language c23` and `--own-headers` (question 2040): the C readers are C readers, the headers of GCC's own
    directory are listed, and neither run reports a stale entry, having no list of its own."""

    ENV = {"CERASTES_VERIFY": "v", "CERASTES_CLANG_CXX": "clang++", "CERASTES_GCC_CXX": "g++", "CERASTES_FE": "fe"}

    def commands(self, row_, header="stddef.h"):
        seen = []

        def fake(cmd, env, timeout, cwd=None, text=None):
            seen.append((list(cmd), sorted(p.name for p in Path(cwd).iterdir())))
            return mock.Mock(returncode=0, stdout="", stderr="")

        with tempfile.TemporaryDirectory() as tmp, mock.patch.object(rt, "run_in_group", fake):
            readers = sm.Readers(self.ENV, Path(tmp))
            readers.front(row_, header)
            readers.compiler(row_, header, "clang")
            readers.compiler(row_, header, "g++")
        return seen

    def test_a_c_row_reads_c_and_a_cxx_row_reads_cxx(self):
        c = self.commands(sm.Row("c23", (), (), (), "", (), "c23"))
        self.assertEqual([files for _cmd, files in c], [["t.c"]] * 3)
        for cmd, _files in c[1:]:
            self.assertEqual(cmd[1:4], ["-std=c23", "-x", "c"])
            self.assertEqual(cmd[-1], "t.c")
        cxx = self.commands(row())
        self.assertEqual([files for _cmd, files in cxx], [["t.cpp"]] * 3)
        for cmd, _files in cxx[1:]:
            self.assertEqual(cmd[1], "-std=c++20")
            self.assertNotIn("-x", cmd)

    def test_the_c_row_takes_the_front_ends_c_words(self):
        with mock.patch.object(rt, "run_in_group",
                               return_value=mock.Mock(returncode=0, stdout="-D__CERASTES__=1\n--c23\n", stderr="")) as run:
            (only,) = sm.make_c_rows(self.ENV)
        self.assertEqual(run.call_args[0][0], ["v", "--cerastes_print_edg_command", "c23"])
        self.assertEqual((only.label, only.front, only.language, only.library_dirs), ("c23", ("--c23",), "c23", ()))

    def test_gccs_own_directory_is_listed_and_an_empty_answer_is_no_list(self):
        with tempfile.TemporaryDirectory() as tmp:
            for name in ("stddef.h", "cpuid.h", "note.txt"):
                (Path(tmp) / name).write_text("")
            answer = mock.Mock(returncode=0, stdout=tmp + "\n", stderr="")
            with mock.patch.object(rt, "run_in_group", return_value=answer) as run:
                self.assertEqual(sm.own_headers(self.ENV), ("cpuid.h", "stddef.h"))
            self.assertEqual(run.call_args[0][0], ["g++", "-print-file-name=include"])
        # gcc echoes the word where it knows no such file
        with mock.patch.object(rt, "run_in_group", return_value=mock.Mock(returncode=0, stdout="include\n", stderr="")):
            with self.assertRaises(rt.UsageError):
                sm.own_headers(self.ENV)

    def run_check(self, known, **options):
        readers = FakeReaders({})
        with mock.patch.object(sm, "make_rows", return_value=[row()]), \
                mock.patch.object(sm, "make_c_rows", return_value=[sm.Row("c23", (), (), (), "", (), "c23")]), \
                mock.patch.object(sm, "own_headers", return_value=("stddef.h", "cpuid.h")), \
                mock.patch.object(sm, "Readers", return_value=readers), \
                mock.patch.object(sm, "closed_list", return_value=frozenset()), \
                mock.patch.object(sm, "check_unit", return_value=([], "")) as unit:
            result = sm.check({}, "", "", 1, known, (), **options)
        return result, [(call.args[1].label, call.args[2]) for call in unit.call_args_list]

    def test_each_option_chooses_its_rows_and_headers_and_reports_no_stale_entry(self):
        entry = sm.Known(".", "*", "Z", "fe", "r")
        (_u, stale, _su, _n, _units, _runs), seen = self.run_check((entry,), headers=("vector",))
        self.assertEqual((stale, seen), ([entry], [("libstdc++-16", ""), ("libstdc++-16", "vector")]))
        (_u, stale, *_rest), seen = self.run_check((entry,), language="c23")
        self.assertEqual(stale, [])
        self.assertEqual({r for r, _h in seen}, {"c23"})
        self.assertEqual([h for _r, h in seen], [""] + list(sm.C_HEADERS + sm.C_ONLY_HEADERS))
        (_u, stale, *_rest), seen = self.run_check((entry,), own=True, headers=("stddef.h",))
        self.assertEqual(stale, [])
        self.assertEqual([h for _r, h in seen], ["", "stddef.h", "cpuid.h"])

    def test_the_wide_run_is_both_languages_both_compilers_headers_and_the_platforms(self):
        entry = sm.Known(".", "*", "Z", "fe", "r")
        (_u, stale, *_rest), seen = self.run_check((entry,), headers=("vector",), wide=True)
        self.assertEqual(stale, [entry])
        posix = list(sm.POSIX_HEADERS)
        self.assertEqual([h for r, h in seen if r == "libstdc++-16"], ["", "vector", *posix, "cpuid.h", "stddef.h"])
        self.assertEqual([h for r, h in seen if r == "c23"],
                         ["", *sm.C_HEADERS, *sm.C_ONLY_HEADERS, *posix, "cpuid.h"])

    def test_an_unknown_language_is_refused(self):
        with self.assertRaises(rt.UsageError):
            self.run_check((), language="c11")


class RealReadersTests(unittest.TestCase):
    """The real front end and compilers over two headers of the default library."""

    HEADERS = ("climits", "cstddef")

    @classmethod
    def setUpClass(cls):
        try:
            cls.env = rt.load_env()
            rt.require(cls.env, "CERASTES_VERIFY", "CERASTES_FE", "CERASTES_CLANG_CXX", "CERASTES_CXX_LIBRARIES")
        except (rt.UsageError, OSError) as err:
            if os.environ.get("CERASTES_REQUIRE_E2E") == "1":
                raise
            raise unittest.SkipTest(str(err))

    def run_check(self, known=sm.KNOWN, listed=None, headers="^(climits|cstddef)$", wide=False, without=""):
        real = sm.closed_list
        patches = [mock.patch.object(sm, "closed_list", return_value=listed)] if listed is not None else []
        if without:
            patches = [mock.patch.object(sm, "closed_list", lambda *a, **k: real(*a, **k) - {without})]
        with contextlib.ExitStack() as stack:
            for patch in patches:
                stack.enter_context(patch)
            return sm.check(self.env, headers, "-16$|-21$", 4, known, wide=wide)

    def test_the_lists_as_written_are_green(self):
        unlisted, _stale, _stale_unread, new_unread, units, _runs = self.run_check()
        self.assertEqual((unlisted, new_unread), ([], []))
        self.assertGreaterEqual(units, 3)

    def test_without_the_known_list_it_is_red(self):
        if not sm.is_reference(self.env):
            self.skipTest("the wide run's lists are the reference toolchain's")
        self.assertEqual(self.run_check(headers="^cpuid\\.h$", wide=True)[0], [])
        unlisted = self.run_check(known=(), headers="^cpuid\\.h$", wide=True)[0]
        self.assertIn("__cpuid", {d.name for d in unlisted})

    def test_without_one_name_of_the_closed_list_it_is_red(self):
        unlisted = self.run_check(without="__cpp_pack_indexing")[0]
        self.assertEqual({d.name for d in unlisted}, {"__cpp_pack_indexing"})

    def test_without_the_closed_list_a_listed_name_is_red(self):
        unlisted = self.run_check(listed=frozenset())[0]
        self.assertIn("__cpp_modules", {d.name for d in unlisted})


if __name__ == "__main__":
    unittest.main()
