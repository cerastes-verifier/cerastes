#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test for scripts/stdlib_values.py (decision 0083 item 7).

Each test is a twin for the check itself: it fails if what it covers is weakened.  Every red case has a fixture that
makes it happen, over stand-in readers that write the three readers' diagnostics, so those need no toolchain.
`RealReadersTests` runs the real front end and compilers over a short list: green as it should be, and red for each cause.
It is skipped where build/env.sh or the front end is missing, unless CERASTES_REQUIRE_E2E=1, where it fails instead."""

from __future__ import annotations

import contextlib
import io
import os
import re
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402
import stdlib_values as sv  # noqa: E402

FE = sv.FRONT_END
PRINTED = re.compile(r'^    \{ constexpr long long c = \(long long\)\((.*)\); std::printf\("(\d+) %lld\\n", c\); \}$')
ASSERTED = re.compile(r'^static_assert\(\(long long\)\((.*)\) == (.*), "(R\d+)"\);$')
ENV = {"CERASTES_CLANG_CXX": sys.executable}


def library(label="libstdc++-16", gxx="g++-16", default=True):
    family, major = label.rsplit("-", 1)
    return sv.Library(label, family, int(major), (), (), gxx, default)


def rows(text):
    return sv.parse_rows(text)


class FakeReaders:
    """The three readers over stand-in values.  `values` maps (who, expression) to the value that reader has, or, for a
    printer, ("g++ -O2", expression) for one level; an expression not named is 1 for everybody.  `broken` holds (who,
    expression) that does not compile.  `silent`: readers that stop before the last assertion; `stray`: readers with an
    error that names no row.  (library's name, who, expression) is one library's assertion."""

    def __init__(self, values=None, broken=(), silent=(), stray=()):
        self.values, self.broken, self.silent, self.stray = values or {}, set(broken), set(silent), set(stray)

    def value(self, who, expression, level=""):
        return self.values.get((f"{who} {level}".strip(), expression), self.values.get((who, expression), 1))

    def error(self, who, line, text):
        if who == FE:
            return f'"t.cpp", line {line}: error #1574: {text}'
        return f"t.cpp:{line}:7: error: {text}"

    def execute(self, library, who, level, source):
        out, errors = [], []
        for number, line in enumerate(source.split("\n"), 1):
            m = PRINTED.match(line)
            if not m:
                continue
            expression, index = m.group(1), m.group(2)
            if (who, expression) in self.broken:
                errors.append(self.error(who, number, f"'{expression}' was not declared"))
            out.append(f"{index} {self.value(who, expression, level)}")
        if errors:
            return 1, "\n".join(errors), ""
        return 0, "", "\n".join(out) + "\n"

    def check(self, library, who, source):
        errors = []
        lines = source.rstrip("\n").split("\n")
        for number, line in enumerate(lines, 1):
            m = ASSERTED.match(line)
            if m:
                expression, expected, label = m.groups()
                if (who, expression) in self.broken:
                    errors.append(self.error(who, number, f"'{expression}' was not declared"))
                elif str(self.values.get((library.label, who, expression), self.value(who, expression))) \
                        != expected.removesuffix("LL"):
                    errors.append(self.error(who, number, f'static assertion failed with "{label}"'))
            elif sv.CANARY in line and who not in self.silent:
                errors.append(self.error(who, number, f'static assertion failed with "{sv.CANARY}"'))
        if who in self.stray:
            errors.append('"/usr/include/x", line 3: error #20: identifier "q" is undefined')
        return 1, "\n".join(errors)


class RecordingReaders(FakeReaders):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.sources = []

    def execute(self, library, who, level, source):
        self.sources.append(source)
        return super().execute(library, who, level, source)

    def check(self, library, who, source):
        self.sources.append(source)
        return super().check(library, who, source)


def run(text, readers=None, libraries=None, env=None, match=""):
    with mock.patch.object(sv, "Readers", return_value=readers or FakeReaders()):
        report, judged = sv.check(ENV if env is None else env, rows(text), "", match, 2,
                                  [library()] if libraries is None else libraries)
    return report, judged


class ParseTests(unittest.TestCase):
    def test_the_kinds_and_their_expressions(self):
        values = rows("// a comment\n\nsizeof std::string\nalignof std::pair<int, char>\nsame std::streamoff , long\n"
                      "signed std::ios_base::openmode\nvalue std::string::npos\n")
        self.assertEqual([v.expression() for v in values],
                         ["sizeof(std::string)", "alignof(std::pair<int, char>)", "std::is_same_v<std::streamoff, long>",
                          "cerastes_values_signed<std::ios_base::openmode>()", "std::string::npos"])

    def test_a_condition_names_libraries_and_versions(self):
        value = rows("libstdc++>=16,libc++<22 sizeof X\n")[0]
        for family, major, applies in (("libstdc++", 16, True), ("libstdc++", 15, False), ("libc++", 21, True),
                                       ("libc++", 22, False)):
            self.assertEqual(value.applies(family, major), applies, (family, major))
        self.assertTrue(rows("sizeof X\n")[0].applies("libc++", 1))
        self.assertFalse(rows("libc++ sizeof X\n")[0].applies("libstdc++", 21))

    def test_a_row_listed_plain_and_marked_is_one_marked_row(self):
        values = rows("sizeof X\nsizeof X\nvalue 1\nknown edg-0043 value 1\n")
        self.assertEqual([(v.name(), v.mark) for v in values], [("sizeof X", ""), ("value 1", "known")])

    def test_a_mark_holds_in_the_libraries_of_its_own_condition(self):
        value, = rows("value 1\nknown edg-0043 libc++ value 1\n")
        self.assertTrue(value.applies("libstdc++", 16))
        self.assertEqual((value.mark_in("libc++", 21), value.mark_in("libstdc++", 16)), ("known", ""))
        with self.assertRaises(rt.UsageError):
            rows("known edg-0043 libc++ value 1\nknown edg-0043 libstdc++ value 1\n")

    def test_a_group_is_a_unit_with_its_own_includes_and_declarations(self):
        values = rows("include string\nsizeof A\ngroup\ninclude string\ndecl struct D;\nsizeof B\nsizeof A\n")
        self.assertEqual([(v.name(), v.group) for v in values],
                         [("include string", 0), ("sizeof A", 0), ("include string", 1), ("decl struct D;", 1),
                          ("sizeof B", 1)])
        units = [([values[i].name() for i in every], [values[i].name() for i in part])
                 for every, part in sv.units_of(values, list(range(len(values))))]
        self.assertEqual(units, [(["include string", "sizeof A"], ["sizeof A"]),
                                 (["include string", "decl struct D;", "sizeof B"], ["sizeof B"])])
        value, = [v for v in rows("group\nvalue 1\nknown edg-0043 value 1\n")]
        self.assertEqual((value.group, value.mark), (1, "known"))

    def test_a_declaration_reaches_its_group_alone(self):
        report, judged = run("decl int first;\nsizeof A\ngroup\ndecl int second;\nsizeof B\n",
                             readers := RecordingReaders())
        self.assertEqual(report.red, [])
        self.assertEqual(judged[0][1][FE], 2)
        for source in readers.sources:
            self.assertEqual("first" in source, "second" not in source, source)
            self.assertIn("first" if "sizeof(A)" in source else "second", source)

    def test_differ_takes_a_test_whose_refused_line_holds_the_row(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "tests" / "negative").mkdir(parents=True)
            head = "// expect: rejected cerastes-unsupported_expression @ L3\n// mode: c++20; platform: linux\n"
            refusing = head + "int f() { return (int)sizeof(std::thing<int*, char >); }\n"
            (root / "tests" / "negative" / "t.cpp").write_text(refusing)
            (root / "tests" / "t.cpp").write_text(refusing)
            (root / "tests" / "negative" / "elsewhere.cpp").write_text(head + "int f() { return 0; }\n"
                                                                       "int g() { return (int)sizeof(std::thing); }\n")
            (root / "tests" / "negative" / "accepted.cpp").write_text(
                "// expect: error postcondition @ L3\n// mode: c++20; platform: linux\n"
                "int f() { return (int)sizeof(std::thing); }\n")
            (root / "tests" / "negative" / "none.txt").write_text("return (int)sizeof(std::thing);\n")
            parse = lambda line: sv.parse_rows(line, root=root)
            self.assertEqual(parse("differ tests/negative/t.cpp sizeof std::thing<int*, char>")[0].mark, "differ")
            for line in ("differ tests/t.cpp sizeof std::thing<int*, char>",
                         "differ tests/negative/none.cpp sizeof std::thing",
                         "differ tests/negative/t.cpp sizeof std::other",
                         "differ tests/negative/t.cpp sizeof std::thing<int*, long>",
                         "differ tests/negative/elsewhere.cpp sizeof std::thing",
                         "differ tests/negative/accepted.cpp sizeof std::thing",
                         "differ tests/negative/none.txt sizeof std::thing"):
                with self.subTest(line=line), self.assertRaises(rt.UsageError):
                    parse(line)

    def test_what_is_no_row_is_refused(self):
        for text in ("size X", "sizeof", "libstdc++>>1 sizeof X", "libstdc++16 sizeof X", "same A, B",
                     "known edg-0043 sizeof X", "known edg-9999 value 1", "known 43 value 1", "known edg-0043",
                     "known edg-0043 include string"):
            with self.subTest(text=text), self.assertRaises(rt.UsageError):
                rows(text + "\n")

    def test_the_list_as_written_parses_and_asks_for_something(self):
        values = sv.parse_rows(sv.ROWS_FILE.read_text(), str(sv.ROWS_FILE))
        kinds = {v.kind for v in values}
        self.assertTrue({"include", "sizeof", "alignof", "value", "same"} <= kinds, kinds)


class DiagnosticsTests(unittest.TestCase):
    def test_an_error_in_the_unit_names_its_line(self):
        out = ('"t.cpp", line 4: error #1574: static assertion failed with "R1"\n'
               't.cpp:5:34: error: static assertion failed: R2\n'
               '"t.cpp", line 6: note #3453-D: the final comparison was 1 == 2\n')
        self.assertEqual([line for line, _ in sv.diagnostics(out)], [4, 5])

    def test_an_error_in_a_header_is_the_row_that_asked(self):
        clang = ("/usr/include/c++/16/x:9:3: error: no type named 'T'\n"
                 "t.cpp:7:18: note: in instantiation of template class 'X' requested here\n")
        edg = ('"/usr/include/c++/16/x", line 9: error #20: no member\n'
               '          detected during instantiation of class "X" at line 7 of "t.cpp"\n')
        gcc = ("In file included from t.cpp:1:\n"
               "t.cpp:7:18:   required from here\n"
               "/usr/include/c++/16/x:9:3: error: no type named 'T'\n")
        for who, out in (("clang", clang), ("edg", edg), ("gcc", gcc)):
            with self.subTest(who=who):
                self.assertEqual([line for line, _ in sv.diagnostics(out)], [7])

    def test_an_error_that_names_no_row_stays_an_error(self):
        for out in ('Command-line error: invalid option', "g++: internal compiler error: Segmentation fault",
                    '"/usr/include/x", line 3: error #20: identifier "q" is undefined'):
            with self.subTest(out=out):
                self.assertEqual([line for line, _ in sv.diagnostics(out)], [None])


class RedTests(unittest.TestCase):
    """Each red case, and the green run beside it."""

    TEXT = "sizeof A\nvalue B\n"

    def red(self, report):
        return "\n".join(report.red)

    def test_the_green_run_judges_every_row_with_every_reader(self):
        report, judged = run(self.TEXT, libraries=[library(), library("libc++-21", gxx="", default=False)])
        self.assertEqual(report.red, [])
        self.assertEqual([(l.label, by) for l, by in judged],
                         [("libstdc++-16", {"g++": 2, "clang": 2, FE: 2}), ("libc++-21", {"clang": 2, FE: 2})])

    def test_a_library_that_the_list_asks_nothing_of_is_red(self):
        for text in ("", "include string\n", "libc++ sizeof A\n"):
            with self.subTest(text=text):
                report, _ = run(text)
                self.assertRegex(self.red(report), r"libstdc\+\+-16: the list asks nothing")

    def test_a_value_that_the_front_end_has_otherwise_is_red(self):
        report, _ = run(self.TEXT, FakeReaders({(FE, "sizeof(A)"): 2}))
        self.assertEqual(len(report.red), 1, report.red)
        self.assertRegex(self.red(report), r"sizeof A: the value is 1; .*front end fails it")

    def test_compilers_that_print_differently_are_red_also_between_the_levels(self):
        for values in ({("clang", "B"): 2}, {("g++ -O2", "B"): 2}):
            with self.subTest(values=values):
                report, _ = run(self.TEXT, FakeReaders(values))
                self.assertEqual(len(report.red), 1, report.red)
                self.assertRegex(self.red(report), r"value B: the compilers differ: ")

    def test_a_compiler_whose_assertion_differs_from_its_print_is_red(self):
        readers = FakeReaders()
        original = readers.value
        readers.value = lambda who, e, level="": 2 if who == "clang" and not level and e == "B" else original(who, e, level)
        report, _ = run(self.TEXT, readers)
        self.assertRegex(self.red(report), r"value B: the value is 1; .*clang fails it")

    def test_a_row_that_no_reader_holds_is_red(self):
        readers = FakeReaders()
        original = readers.value
        readers.value = lambda who, e, level="": 2 if not level and e == "B" else original(who, e, level)
        report, _ = run(self.TEXT, readers)
        self.assertEqual(len(report.red), 1, report.red)
        self.assertRegex(self.red(report), r"value B: no reader's assertion holds")

    def test_a_row_that_does_not_compile_is_red_and_the_others_are_judged(self):
        for who in (FE, "clang", "g++"):
            with self.subTest(who=who):
                report, judged = run(self.TEXT, FakeReaders(broken={(who, "B")}))
                self.assertEqual(len(report.red), 1, report.red)
                self.assertRegex(self.red(report), rf"value B: does not compile for {re.escape(who)}.*was not declared")
                self.assertEqual(judged[0][1][FE], 1)

    def test_a_reader_that_stops_early_judges_nothing_and_is_red(self):
        report, judged = run(self.TEXT, FakeReaders(silent={FE}))
        self.assertRegex(self.red(report), r"front end: status 1, and the last assertion was not reached")
        self.assertRegex(self.red(report), r"front end judged no row")
        self.assertEqual(judged[0][1][FE], 0)

    def test_an_error_that_names_no_row_is_red(self):
        report, _ = run(self.TEXT, FakeReaders(stray={"clang"}))
        self.assertRegex(self.red(report), r'clang: /usr/include/x: .*identifier "q" is undefined')

    def test_a_known_row_is_green_while_it_differs_and_red_when_it_agrees_again(self):
        report, _ = run("known edg-0043 value B\n", FakeReaders({(FE, "B"): 2}))
        self.assertEqual((report.red, report.known), ([], 1))
        report, _ = run("known edg-0043 value B\n")
        self.assertEqual(len(report.red), 1, report.red)
        self.assertRegex(self.red(report), r"agrees again: remove `known edg-0043`")

    def test_a_known_row_does_not_excuse_a_compiler(self):
        readers = FakeReaders({(FE, "B"): 3})
        original = readers.value
        readers.value = lambda who, e, level="": 2 if who == "clang" and not level else original(who, e, level)
        report, _ = run("known edg-0043 value B\n", readers)
        self.assertRegex(self.red(report), r"known edg-0043, but a compiler's assertion of 1 fails")
        self.assertEqual(report.known, 0)

    TEST = "tests/scalar/negative/reject_library_datasizeof.cpp"

    def test_a_mark_of_one_library_leaves_the_others_judged(self):
        libraries = [library(), library("libc++-21", gxx="", default=False)]
        text = "value B\nknown edg-0043 libc++ value B\n"
        report, _ = run(text, FakeReaders({("libc++-21", FE, "B"): 2}), libraries)
        self.assertEqual((report.red, report.known), ([], 1))
        report, _ = run(text, FakeReaders({(FE, "B"): 2}), libraries)
        self.assertRegex(self.red(report), r"libstdc\+\+-16: value B: the value is 1; .*front end fails it")

    def test_a_differ_row_is_green_while_the_compilers_differ_and_red_when_they_agree(self):
        text = f"differ {self.TEST} sizeof std::string\n"
        report, _ = run(text, FakeReaders({("clang", "sizeof(std::string)"): 2}))
        self.assertEqual((report.red, report.known), ([], 1))
        report, _ = run(text)
        self.assertRegex(self.red(report), rf"the compilers agree again: remove `differ {re.escape(self.TEST)}`")

    def test_a_row_that_one_compiler_alone_compiles_is_excused_by_differ_alone(self):
        text = f"differ {self.TEST} sizeof std::string\n"
        for who in ("clang", "g++"):
            with self.subTest(who=who):
                readers = FakeReaders(broken={(who, "sizeof(std::string)")})
                report, _ = run(text + "value B\n", readers)
                self.assertEqual((report.red, report.known), ([], 1))
                report, _ = run("sizeof std::string\n", readers)
                self.assertRegex(self.red(report), r"sizeof std::string: does not compile for ")
        # neither compiles it: a row that asks nothing
        report, _ = run(text, FakeReaders(broken={(w, "sizeof(std::string)") for w in ("clang", "g++")}))
        self.assertRegex(self.red(report), r"does not compile for ")

    def test_libcxx_is_vouched_by_clang_alone_and_its_rows_are_never_excused(self):
        libcxx = [library("libc++-21", gxx="", default=False)]
        text = f"differ {self.TEST} sizeof std::string\n"
        report, _ = run(text, FakeReaders(broken={("clang", "sizeof(std::string)")}), libcxx)
        self.assertRegex(self.red(report), r"does not compile for clang")
        report, _ = run(text, FakeReaders({(FE, "sizeof(std::string)"): 2}), libcxx)
        self.assertRegex(self.red(report), r"front end fails it")

    def test_a_missing_gxx_is_said_by_name_and_red_for_the_default_library(self):
        report, _ = run(self.TEXT, libraries=[library(gxx="")])
        self.assertRegex(self.red(report), r"libstdc\+\+-16: no g\+\+ of major 16")
        report, _ = run(self.TEXT, libraries=[library("libstdc++-15", gxx="", default=False)])
        self.assertEqual(report.red, [])
        self.assertRegex("\n".join(report.notes), r"libstdc\+\+-15: no g\+\+ of major 15")

    def test_no_clang_is_no_pass(self):
        for env in ({}, {"CERASTES_CLANG_CXX": "/no/such/clang++"}):
            with self.subTest(env=env), self.assertRaises(rt.UsageError):
                run(self.TEXT, env=env)

    def test_the_least_long_long_is_a_literal(self):
        self.assertEqual(sv.literal(-2**63), "(-9223372036854775807LL - 1)")
        self.assertEqual(sv.literal(-1), "-1LL")


class CommandTests(unittest.TestCase):
    """Every reader reads C++20, the front end by the driver's own command line for the library."""

    def test_the_commands(self):
        seen = []

        def fake(cmd, env, timeout, cwd=None, text=None):
            seen.append(list(cmd))
            return mock.Mock(returncode=0, stdout="--c++20\n-D__CERASTES__=1\n--sys_include=/a\n", stderr="")

        env = {"CERASTES_VERIFY": "cerastes", "CERASTES_CLANG_CXX": "clang++", "CERASTES_FE": "fe"}
        with mock.patch.object(rt, "run_in_group", fake):
            front = sv.sm.front_words(env, "c++20", "libc++")
        self.assertEqual(seen, [["cerastes", "--cerastes_print_edg_command", "c++20", "--stdlib=libc++"]])
        readers = sv.Readers(env, Path("."))
        lib = sv.Library("libc++-21", "libc++", 21, front, ("-stdlib=libc++",), "g++-16", False)
        self.assertEqual(readers.command(lib, FE), ["fe", "--c++20", "--sys_include=/a", "--error_limit=1000000"])
        for who, compiler, words in (("clang", "clang++", ["-stdlib=libc++"]), ("g++", "g++-16", [])):
            command = readers.command(lib, who)
            self.assertEqual((command[0], command[1]), (compiler, "-std=c++20"), who)
            self.assertEqual(command[4:], words, who)


class MainTests(unittest.TestCase):
    def main(self, readers, text="sizeof A\n"):
        with tempfile.TemporaryDirectory() as tmp:
            path = Path(tmp) / "rows.txt"
            path.write_text(text)
            out = io.StringIO()
            with mock.patch.object(rt, "load_env", return_value=dict(ENV)), mock.patch.object(rt, "require"), \
                    mock.patch.object(sv, "make_libraries", return_value=[library()]), \
                    mock.patch.object(sv, "Readers", return_value=readers), \
                    contextlib.redirect_stdout(out), contextlib.redirect_stderr(out):
                status = sv.main(["-j", "1", "--rows-file", str(path)])
        return status, out.getvalue()

    def test_the_exit_status_and_the_counts(self):
        status, out = self.main(FakeReaders())
        self.assertEqual(status, 0, out)
        self.assertIn("rows judged: libstdc++-16: g++ 1, clang 1, front end 1; 0 red", out)
        status, out = self.main(FakeReaders({(FE, "sizeof(A)"): 2}))
        self.assertEqual(status, 1, out)
        status, out = self.main(FakeReaders(), "nonsense A\n")
        self.assertEqual(status, 2, out)
        self.assertIn("did not run", out)

    def test_a_missing_front_end_is_no_pass(self):
        with mock.patch.object(rt, "load_env", return_value={}), contextlib.redirect_stderr(io.StringIO()):
            self.assertEqual(sv.main([]), 2)


class RealReadersTests(unittest.TestCase):
    """The real front end and compilers over a short list, over the default libstdc++ and libc++."""

    GOOD = ("include string\ninclude type_traits\n"
            "decl inline constexpr wchar_t w_hi[] = {L'\\x80000000', 0};\n"
            "decl inline constexpr wchar_t w_lo[] = {L'a', 0};\n"
            "sizeof std::string\nalignof std::string\nsigned std::string::difference_type\n"
            "same std::string::size_type , std::size_t\nvalue std::string::npos\n")
    BUG_0043 = "libc++ value std::char_traits<wchar_t>::compare(w_hi, w_lo, 1)\n"

    @classmethod
    def setUpClass(cls):
        try:
            cls.env = rt.load_env()
            rt.require(cls.env, "CERASTES_VERIFY", "CERASTES_FE", "CERASTES_CLANG_CXX", "CERASTES_CXX_LIBRARIES")
        except (rt.UsageError, OSError) as err:
            if os.environ.get("CERASTES_REQUIRE_E2E") == "1":
                raise
            raise unittest.SkipTest(str(err))

    def run_check(self, text):
        # one row of the table of each family: libstdc++ as `--stdlib=libstdc++` reads it, and libc++ where it is installed
        libraries = sv.make_libraries(self.env)
        chosen = [l for i, l in enumerate(libraries) if l.family not in {m.family for m in libraries[:i]}]
        return sv.check(self.env, rows(text), "", "", 4, chosen)

    def test_a_true_list_is_green_and_every_reader_judges_every_row(self):
        report, judged = self.run_check(self.GOOD)
        self.assertEqual(report.red, [])
        for library_, by in judged:
            self.assertEqual(by, {who: 5 for who in (*library_.compilers(), FE)}, library_.label)

    def test_each_cause_is_red_for_its_own_reason(self):
        libraries = sv.make_libraries(self.env)
        cases = [("value std::no_such_thing\n", r"value std::no_such_thing: does not compile"),
                 ("known edg-0043 value 1 + 1\n", r"value 1 \+ 1: the front end agrees again")]
        if any(l.gxx for l in libraries):
            cases.append(("value __GNUC__\n", r"value __GNUC__: the compilers differ"))
        if any(l.family == "libc++" for l in libraries):
            cases.append((self.BUG_0043, r"libc\+\+-\d+: .*compare\(w_hi, w_lo, 1\): the value is -1; .*front end fails it"))
        for row_, expected in cases:
            with self.subTest(row=row_):
                report, _ = self.run_check(self.GOOD + row_)
                self.assertRegex("\n".join(report.red), expected)

    def test_the_known_mark_of_bug_0043_is_what_makes_it_green(self):
        if not any(l.family == "libc++" for l in sv.make_libraries(self.env)):
            self.skipTest("no libc++ here")
        report, _ = self.run_check(self.GOOD + "known edg-0043 " + self.BUG_0043)
        self.assertEqual(report.red, [])
        self.assertEqual(report.known, 1)


if __name__ == "__main__":
    unittest.main()
