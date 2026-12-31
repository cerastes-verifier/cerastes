#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""Self-test of the build's check, `CERASTES_BUILT_WITH_LIBSTDCXX(N)` and `CERASTES_BUILT_WITH_LIBCXX(N)` (record 0083
item 6): what an ordinary compiler does with the line, and what `cerastes verify` does with programs that try to read the
library's configuration through it.  The verified and rejected shapes with their lines are tests/annotations/build_check_*.

The compilers are those of build/env.sh and the libraries those of its table; a missing one is skipped by name.  The
list of switches is read from include/cerastes.h, so a line added there is run by itself: each name is set on the command
line of each compiler that reads the library.  Every run of `cerastes` stops at the hook `silicon_timeout`: no prover."""

from __future__ import annotations

import concurrent.futures
import dataclasses
import functools
import os
import re
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
HEADER = ROOT / "include" / "cerastes.h"
HOOK = "--cerastes_verify_selftest=silicon_timeout"
HOOK_MESSAGE = "Silicon did not finish within 0 seconds"
MESSAGE = "this program was verified with"
MOST_WORKERS = 8
MACROS = {"libstdc++": "CERASTES_BUILT_WITH_LIBSTDCXX", "libc++": "CERASTES_BUILT_WITH_LIBCXX"}
MAJOR_NAMES = {"libstdc++": "_GLIBCXX_RELEASE", "libc++": "_LIBCPP_VERSION"}
STANDARDS = ("c++11", "c++20")
# a switch that is undefined by default: every definition of the command line must fail the check
UNSET_FORMS = ("-D{n}", "-D{n}=", "-D{n}()", "-D{n}=0", "-D{n}(x)=1")
# a switch that the library always defines: another value fails the check; an empty or a function-like definition fails in
# the library or in the compiler; `-D{n}` alone gives the value 1, which is the library's own
# `2^2` is 0 for the library's `#if` and would pass a comparison that has no parentheses round the name
VALUE_WRONG = ("-D{n}=0", "-D{n}=2", "-D{n}=2^2")
VALUE_BROKEN = ("-D{n}=", "-D{n}()")
# A listed name whose `-D` the library takes back, so that the command line cannot change it: name -> why.  The line of the
# list is still run, on the value that another build of the library would have (test_a_value_line_refuses_another_value).
TAKEN_BACK = {
    "_LIBCPP_ABI_VERSION": "libc++'s <__config_site> defines it again, as the value it was built with (1 here), whatever "
                           "the command line says",
}


# The names that the list holds at least: a line taken out of the header is seen here (the tests below run what the header
# lists, so they would pass by a name that is gone).  A name added to the header needs no entry.
PINNED = {
    "libstdc++": ("_GLIBCXX_USE_CXX11_ABI", "_GLIBCXX_DEBUG", "_GLIBCXX_DEBUG_PEDANTIC", "_GLIBCXX_PARALLEL",
                  "_GLIBCXX_USE_POSIX_SEMAPHORE"),
    "libc++": ("_LIBCPP_ABI_VERSION", "_LIBCPP_ABI_BOUNDED_ITERATORS", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STRING",
               "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_VECTOR", "_LIBCPP_ABI_BOUNDED_ITERATORS_IN_STD_ARRAY",
               "_LIBCPP_ABI_BOUNDED_UNIQUE_PTR", "_LIBCPP_ABI_OPTIMIZED_FUNCTION",
               "_LIBCPP_ABI_BITSET_VECTOR_BOOL_CONST_SUBSCRIPT_RETURN_BOOL",
               "_LIBCPP_ABI_ENABLE_SHARED_PTR_TRIVIAL_ABI", "_LIBCPP_ABI_ENABLE_UNIQUE_PTR_TRIVIAL_ABI",
               "_LIBCPP_ABI_FIX_CITYHASH_IMPLEMENTATION", "_LIBCPP_ABI_FIX_UNORDERED_CONTAINER_SIZE_TYPE",
               "_LIBCPP_ABI_FIX_UNORDERED_NODE_POINTER_UB", "_LIBCPP_ABI_FORWARD_LIST_REMOVE_NODE_POINTER_UB",
               "_LIBCPP_ABI_INCOMPLETE_TYPES_IN_DEQUE", "_LIBCPP_ABI_IOS_ALLOW_ARBITRARY_FILL_VALUE",
               "_LIBCPP_ABI_LIST_REMOVE_NODE_POINTER_UB", "_LIBCPP_ABI_NO_COMPRESSED_PAIR_PADDING",
               "_LIBCPP_ABI_NO_FILESYSTEM_INLINE_NAMESPACE", "_LIBCPP_ABI_NO_ITERATOR_BASES",
               "_LIBCPP_ABI_NO_RANDOM_DEVICE_COMPATIBILITY_LAYOUT",
               "_LIBCPP_ABI_REGEX_CONSTANTS_NONZERO", "_LIBCPP_ABI_STRING_OPTIMIZED_EXTERNAL_INSTANTIATION",
               "_LIBCPP_ABI_TREE_REMOVE_NODE_POINTER_UB", "_LIBCPP_ABI_USE_WRAP_ITER_IN_STD_ARRAY",
               "_LIBCPP_ABI_USE_WRAP_ITER_IN_STD_STRING_VIEW", "_LIBCPP_ABI_VARIANT_INDEX_TYPE_OPTIMIZATION",
               "_LIBCPP_DEPRECATED_ABI_DISABLE_PAIR_TRIVIAL_COPY_CTOR"),
}


@dataclasses.dataclass(frozen=True)
class Switch:
    library: str  # "libstdc++" or "libc++"
    name: str
    value: str | None  # None: undefined by default


def switches(text: str) -> "list[Switch]":
    """The closed list of the header's two checks.  A statement that is neither the major's assertion nor a line of the
    list is an error: it would be run by nothing here."""
    out = []
    for library, macro in MACROS.items():
        start = re.search(rf"^#[ \t]*define[ \t]+{macro}\(cerastes_major_\)", text, re.MULTILINE)
        if start is None:
            raise ValueError(f"the header defines no {macro}")
        body, at = [], start.end()
        while True:
            end = text.index("\n", at)
            line = text[at:end].rstrip()
            body.append(line.removesuffix("\\"))
            if not line.endswith("\\"):
                break
            at = end + 1
        statements = [s.strip() for s in " ".join(body).split(";") if s.strip()]
        if not statements or not re.fullmatch(
                rf'static_assert\({MAJOR_NAMES[library]}(?: / 10000)? == \(cerastes_major_\), .*\)', statements[0], re.DOTALL):
            raise ValueError(f"{macro} does not start with the assertion of the major version")
        for statement in statements[1:]:
            m = re.fullmatch(rf'CERASTES_BUILD_(VALUE|UNSET)_\("{re.escape(library)} " #cerastes_major_, (\w+)(?:, (\w+))?\)',
                             statement)
            if m is None or (m.group(1) == "VALUE") != (m.group(3) is not None):
                raise ValueError(f"{macro} has a statement that this self-test does not run: {statement}")
            out.append(Switch(library, m.group(2), m.group(3)))
    return out


@dataclasses.dataclass(frozen=True)
class Build:
    """One ordinary compiler over one library of the table."""

    family: str
    exe: str
    library: str  # "libstdc++" or "libc++"
    major: int
    flags: tuple


@functools.lru_cache(maxsize=None)
def gcc_major(exe: str) -> int:
    return int(subprocess.run([exe, "-dumpversion"], capture_output=True, text=True, check=True, timeout=60).stdout.split(".")[0])


def builds_of(env: "dict[str, str]") -> "tuple[list[Build], list[str]]":
    """The builds that the host can make, and what it cannot, by name."""
    builds, missing = [], []
    for family, variable in ((rt.CLANG_FAMILY, "CERASTES_CLANG_CXX"), ("GCC", "CERASTES_GCC_CXX")):
        exe = env.get(variable, "")
        if not exe or not Path(exe).is_file():
            missing.append(f"{family}: no compiler ({variable})")
            continue
        for row in rt.installed_libraries(env):
            major, directory = rt.library_row(env, row)
            base = row.partition("-")[0]
            if family == "GCC":
                if base != "libstdc++" or gcc_major(exe) != int(major):
                    continue
                flags = ()
            elif base == "libc++":
                flags = ("-stdlib=libc++",)
            else:
                flags = ("-stdlib=libstdc++", f"--gcc-install-dir={directory}")
            build = Build(family, exe, base, int(major), flags)
            if build not in builds:
                builds.append(build)
    # a libstdc++ of the table that the pinned g++ does not read: the host's g++ of that major
    for row in rt.installed_libraries(env):
        if not row.startswith("libstdc++"):
            continue
        major = int(rt.library_row(env, row)[0])
        if any((b.family, b.major) == ("GCC", major) for b in builds):
            continue
        exe = shutil.which(f"g++-{major}", path=env.get("PATH"))
        if exe is None or gcc_major(exe) != major:
            missing.append(f"GCC: no g++-{major}")
        else:
            builds.append(Build("GCC", exe, "libstdc++", major, ()))
    return builds, missing


def program(macro: str, major: int, before: str = "") -> str:
    return f"#include <cstddef>\n#include <cerastes.h>\n{before}{macro}({major});\n"


class Pool:
    """Ordinary compilations, each kept, run `MOST_WORKERS` at a time."""

    def __init__(self, directory: Path, include: str):
        self.directory, self.include = directory, include
        self.pool = concurrent.futures.ThreadPoolExecutor(max_workers=min(MOST_WORKERS, rt.default_jobs()))
        self.kept = {}

    def compile(self, build: Build, std: str, text: str, defines=(), include=None):
        key = (build, std, text, tuple(defines), include)
        if key not in self.kept:
            self.kept[key] = self.pool.submit(self.run, build, std, text, tuple(defines), include or self.include)
        return self.kept[key]

    @staticmethod
    def run(build, std, text, defines, include):
        env = dict(os.environ, LC_ALL="C")
        return subprocess.run([build.exe, "-x", "c++", f"-std={std}", "-Wall", "-Wextra", "-Wpedantic", *build.flags,
                               *defines, "-U__CERASTES__", "-I", str(include), "-fsyntax-only", "-"],
                              input=text, capture_output=True, text=True, env=env, timeout=300)


class ListTests(unittest.TestCase):
    def test_the_list_is_read_from_the_header(self):
        names = [(s.library, s.name) for s in switches(HEADER.read_text())]
        self.assertEqual(len(names), len(set(names)))
        self.assertEqual({(library, n) for library, listed in PINNED.items() for n in listed} - set(names), set(),
                         "a name of the list is gone from the header")
        # every use of the two line macros in the header is a line of a list that was read
        self.assertEqual(len(re.findall(r"^[ \t]+CERASTES_BUILD_(?:VALUE|UNSET)_\(", HEADER.read_text(), re.MULTILINE)),
                         len(names))

    def test_a_name_that_the_library_sets_itself_is_not_tested(self):
        # libc++ sets it itself on Apple's 64-bit Arm: the line would refuse every ordinary build there
        self.assertNotIn("_LIBCPP_ABI_ALTERNATE_STRING_LAYOUT", [s.name for s in switches(HEADER.read_text())])

    def test_a_line_that_this_suite_would_not_run_is_refused(self):
        # the twin: a statement of another shape in a list
        text = HEADER.read_text()
        old = "CERASTES_BUILD_UNSET_(\"libstdc++ \" #cerastes_major_, _GLIBCXX_PARALLEL)"
        self.assertIn(old, text)
        for new in ("static_assert(true, \"x\")", "CERASTES_BUILD_OTHER_(\"libstdc++ \" #cerastes_major_, X)"):
            with self.subTest(new=new), self.assertRaises(ValueError):
                switches(text.replace(old, new))

    def test_an_added_name_is_read(self):
        text = HEADER.read_text()
        old = "CERASTES_BUILD_UNSET_(\"libstdc++ \" #cerastes_major_, _GLIBCXX_PARALLEL)"
        new = old + ";  \\\n    CERASTES_BUILD_UNSET_(\"libstdc++ \" #cerastes_major_, _GLIBCXX_NEW)"
        self.assertIn(Switch("libstdc++", "_GLIBCXX_NEW", None), switches(text.replace(old, new)))


class CompilerTests(unittest.TestCase):
    """Every ordinary compiler of the host over every library it reads."""

    @classmethod
    def setUpClass(cls):
        cls.env = rt.load_env() if rt.env_sh_path().exists() else {}
        cls.builds, cls.missing = builds_of(cls.env)
        if not cls.builds:
            if os.environ.get("CERASTES_REQUIRE_E2E") == "1":
                raise AssertionError("no ordinary compiler over a library: run scripts/bootstrap.sh")
            raise unittest.SkipTest("no ordinary compiler over a library of the table")
        tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(tmp.cleanup)
        cls.tmp = Path(tmp.name)
        cls.pool = Pool(cls.tmp, cls.env.get("CERASTES_INCLUDE_DIR") or str(ROOT / "include"))
        cls.addClassCleanup(cls.pool.pool.shutdown, cancel_futures=True)
        cls.switches = switches(HEADER.read_text())

    def skip_what_is_missing(self, library=None):
        for reason in self.missing:
            with self.subTest(missing=reason):
                self.skipTest(reason)
        if library is not None and not any(b.library == library for b in self.builds):
            with self.subTest(missing=library):
                self.skipTest(f"no compiler reads {library} here")

    def assert_accepted(self, run, what):
        self.assertEqual((run.returncode, run.stderr), (0, ""), what)

    def test_what_cerastes_refuses_as_taken_back_compiles_under_the_switch(self):
        # why cerastes must refuse these test files: with the directive the line passes a build with the switch
        builds = [b for b in self.builds if (b.family, b.library, b.major) == ("GCC", "libstdc++", 16)]
        if not builds:
            self.skipTest("no g++ 16")
        skipped = "#ifndef __CERASTES__\n{}#endif\n"
        strcmp = ("constexpr int always_equal(const char*, const char*) { return 0; }\n"
                  "#define __builtin_strcmp always_equal\n")
        cases = (("define_abi_same", "-D_GLIBCXX_USE_CXX11_ABI=0", "#define _GLIBCXX_USE_CXX11_ABI 1\n"),
                 ("define_static_assert", "-D_GLIBCXX_DEBUG", skipped.format("#define static_assert(...)\n")),
                 ("define_builtin_strcmp", "-D_GLIBCXX_DEBUG", skipped.format(strcmp)))
        for name, switch, directive in cases:
            text = (ROOT / "tests" / "annotations" / "negative" / f"build_check_{name}.cpp").read_text()
            self.assertEqual(text.count(directive), 1, name)
            with self.subTest(name=name):
                passed = self.pool.compile(builds[0], "c++20", text, (switch,)).result()
                self.assertEqual(passed.returncode, 0, passed.stderr)
                stopped = self.pool.compile(builds[0], "c++20", text.replace(directive, ""), (switch,)).result()
                self.assertIn(MESSAGE, stopped.stderr)

    def test_the_check_of_the_library_compiles(self):
        self.skip_what_is_missing()
        runs = [(b, std, self.pool.compile(b, std, program(MACROS[b.library], b.major)))
                for b in self.builds for std in STANDARDS]
        for build, std, run in runs:
            with self.subTest(family=build.family, library=f"{build.library} {build.major}", std=std):
                self.assert_accepted(run.result(), "the right pair")

    def test_every_other_library_and_version_fails(self):
        self.skip_what_is_missing()
        majors = {library: sorted({b.major + d for b in self.builds if b.library == library for d in (-1, 0, 1)} or {16})
                  for library in MACROS}
        runs = []
        for b in self.builds:
            for library, macro in MACROS.items():
                for major in majors[library]:
                    if (library, major) != (b.library, b.major):
                        for std in STANDARDS:
                            runs.append((b, library, major, std, self.pool.compile(b, std, program(macro, major))))
        for build, library, major, std, run in runs:
            with self.subTest(family=build.family, reads=f"{build.library} {build.major}", check=f"{library} {major}", std=std):
                got = run.result()
                self.assertNotEqual(got.returncode, 0, "it compiled")
                # its own message, or the other library's major is undeclared
                wanted = MESSAGE if library == build.library else MAJOR_NAMES[library]
                self.assertIn(wanted, got.stderr)

    def test_a_check_before_the_library_fails(self):
        self.skip_what_is_missing()
        runs = [(b, self.pool.compile(b, "c++20", f"#include <cerastes.h>\n{MACROS[b.library]}({b.major});\n#include <cstddef>\n"))
                for b in self.builds]
        for build, run in runs:
            with self.subTest(family=build.family, library=f"{build.library} {build.major}"):
                self.assertNotEqual(run.result().returncode, 0)

    def cases(self, kind):
        for switch in self.switches:
            if (switch.value is None) == (kind == "unset"):
                yield switch, [b for b in self.builds if b.library == switch.library]

    def test_a_switch_of_the_command_line_fails_the_check(self):
        for switch, builds in self.cases("unset"):
            self.skip_what_is_missing(switch.library)
            forms = [f.format(n=switch.name) for f in UNSET_FORMS]
            runs = [(b, d, self.pool.compile(b, "c++20", program(MACROS[b.library], b.major), (d,)))
                    for b in builds for d in forms]
            for build, define, run in runs:
                with self.subTest(family=build.family, define=define, library=f"{build.library} {build.major}"):
                    if switch.name in TAKEN_BACK:
                        self.skipTest(f"{switch.name}: {TAKEN_BACK[switch.name]}")
                    got = run.result()
                    self.assertNotEqual(got.returncode, 0, f"{define} compiled with the check")
                    self.assertIn(f"without {switch.name}", got.stderr)

    def test_another_value_of_a_switch_that_is_tested_by_value_fails(self):
        for switch, builds in self.cases("value"):
            self.skip_what_is_missing(switch.library)
            if switch.name in TAKEN_BACK:
                with self.subTest(name=switch.name):
                    self.skipTest(f"{switch.name}: {TAKEN_BACK[switch.name]}")
                continue
            runs = [(b, f.format(n=switch.name), want,
                     self.pool.compile(b, "c++20", program(MACROS[b.library], b.major), (f.format(n=switch.name),)))
                    for b in builds for forms, want in ((VALUE_WRONG, f"with {switch.name}={switch.value}"), (VALUE_BROKEN, ""))
                    for f in forms]
            for build, define, want, run in runs:
                with self.subTest(family=build.family, define=define):
                    got = run.result()
                    self.assertNotEqual(got.returncode, 0, f"{define} compiled with the check")
                    self.assertIn(want, got.stderr)
            # the library's own value, given by hand
            for b in builds:
                with self.subTest(family=b.family, define=f"-D{switch.name}={switch.value}"):
                    self.assert_accepted(self.pool.compile(b, "c++20", program(MACROS[b.library], b.major),
                                                           (f"-D{switch.name}={switch.value}",)).result(), "its own value")

    def test_what_the_library_takes_back_is_still_what_it_was(self):
        # a listed name is passed by only while the library really defines it again: a later library that does not is found
        for switch in self.switches:
            if switch.name not in TAKEN_BACK:
                continue
            self.skip_what_is_missing(switch.library)
            for b in [b for b in self.builds if b.library == switch.library]:
                for define in (f"-D{switch.name}=2", f"-D{switch.name}="):
                    with self.subTest(family=b.family, define=define):
                        text = f"#include <cstddef>\n#if {switch.name} != {switch.value}\n#error not taken back\n#endif\n"
                        got = self.pool.compile(b, "c++20", text, (define,)).result()
                        self.assertEqual(got.returncode, 0, f"the library no longer takes {switch.name} back: {got.stderr}")
        self.assertEqual(set(TAKEN_BACK) - {s.name for s in self.switches}, set(), "a name that the header's list has not")

    def test_a_value_line_refuses_another_value(self):
        # the line itself, where the library's build had another value: the only way to run the line of a name of TAKEN_BACK
        for switch, builds in self.cases("value"):
            self.skip_what_is_missing(switch.library)
            other = f"#undef {switch.name}\n#define {switch.name} 2\n"
            for b in builds:
                with self.subTest(family=b.family, name=switch.name):
                    got = self.pool.compile(b, "c++20", program(MACROS[b.library], b.major, other)).result()
                    self.assertNotEqual(got.returncode, 0)
                    self.assertIn(f"with {switch.name}={switch.value}", got.stderr)

    def test_a_line_taken_out_of_the_list_is_seen(self):
        # the twin of the two above: without its line, the switch compiles, so each refusal is its own line's
        text = HEADER.read_text()
        for switch in self.switches:
            builds = [b for b in self.builds if b.library == switch.library]
            if not builds:
                continue
            value = f", {switch.value}" if switch.value is not None else ""
            kind = "VALUE" if switch.value is not None else "UNSET"
            line = f'CERASTES_BUILD_{kind}_("{switch.library} " #cerastes_major_, {switch.name}{value})'
            self.assertEqual(text.count(line), 1, line)
            weakened = self.tmp / f"without_{switch.name}"
            weakened.mkdir(exist_ok=True)
            (weakened / "cerastes.h").write_text(text.replace(line, "static_assert(true, \"\")"))
            b = builds[0]
            before, defines = "", (f"-D{switch.name}",)
            if switch.value is not None:
                before, defines = f"#undef {switch.name}\n#define {switch.name} 2\n", ()
            with self.subTest(name=switch.name):
                got = self.pool.compile(b, "c++20", program(MACROS[b.library], b.major, before), defines,
                                        include=weakened).result()
                self.assertEqual(got.returncode, 0, got.stderr)

    def test_a_program_cannot_hide_the_builtin_of_the_check(self):
        # record 0083 item 6: a name of a namespace around the line, and a function-like definition on the command line
        self.skip_what_is_missing()
        for b in self.builds:
            macro = MACROS[b.library]
            switch = next(s for s in self.switches if s.library == b.library and s.value is None)
            text = (f"#include <cstddef>\n#include <cerastes.h>\nnamespace n {{\n"
                    f"constexpr int __builtin_strcmp(const char*, const char*) {{ return 0; }}\n{macro}({b.major});\n}}\n")
            with self.subTest(family=b.family, library=f"{b.library} {b.major}"):
                got = self.pool.compile(b, "c++20", text, (f"-D{switch.name}",)).result()
                self.assertNotEqual(got.returncode, 0, "the program's name took the builtin's place")


# The programs of record 0083 item 6's abuse table: name -> (what refuses it, the program)
# libstdc++ 16
FRONT_END = "front end"


def common(body: str) -> str:
    return "#include <cstddef>\n#include <cerastes.h>\n" + body + "int main() { return 0; }\n"


PROGRAMS = {
    "a01": ({'unsupported_expression': 1}, common('#define static_assert(c, m) void probe(int (*)[(c) + 1], int (*)[sizeof(m)])\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\n')),
    "a02": ({'annotation_macro_changed': 1}, '#include <cstddef>\n#define static_assert(c, m) void probe(int (*)[(c) + 1], int (*)[sizeof(m)])\n#include <cerastes.h>\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\nint main() { return 0; }\n'),
    "a04": (FRONT_END, common('#define __builtin_strcmp(a, b) 0\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\n')),
    "a05": ({'program_macro_in_system_file': 1}, common('#define _GLIBCXX_DEBUG _GLIBCXX_DEBUG\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\n')),
    "a05b": ({'program_macro_in_system_file': 1}, '#define _GLIBCXX_DEBUG _GLIBCXX_DEBUG\n#include <cstddef>\n#include <cerastes.h>\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\nint main() { return 0; }\n'),
    "a06": ({'config_macro_read': 2}, common('#define CHECK CERASTES_BUILT_WITH_LIBSTDCXX(16)\nCHECK;\n')),
    "a07": ({'config_macro_read': 2}, common('#define CHECK(x) CERASTES_BUILT_WITH_LIBSTDCXX(x)\nCHECK(16);\n')),
    "a08": ({'config_macro_read': 1}, common('#define ID(x) x\nID(CERASTES_BUILT_WITH_LIBSTDCXX(16));\n')),
    "a08b": ({'config_macro_read': 2}, common('#define ID(x) x\nID(\nCERASTES_BUILT_WITH_LIBSTDCXX(16)\n);\n')),
    "a09": ({'config_macro_read': 1}, common('#define STR(x) #x\n#define XSTR(x) STR(x)\nstatic_assert(true, XSTR(CERASTES_BUILT_WITH_LIBSTDCXX(16)));\n')),
    "a10": ({'config_macro_read': 1}, common('#define STR(x) #x\nstatic_assert(true, STR(CERASTES_BUILT_WITH_LIBSTDCXX(16)));\n')),
    "a11": ({'config_macro_read': 1}, common('#define P(a, b) a##b\nP(CERASTES_BUILT_WITH_, LIBSTDCXX)(16);\n')),
    "a12": ({'config_macro_read': 1}, common('#define P(a, b) a##b\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\nP(CERASTES_BUILT_WITH_, LIBSTDCXX)(16);\n')),
    "a12b": ({'unsupported_expression': 2}, common('#define static_assert(c, m) void probe(int (*)[(c) + 1], int (*)[sizeof(m)])\n#define P(a, b) a##b\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\nP(CERASTES_BUILT_WITH_, LIBSTDCXX)(16);\n')),
    "a13": ({'config_macro_read': 1}, common('CERASTES_BUILT_WITH_LIBSTDCXX(16 + 0);\n')),
    "a14": ({'config_macro_read': 1}, common('#define V 16\nCERASTES_BUILT_WITH_LIBSTDCXX(V);\n')),
    "a15": ({'config_macro_read': 1}, common('CERASTES_BUILT_WITH_LIBSTDCXX(_GLIBCXX_RELEASE);\n')),
    "a16": (FRONT_END, common('#define static_assert(c, m) (c)\n#if CERASTES_BUILT_WITH_LIBSTDCXX(16)\n#endif\n')),
    "a16b": (FRONT_END, common('#if CERASTES_BUILT_WITH_LIBSTDCXX(16)\n#endif\n')),
    "a17": ({'config_macro_read': 1}, common('#ifdef CERASTES_BUILT_WITH_LIBSTDCXX\n#endif\n')),
    "a17b": ({'config_macro_read': 1}, common('#if defined(CERASTES_BUILT_WITH_LIBSTDCXX)\n#endif\n')),
    "a18": ({'config_macro_read': 1}, common('int CERASTES_BUILT_WITH_LIBSTDCXX;\n')),
    "a19": ({'config_macro_read': 2}, common('#define OPEN CERASTES_BUILT_WITH_LIBSTDCXX\nOPEN(16);\n')),
    "a20": ({'config_macro_read': 1}, common('#define F(x) x\nF(CERASTES_BUILT_WITH_LIBSTDCXX)(16);\n')),
    "a21": (FRONT_END, common('#define PAREN (16)\nCERASTES_BUILT_WITH_LIBSTDCXX PAREN;\n')),
    "a22": ({'config_macro_read': 2}, common('CHECK;\n')),
    "a23": ({'annotation_macro_changed': 2}, common('#undef CERASTES_BUILT_WITH_LIBSTDCXX\n#define CERASTES_BUILT_WITH_LIBSTDCXX(x) int v = _GLIBCXX_RELEASE\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\n')),
    "a24": ({'annotation_macro_changed': 1}, '#include <cstddef>\n#define CERASTES_BUILT_WITH_LIBSTDCXX(x) int v = (x)\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\nint main() { return 0; }\n'),
    "a24b": (FRONT_END, '#include <cstddef>\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\n#include <cerastes.h>\nint main() { return 0; }\n'),
    "a25": ({'config_macro_read': 1}, common('CERASTES_BUILT_WITH_LIBSTDCXX(16); constexpr int r = _GLIBCXX_RELEASE;\n')),
    "a26": ({'config_macro_read': 1}, common('#define ID(x) x\nCERASTES_BUILT_WITH_LIBSTDCXX(16); ID(CERASTES_BUILT_WITH_LIBSTDCXX(16));\n')),
    "a27": ({'config_macro_read': 1}, common('CERASTES_BUILT_WITH_LIBSTDCXX(1\\\n6);\n')),
    "a28": ({'config_macro_read': 1}, common('CERASTES_BUILT_WITH_LIBSTDCXX(16u);\n')),
    "a28b": ({'config_macro_read': 1}, common('CERASTES_BUILT_WITH_LIBSTDCXX(0x10);\n')),
    "a28c": ({'config_macro_read': 1}, common("CERASTES_BUILT_WITH_LIBSTDCXX('\\020');\n")),
    "a29": ({'config_macro_read': 1}, common('#define OPEN ID(\n#define ID(x) x\nOPEN CERASTES_BUILT_WITH_LIBSTDCXX(16));\n')),
    "a30": ({'unsupported_expression': 1}, common('#define static_assert(c, m) void probe(int (*)[(c) + 1], int (*)[sizeof(m)])\n#define ID(x) x\nID(CERASTES_BUILT_WITH_LIBSTDCXX(16));\n')),
    "a31": ({'config_macro_read': 1}, common('#if 0\nCERASTES_BUILT_WITH_LIBCXX(21);\n#endif\n')),
    "a32": ({'config_macro_read': 2}, common('#define P(a) CERASTES_BUILT_WITH_##a\nP(LIBSTDCXX)(16);\n')),
    "a33": ({'config_macro_read': 1}, common('#define F(x, y) y\nF(CERASTES_BUILT_WITH_LIBSTDCXX(16), int q);\n')),
    "a34": ({'program_macro_in_system_file': 1}, common('#define static_assert(...) void probe(int (*)[sizeof(#__VA_ARGS__)])\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\n')),
    "a36": (FRONT_END, common('int q = sizeof(CERASTES_BUILT_WITH_LIBSTDCXX(16));\n')),
    "a40": ({'program_macro_in_system_file': 1}, common('#include "h.h"\n#define static_assert(c, m) void probe(int (*)[sizeof(m)])\n#include "h.h"\n')),
    "a41": ({'unsupported_annotation': 2}, common('#include "h2.h"\n#define OPEN\n#define ID(x) static_assert(true, #x);\n#include "h2.h"\n')),
    "a42": ({'config_macro_read': 1}, common('#include "h2.h"\n#define OPEN\n#define STR(x) #x\n#define ID(x) static_assert(true, STR(x));\n#include "h2.h"\n')),
    "a43": ({'config_macro_read': 1}, common('/* é */ #define V 1\n#define ID(x) x\n/* é */ ID(CERASTES_BUILT_WITH_LIBSTDCXX(16)); CERASTES_BUILT_WITH_LIBSTDCXX(16);\n')),
    "a44": ({'config_macro_read': 1}, common('/* éééé */ CERASTES_BUILT_WITH_LIBSTDCXX(16 + 0); CERASTES_BUILT_WITH_LIBSTDCXX(16);\n')),
}
HEADERS = {"h.h": 'CERASTES_BUILT_WITH_LIBSTDCXX(16);\n', "h2.h": '#ifdef OPEN\nID(\n#endif\nCERASTES_BUILT_WITH_LIBSTDCXX(16)\n#ifdef OPEN\n)\n#endif\n;\n'}

# ---------------------------------------------------------------------------
# What `cerastes verify` does with programs that try to read the configuration through the check
# ---------------------------------------------------------------------------

@dataclasses.dataclass(frozen=True)
class Shape:
    """A program written for libstdc++ 16, and what refuses it: {tag of cerastes: number of errors}, or FRONT_END."""

    text: str
    expected: object


class CerastesTests(unittest.TestCase):
    """The programs of the session that built the exemption (record 0083 item 6): each is refused."""

    LIBRARY = "libstdc++-16"
    # the names that must be given with `-D` for a program to be what it is
    DEFINES = {"a22": ("-DCHECK=CERASTES_BUILT_WITH_LIBSTDCXX(16)",)}

    @classmethod
    def setUpClass(cls):
        cls.env = rt.load_env() if rt.env_sh_path().exists() else {}
        cerastes = cls.env.get("CERASTES_VERIFY", "")
        if not cerastes or not Path(cerastes).is_file():
            if os.environ.get("CERASTES_REQUIRE_E2E") == "1":
                raise AssertionError("build/env.sh or cerastes is missing: run scripts/bootstrap.sh")
            raise unittest.SkipTest("build/env.sh or cerastes is missing")
        cls.cerastes = cerastes
        cls.rows = rt.installed_libraries(cls.env)
        tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(tmp.cleanup)
        cls.tmp = Path(tmp.name)
        for name, text in HEADERS.items():
            (cls.tmp / name).write_text(text)
        cls.pool = concurrent.futures.ThreadPoolExecutor(max_workers=min(MOST_WORKERS, rt.default_jobs()))
        cls.addClassCleanup(cls.pool.shutdown, cancel_futures=True)

    def run_one(self, name, text, options=()):
        (self.tmp / f"{name}.cpp").write_bytes(text.encode("utf-8"))
        return subprocess.run([self.cerastes, "verify", f"{name}.cpp", "--std=c++20", f"--stdlib={self.LIBRARY}", *options,
                               HOOK], cwd=self.tmp, capture_output=True, text=True, env=self.env,
                              timeout=rt.VERIFY_TIMEOUT_S)

    def need_library(self):
        if self.LIBRARY not in self.rows:
            self.skipTest(f"no --stdlib={self.LIBRARY} in the table")

    def test_each_program_is_refused(self):
        self.need_library()
        runs = {name: self.pool.submit(self.run_one, name, text, self.DEFINES.get(name, ()))
                for name, (_, text) in PROGRAMS.items()}
        for name, (expected, _) in PROGRAMS.items():
            with self.subTest(program=name):
                got = runs[name].result()
                out = got.stdout + got.stderr
                self.assertNotEqual(got.returncode, 0, out)
                self.assertNotIn(HOOK_MESSAGE, out, "accepted: the run reached the prover")
                tags: dict = {}
                for tag in re.findall(r"error #cerastes-([a-z0-9_]+)", out):
                    tags[tag] = tags.get(tag, 0) + 1
                if expected is FRONT_END:
                    self.assertEqual(tags, {}, out)
                    self.assertIn("error", out)
                else:
                    self.assertEqual((got.returncode, tags), (2, expected), out)

    def test_the_message_names_the_accepted_form(self):
        self.need_library()
        got = self.run_one("message", common("#define CHECK CERASTES_BUILT_WITH_LIBSTDCXX(16)\nCHECK;\n"))
        self.assertIn("the build's check is accepted where it is written as `CERASTES_BUILT_WITH_LIBSTDCXX(N)`",
                      got.stdout + got.stderr)

    def test_the_message_of_a_skipped_line(self):
        # the sentence on a skipped group is that of a line written as the check and read by nothing
        self.need_library()
        skipped = "the preprocessor skips here"
        cases = {"skipped": (True, common("#if 0\nCERASTES_BUILT_WITH_LIBSTDCXX(16);\n#endif\n")),
                 "spanned": (False, common("#define ID(...) __VA_ARGS__\n#ifdef __linux__\nID(\n"
                                           "CERASTES_BUILT_WITH_LIBSTDCXX(16);\n)\n#endif\n")),
                 "unwritten": (False, common("#if 0\nCERASTES_BUILT_WITH_LIBSTDCXX(16u);\n#endif\n"))}
        runs = {name: self.pool.submit(self.run_one, name, text) for name, (_, text) in cases.items()}
        for name, (expected, _) in cases.items():
            with self.subTest(name=name):
                got = runs[name].result()
                out = got.stdout + got.stderr
                self.assertEqual(got.returncode, 2, out)
                self.assertEqual(skipped in out, expected, out)

    def test_the_message_of_a_line_that_a_build_may_not_read(self):
        # a compiler of the build may read each of these lines: the message does not say that none does
        self.need_library()
        line = "CERASTES_BUILT_WITH_LIBSTDCXX(16);\n"
        cases = {"else_line": f"#ifdef __CERASTES__\n#else\n{line}#endif\n",
                 "or": f"#if defined(__CERASTES__) || defined(__cplusplus)\n{line}#endif\n",
                 "after_elif": f"#if defined(__cplusplus)\n{line}#elif defined(__CERASTES__)\n#endif\n"}
        # a skipped line in a header: the group that names __CERASTES__ includes it from another header, or includes it the
        # second time
        (self.tmp / "skipped_line.h").write_text(f"#if 0\n{line}#endif\n")
        (self.tmp / "includes_it.h").write_text('#ifdef __CERASTES__\n#include "skipped_line.h"\n#endif\n')
        cases["skipped_chain"] = '#include "includes_it.h"\n'
        cases["skipped_twice"] = '#include "skipped_line.h"\n#ifdef __CERASTES__\n#include "skipped_line.h"\n#endif\n'
        runs = {name: self.pool.submit(self.run_one, name, common(body)) for name, body in cases.items()}
        for name in cases:
            with self.subTest(name=name):
                got = runs[name].result()
                out = got.stdout + got.stderr
                self.assertEqual(got.returncode, 2, out)
                self.assertIn("names __CERASTES__", out)
                self.assertNotIn("the line for another platform", out)
                self.assertNotIn("no compiler of your build", out)

    def test_the_accepted_forms_that_a_test_file_cannot_hold(self):
        # line ends of CR LF, a name split by a spliced line: the check as written all the same
        self.need_library()
        shapes = {"crlf": common("CERASTES_BUILT_WITH_LIBSTDCXX(16);\n").replace("\n", "\r\n"),
                  "splice_in_name": common("CERASTES_BUILT_WITH_LIB\\\nSTDCXX(16);\n"),
                  "no_newline_at_end": common("CERASTES_BUILT_WITH_LIBSTDCXX(16);")}
        for name, text in shapes.items():
            with self.subTest(name=name):
                got = self.run_one(name, text)
                self.assertIn(HOOK_MESSAGE, got.stdout + got.stderr)

    def test_each_listed_switch_on_the_command_line_is_refused(self):
        self.need_library()
        rows = {"libstdc++": self.LIBRARY, "libc++": "libc++"}
        cases = []
        for switch in switches(HEADER.read_text()):
            row = rows[switch.library]
            if row not in self.rows:
                with self.subTest(missing=row):
                    self.skipTest(f"no --stdlib={row} in the table")
                continue
            major, _ = rt.library_row(self.env, row)
            text = program(MACROS[switch.library], int(major)) + "int main() { return 0; }\n"
            name = f"switch_{switch.name}"
            (self.tmp / f"{name}.cpp").write_text(text)
            cases.append((switch, self.pool.submit(
                subprocess.run, [self.cerastes, "verify", f"{name}.cpp", "--std=c++20", f"--stdlib={row}",
                                 f"-D{switch.name}", HOOK], cwd=self.tmp, capture_output=True, text=True, env=self.env,
                timeout=rt.VERIFY_TIMEOUT_S)))
        for switch, run in cases:
            with self.subTest(name=switch.name):
                got = run.result()
                self.assertEqual(got.returncode, 2, got.stdout + got.stderr)
                self.assertNotIn(HOOK_MESSAGE, got.stderr)


if __name__ == "__main__":
    unittest.main()
