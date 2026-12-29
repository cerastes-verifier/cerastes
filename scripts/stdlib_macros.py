#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The macros that a program can read behind a standard header are the ones its build defines (decision 0083 item 8, "The
measurement is kept as a check"), and every standard header of every library states the library's version (item 5).

  stdlib_macros.py [--headers REGEX] [--rows REGEX] [--language c++20|c23] [--own-headers] [--all] [-j N]

`--language c23` compares the C readers (one row, "c23": the C library is the platform's) over the C headers, and
`--own-headers` adds the headers of GCC's own include directory to the list (question 2040).  Neither is in the default run
and no list holds an entry for them yet.

After each top-level standard header, over every C++ library of CERASTES_CXX_LIBRARIES, in C++20, the public macros (not
beginning with `_`) and the `__cpp_*` names are listed three times: by cerastes's front end with the words that `cerastes
verify` gives it (vlibc's directories among them), by clang and by g++ (only for the library of g++'s own major), neither
compiler with vlibc.  A name that is on one side only, or has another text (compared as preprocessing tokens), is red unless
it is on record 0011's closed list (src/backend/config_macros.cpp: a program that reads it is refused) or KNOWN lists it
with its reason.  The names of `<cerastes.h>` and of vlibc are record 0083 item 10's and are left out.

A header that no reader of a row reads is red unless UNREADABLE lists it.  A header of the C++ library itself defines the
row's version macro (`_GLIBCXX_RELEASE`, or `_LIBCPP_VERSION`): one that does not is red, since a unit that includes it alone
would print the row's version unchecked.

A KNOWN or UNREADABLE entry that no longer occurs is red on the reference toolchain (the one the lists were measured with)
and only printed elsewhere.  `--headers` and `--rows` run a part and report no stale entry.  Exit status 0: nothing that is
not listed; 1: something; 2: the check did not run."""

from __future__ import annotations

import argparse
import concurrent.futures
import dataclasses
import re
import shutil
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
CONFIG_MACROS = ROOT / "src" / "backend" / "config_macros.cpp"
TIMEOUT_S = 600
DARWIN = sys.platform == "darwin"
# The reference toolchain of the lists: platform, clang's major, g++'s major (ci_toolchains.toml's ubuntu-26.04).
REFERENCE = ("linux", "21", "16")

# The headers of the C++20 standard library, and the C ones under both names.
CXX_HEADERS = (
    "algorithm", "any", "array", "atomic", "barrier", "bit", "bitset", "charconv", "chrono", "codecvt", "compare", "complex",
    "concepts", "condition_variable", "coroutine", "deque", "exception", "execution", "filesystem", "forward_list", "fstream",
    "functional", "future", "initializer_list", "iomanip", "ios", "iosfwd", "iostream", "istream", "iterator", "latch",
    "limits", "list", "locale", "map", "memory", "memory_resource", "mutex", "new", "numbers", "numeric", "optional",
    "ostream", "queue", "random", "ranges", "ratio", "regex", "scoped_allocator", "semaphore", "set", "shared_mutex",
    "source_location", "span", "sstream", "stack", "stdexcept", "stop_token", "streambuf", "string", "string_view",
    "strstream", "syncstream", "system_error", "thread", "tuple", "type_traits", "typeindex", "typeinfo", "unordered_map",
    "unordered_set", "utility", "valarray", "variant", "vector", "version")
C_AS_CXX = ("cassert", "ccomplex", "cctype", "cerrno", "cfenv", "cfloat", "cinttypes", "ciso646", "climits", "clocale", "cmath",
            "csetjmp", "csignal", "cstdalign", "cstdarg", "cstdbool", "cstddef", "cstdint", "cstdio", "cstdlib", "cstring",
            "ctgmath", "ctime", "cuchar", "cwchar", "cwctype")
C_HEADERS = ("assert.h", "complex.h", "ctype.h", "errno.h", "fenv.h", "float.h", "inttypes.h", "iso646.h", "limits.h",
             "locale.h", "math.h", "setjmp.h", "signal.h", "stdalign.h", "stdarg.h", "stdbool.h", "stddef.h", "stdint.h",
             "stdio.h", "stdlib.h", "string.h", "tgmath.h", "time.h", "uchar.h", "wchar.h", "wctype.h")
HEADERS = CXX_HEADERS + C_AS_CXX + C_HEADERS
# The C headers that C++ has no `<...>` of its own for.
C_ONLY_HEADERS = ("stdatomic.h", "stdbit.h", "stdckdint.h", "stdnoreturn.h", "threads.h")
LANGUAGES = ("c++20", "c23")
# The unit with no include: the compilers' own predefined macros.
NONE = ""

TOKEN = re.compile(r'(?:u8|[uUL])?"(?:\\.|[^"\\])*"|(?:u8|[uUL])?\'(?:\\.|[^\'\\])*\'|\.?\d(?:[eEpP][+-]|\'?[A-Za-z0-9_.])*'
                   r'|[A-Za-z_$][A-Za-z0-9_$]*|<<=|>>=|<=>|->\*|\.\.\.|##|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[+\-*/%&|^]=|\.\*|\S')
DEFINE = re.compile(r"#define ([A-Za-z_$][A-Za-z0-9_$]*)(\(([^)]*)\))?(?: (.*))?$")
OWN = re.compile(r"(CERASTES|cerastes|VLIBC)_")
LISTED_NAME = re.compile(r'^\s*\{"([A-Za-z_0-9]+)", [A-H]\},', re.M)


@dataclasses.dataclass(frozen=True)
class Known:
    """One difference that is not red: the rows (a regex over `libstdc++-16`), the headers (`*` for any, `(none)` the
    predefines), the names (a regex, whole match), which side differs and why.  `side`: "fe", "clang" or "g++", the reader
    that alone has the name; "clang-text" or "g++-text", that compiler defines it with another text than the front end."""

    rows: str
    headers: str | tuple[str, ...]
    names: str
    side: str
    reason: str


# A language feature-test macro (`__cpp_` but not `__cpp_lib_`) is the compiler's own predefine; record 0011's list holds the
# one name that only cerastes's front end has (`__cpp_modules`) and leaves the others to M8 (question 672 (ii)).  Each is named,
# so that a new one is red until it is read.
LANGUAGE = "a language feature-test macro that the compilers' own predefines give otherwise (question 672 (ii): M8)"
# g++'s own <limits.h>, <float.h>, <stdarg.h> and <stddef.h> are not the ones cerastes reads (record 0083 item 7); question 2040
# measures what of them a program can tell apart, and a name it adds to the closed list ends its entry here.
OWN_HEADERS = "g++'s own header spells the macro otherwise, with the same value (record 0083 item 7, question 2040)"
EVERY = "^lib"
STDCXX = "^libstdc\\+\\+-"


def language(side: str, *names: str) -> tuple[Known, ...]:
    return tuple(Known(EVERY, "*", name, side, LANGUAGE) for name in names)


KNOWN: tuple[Known, ...] = (
    *language("clang-text", "__cpp_concepts", "__cpp_constexpr", "__cpp_deduction_guides", "__cpp_nontype_template_args",
              "__cpp_static_assert", "__cpp_structured_bindings"),
    *language("g++-text", "__cpp_constexpr", "__cpp_unicode_characters"),
    *language("fe", "__cpp_coroutines", "__cpp_explicit_bool"),
    *language("clang", "__cpp_deleted_function", "__cpp_named_character_escapes", "__cpp_pack_indexing",
              "__cpp_placeholder_variables", "__cpp_static_call_operator", "__cpp_template_auto", "__cpp_variadic_friend"),
    *language("g++", "__cpp_nontype_template_parameter_class", "__cpp_runtime_arrays", "__cpp_rvalue_reference",
              "__cpp_template_auto"),
    Known(STDCXX, ("climits", "limits.h"),
          "CHAR_MAX|INT_MIN|LLONG_MIN|LONG_LONG_MIN|LONG_MIN|SCHAR_MIN|SHRT_MIN|UCHAR_MAX|UINT_MAX|ULLONG_MAX|ULONG_LONG_MAX|"
          "ULONG_MAX|USHRT_MAX", "g++-text", OWN_HEADERS),
    Known(STDCXX, ("cfloat", "float.h"), "FLT_ROUNDS", "g++-text", OWN_HEADERS),
    # libstdc++ 14's <cmath> has these for g++ alone (the planning session's measurement, internal/pending/cxx-library/s1/step0)
    Known("^libstdc\\+\\+-14$", "*", "M_(1_PI|2_PI|2_SQRTPI|E|LN10|LN2|LOG10E|LOG2E|PI_2|PI_4|PI|SQRT1_2|SQRT2)f128|HUGE_VAL_F128|SNANF128",
          "g++", "libstdc++ 14's <cmath> gives these for g++ and not for a front end without g++'s `__float128` predefines (M8)"),
)
# (row regex, header): the reason that no reader of the row reads it.
UNREADABLE: tuple[tuple[str, str, str], ...] = ()


@dataclasses.dataclass(frozen=True)
class Row:
    label: str                       # "libstdc++-16", "libc++-21"
    front: tuple[str, ...]           # the front end's words
    clang: tuple[str, ...]
    gxx: tuple[str, ...] | None      # None where g++ has another library, or there is none
    version_macro: str
    library_dirs: tuple[str, ...]    # the directories of the library itself
    language: str = "c++20"


@dataclasses.dataclass(frozen=True, order=True)
class Difference:
    row: str
    header: str
    name: str
    side: str
    detail: str = dataclasses.field(default="", compare=False)


def closed_list(path: Path = CONFIG_MACROS) -> frozenset[str]:
    names = frozenset(LISTED_NAME.findall(path.read_text()))
    if len(names) < 100:
        raise rt.UsageError(f"{path}: only {len(names)} names of the closed list found; its form changed")
    return names


def public(name: str) -> bool:
    return name.startswith("__cpp_") or not name.startswith("_")


def parse_macros(text: str) -> dict[str, tuple]:
    macros: dict[str, tuple] = {}
    for line in text.split("\n"):
        m = DEFINE.match(line)
        if m:
            params = None if m.group(2) is None else tuple(p.strip().replace("__VA_ARGS__...", "...") for p in m.group(3).split(","))
            body = TOKEN.findall(m.group(4) or "")
            if params is not None:
                # `offsetof(t, d)` and `offsetof(TYPE, MEMBER)` are one macro: a parameter is its position
                where = {name: f"${index}" for index, name in enumerate(params)}
                body = [where.get(token, token) for token in body]
                params = tuple(f"${index}" for index in range(len(params)))
            macros[m.group(1)] = (params, tuple(body))
    return macros


def compare_unit(row: str, header: str, front: dict[str, tuple], others: dict[str, dict[str, tuple]],
                 listed: frozenset[str]) -> list[Difference]:
    """The differences of one unit: `others` maps "clang" and "g++" to their tables."""
    out: list[Difference] = []
    every = set(front)
    for table in others.values():
        every |= set(table)
    for name in sorted(every):
        if not public(name) or OWN.match(name) or name in listed:
            continue
        here = name in front
        there = {who: name in table for who, table in others.items()}
        if here and not all(there.values()):
            missing = [who for who, has in there.items() if not has]
            if len(missing) == len(others):
                out.append(Difference(row, header, name, "fe", "not in " + ", ".join(missing)))
                continue
        for who, has in there.items():
            if has and not here:
                out.append(Difference(row, header, name, who, "not in the front end"))
            elif here and not has:
                out.append(Difference(row, header, name, "fe", f"not in {who}"))
            elif has and here and others[who][name] != front[name]:
                out.append(Difference(row, header, name, f"{who}-text",
                                      f"front end {spell(front[name])}, {who} {spell(others[who][name])}"))
    return out


def spell(value: tuple) -> str:
    params, body = value
    return ("" if params is None else "(" + ",".join(params) + ")") + " " + " ".join(body)


def matches(known: Known, diff: Difference) -> bool:
    if not re.search(known.rows, diff.row) or diff.side != known.side or not re.fullmatch(known.names, diff.name):
        return False
    if known.headers == "*":
        return True
    return (diff.header or "(none)") in known.headers


def judge(differences: list[Difference], known: tuple[Known, ...], rows: list["Row"]) -> tuple[list[Difference], list[Known]]:
    """The differences no entry lists, and the entries that matched none although this run could have: a row of theirs is
    here, with g++ beside it where the entry is g++'s."""
    used: set[Known] = set()
    unlisted: list[Difference] = []
    for diff in differences:
        hit = [k for k in known if matches(k, diff)]
        used.update(hit)
        if not hit:
            unlisted.append(diff)
    stale = [k for k in known if k not in used
             and any(re.search(k.rows, r.label) and (r.gxx is not None or not k.side.startswith("g++")) for r in rows)]
    return unlisted, stale


def library_header(row: Row, header: str) -> bool:
    """Whether the header is the C++ library's own file in this row (a `.h` of the C library that the library does not
    wrap is not)."""
    return any((Path(d) / header).is_file() for d in row.library_dirs)


class Readers:
    def __init__(self, env: dict[str, str], tmp: Path):
        self.env, self.tmp = env, tmp
        self.count = 0

    def run(self, cmd: list[str], header: str, source: str = "t.cpp") -> tuple[int, str, str]:
        directory = Path(tempfile.mkdtemp(dir=self.tmp))
        (directory / source).write_text(f"#include <{header}>\n" if header else "")
        proc = rt.run_in_group([*cmd, source], self.env, TIMEOUT_S, cwd=directory, text=True)
        shutil.rmtree(directory, ignore_errors=True)
        self.count += 1
        return proc.returncode, proc.stdout, proc.stderr

    def front(self, row: Row, header: str) -> dict[str, tuple] | None:
        rc, out, _err = self.run([self.env["CERASTES_FE"], *row.front, "--list_macros"], header, source_of(row))
        return parse_macros(out) if rc == 0 else None

    def compiler(self, row: Row, header: str, who: str) -> dict[str, tuple] | None:
        standard = [f"-std={row.language}", *(("-x", "c") if row.language == "c23" else ())]
        cmd = ([self.env["CERASTES_CLANG_CXX"], *standard, *row.clang] if who == "clang"
               else [self.env["CERASTES_GCC_CXX"], *standard, *row.gxx])
        rc, out, _err = self.run([*cmd, "-dM", "-E"], header, source_of(row))
        return parse_macros(out) if rc == 0 else None


def source_of(row: Row) -> str:
    return "t.c" if row.language == "c23" else "t.cpp"


def front_words(env: dict[str, str], language: str, library: str = "") -> tuple[str, ...]:
    """The front end's words that `cerastes verify` gives it, without the `-D__CERASTES__` that cerastes-fe defines
    itself and refuses."""
    cmd = [env["CERASTES_VERIFY"], "--cerastes_print_edg_command", language, *([f"--stdlib={library}"] if library else [])]
    proc = rt.run_in_group(cmd, env, TIMEOUT_S, text=True)
    if proc.returncode != 0:
        raise rt.UsageError(f"{' '.join(cmd)} failed: {proc.stdout}{proc.stderr}")
    return tuple(w for w in proc.stdout.split("\n") if w and not w.startswith("-D__CERASTES__"))


def make_c_rows(env: dict[str, str]) -> list[Row]:
    return [Row("c23", front_words(env, "c23"), (), () if env.get("CERASTES_GCC_CXX") else None, "", (), "c23")]


def own_headers(env: dict[str, str]) -> tuple[str, ...]:
    """The headers of GCC's own include directory, by name: copies that GCC brings itself (question 2040)."""
    if not env.get("CERASTES_GCC_CXX"):
        raise rt.UsageError("--own-headers needs CERASTES_GCC_CXX")
    cmd = [env["CERASTES_GCC_CXX"], "-print-file-name=include"]
    proc = rt.run_in_group(cmd, env, TIMEOUT_S, text=True)
    directory = Path(proc.stdout.strip())
    names = tuple(sorted(p.name for p in directory.glob("*.h"))) if directory.is_absolute() else ()
    if proc.returncode != 0 or not names:
        raise rt.UsageError(f"{' '.join(cmd)}: no header in {proc.stdout.strip()!r}")
    return names


def check_unit(readers: Readers, row: Row, header: str, listed: frozenset[str]) -> tuple[list[Difference], str]:
    """The differences of one header over one row, and "unreadable" where no reader reads it."""
    front = readers.front(row, header)
    others = {"clang": readers.compiler(row, header, "clang")}
    if row.gxx is not None:
        others["g++"] = readers.compiler(row, header, "g++")
    if front is None and all(table is None for table in others.values()):
        return [], "unreadable"
    failed = [who for who, table in (("fe", front), *others.items()) if table is None]
    if failed:
        return [Difference(row.label, header, "(the header)", failed[0], "does not read it: " + ", ".join(failed))], ""
    out = compare_unit(row.label, header, front, others, listed)
    if header and library_header(row, header) and row.version_macro not in front:
        out.append(Difference(row.label, header, row.version_macro, "fe", "the version macro is not defined"))
    return out, ""


def make_rows(env: dict[str, str]) -> list[Row]:
    libraries = env.get("CERASTES_CXX_LIBRARIES", "").split()
    if not libraries:
        raise rt.UsageError("CERASTES_CXX_LIBRARIES is empty; run scripts/bootstrap.sh")
    gcc = ""
    if env.get("CERASTES_GCC_CXX"):
        proc = rt.run_in_group([env["CERASTES_GCC_CXX"], "-dumpversion"], env, TIMEOUT_S, text=True)
        gcc = proc.stdout.strip().split(".")[0]
    out: list[Row] = []
    seen: set[str] = set()
    for library in libraries:
        key = "CERASTES_CXX_LIBRARY_" + library.replace("+", "X").replace("-", "_").upper() + "_"
        family = library.split("-")[0]
        major = env.get(key + "MAJOR", "")
        label = f"{family}-{major}"
        if label in seen:
            continue
        seen.add(label)
        words = front_words(env, "c++20", library)
        includes = env.get(key + "INCLUDES", "").split(":")
        # the library's own directories are the entries before the compiler's own, the first that holds stdarg.h
        own = []
        for d in includes:
            if (Path(d) / "stdarg.h").is_file():
                break
            own.append(d)
        if family == "libc++":
            out.append(Row(label, words, () if DARWIN else ("-stdlib=libc++",), None, "_LIBCPP_VERSION", tuple(own)))
        else:
            clang = ("-stdlib=libstdc++", f"--gcc-install-dir={env[key + 'GCC_INSTALL_DIR']}")
            out.append(Row(label, words, clang, () if major == gcc else None, "_GLIBCXX_RELEASE", tuple(own)))
    return out


def check(env: dict[str, str], header_filter: str, row_filter: str, jobs: int,
          known: tuple[Known, ...] = KNOWN, unreadable: tuple[tuple[str, str, str], ...] = UNREADABLE,
          headers: tuple[str, ...] = HEADERS, language: str = "c++20", own: bool = False):
    """(differences no entry lists, stale entries, stale unreadable entries, unreadable headers no entry lists, units, runs)."""
    listed = closed_list()
    if language not in LANGUAGES:
        raise rt.UsageError(f"--language {language!r}: one of {', '.join(LANGUAGES)}")
    if language == "c23":
        headers = C_HEADERS + C_ONLY_HEADERS
    if own:
        headers = headers + tuple(h for h in own_headers(env) if h not in headers)
    rows = [r for r in (make_c_rows(env) if language == "c23" else make_rows(env)) if re.search(row_filter, r.label)]
    if not rows:
        raise rt.UsageError(f"no row matches --rows {row_filter!r}")
    selected = [NONE] + [h for h in headers if re.search(header_filter, h)]
    with tempfile.TemporaryDirectory(prefix="stdlib-macros-") as tmp:
        readers = Readers(env, Path(tmp))
        tasks = [(row, header) for row in rows for header in selected]
        with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
            results = list(pool.map(lambda t: check_unit(readers, t[0], t[1], listed), tasks))
    differences: list[Difference] = []
    unread: list[tuple[str, str]] = []
    for (row, header), (found, state) in zip(tasks, results):
        differences.extend(found)
        if state == "unreadable":
            unread.append((row.label, header))
    unlisted, stale = judge(differences, known, rows)
    new_unread = [(r, h) for r, h in unread if not any(re.search(p, r) and h == u for p, u, _ in unreadable)]
    stale_unread = [e for e in unreadable
                    if any(re.search(e[0], r.label) for r in rows) and e[1] in selected
                    and not any(re.search(e[0], r) and e[1] == h for r, h in unread)]
    if header_filter or row_filter or language != "c++20" or own:
        stale, stale_unread = [], []
    return unlisted, stale, stale_unread, new_unread, len(tasks), readers.count


def report(unlisted: list[Difference], stale: list[Known], stale_unread: list, new_unread: list, every: bool) -> None:
    by_name: dict[tuple[str, str, str], list[Difference]] = {}
    for d in unlisted:
        by_name.setdefault((d.row, d.name, d.side), []).append(d)
    shown = sorted(by_name)
    for key in shown if every else shown[:60]:
        row, name, side = key
        found = by_name[key]
        print(f"stdlib_macros: {row}: `{name}` ({side}): {found[0].detail}; after "
              + " ".join(d.header or "(none)" for d in found[:8]) + (" ..." if len(found) > 8 else ""))
    if not every and len(shown) > 60:
        print(f"stdlib_macros: {len(shown) - 60} more (--all prints them)")
    for row, header in new_unread:
        print(f"stdlib_macros: {row}: no reader reads <{header}>")
    for k in stale:
        print(f"stdlib_macros: stale entry: rows {k.rows}, names {k.names}, side {k.side}: {k.reason}")
    for e in stale_unread:
        print(f"stdlib_macros: stale entry: <{e[1]}> over {e[0]} is read: {e[2]}")


def is_reference(env: dict[str, str]) -> bool:
    def major(compiler: str) -> str:
        if not compiler:
            return ""
        return rt.run_in_group([compiler, "-dumpversion"], env, TIMEOUT_S, text=True).stdout.strip().split(".")[0]

    return (sys.platform, major(env.get("CERASTES_CLANG_CXX", "")), major(env.get("CERASTES_GCC_CXX", ""))) == REFERENCE


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--headers", default="", help="run the headers whose name matches (no stale report)")
    parser.add_argument("--rows", default="", help="run the rows whose name matches (no stale report)")
    parser.add_argument("--language", default="c++20", choices=LANGUAGES, help="the readers' language (no stale report for c23)")
    parser.add_argument("--own-headers", action="store_true", help="add the headers of GCC's own directory (no stale report)")
    parser.add_argument("--all", action="store_true", help="print every differing name")
    parser.add_argument("-j", "--jobs", type=int, default=None, help="default CERASTES_JOBS, else half the CPUs")
    args = parser.parse_args(argv)
    env = rt.load_env()
    try:
        rt.require(env, "CERASTES_VERIFY", "CERASTES_FE", "CERASTES_CLANG_CXX", "CERASTES_CXX_LIBRARIES", "EDG_BASE")
        jobs = args.jobs or rt.default_jobs()
        unlisted, stale, stale_unread, new_unread, units, runs = check(env, args.headers, args.rows, jobs,
                                                                       language=args.language, own=args.own_headers)
        counted = is_reference(env)
    except (rt.UsageError, OSError) as err:
        print(f"stdlib_macros.py: {err}", file=sys.stderr)
        return 2
    report(unlisted, stale, stale_unread, new_unread, args.all)
    stale_count = len(stale) + len(stale_unread)
    note = "" if counted or not stale_count else " (not the reference toolchain: they do not fail the check)"
    print(f"stdlib_macros: {units} headers over rows, {runs} runs, {len(unlisted)} differences not listed, "
          f"{len(new_unread)} headers not read, {stale_count} stale entries{note}")
    return 1 if unlisted or new_unread or (stale_count and counted) else 0


if __name__ == "__main__":
    rt.install_stop_handlers()
    sys.exit(main())
