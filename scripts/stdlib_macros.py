#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The macros that a program can read behind a standard header are the ones its build defines (decision 0083 item 8, "The
measurement is kept as a check"), record 0011's closed list is kept true to the compilers (the amendment of 2026-12-28, (6)),
and every standard header of every library states the library's version (item 5).

  stdlib_macros.py [--headers REGEX] [--rows REGEX] [--language c++20|c23] [--own-headers] [--all] [-j N]

The default run on the reference toolchain (the one the lists were measured with) is the wide one: C++20 over every library
and C23 (one row, "c23": the C library is the platform's), the standard headers, three of the platform's
(`arpa/inet.h`, `libintl.h`, `netinet/in.h`) and the headers of GCC's and of clang's own include directories, the public and the reserved names, and each compiler a second time with -O2, for the names that
optimization defines (record 0011 (6)'s group O).  Anywhere else it is C++20 over the standard headers and the public names
alone.  `--language` runs one language of it, and `--own-headers` adds GCC's own headers to a narrow run.

After each top-level header, over every row, the macros are listed three times: by cerastes's front end with the words that
`cerastes verify` gives it (vlibc's directories among them), by clang and by g++ (only for the library of g++'s own major),
neither compiler with vlibc.  A narrow run compares the public macros (not beginning with `_`) and the `__cpp_*` names.  A
name that is on one side only, or has another text (compared as preprocessing tokens), is red unless

  - record 0011's closed list refuses it in the row's language wherever it is read (src/backend/config_macros.cpp and
    config_macros_measured.inc),
  - it differs in text alone and is one of the list's names with another spelling (record 0011 (6): only a paste or `#` shows the text),
  - it is a platform alias of the list (`BOOL_WIDTH`), a name that the list leaves off with its reason
    (scripts/config_macros_table.py), or, for its presence alone, one of the measurement's names that both sides define after
    other headers (names-presence.tsv: record 0011 (6), "not closed"),
  - or KNOWN lists it with its reason.

The names of `<cerastes.h>` and of vlibc are record 0083 item 10's and are left out.

A header that no reader of a row reads is red unless UNREADABLE lists it; a header of a compiler's own directory that one
of the readers refuses is left out (gcc's and clang's intrinsic headers refuse to be included alone).  A header of the C++ library itself defines the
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
import config_macros_table as measured  # noqa: E402
import run_tests as rt  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
CONFIG_MACROS = ROOT / "src" / "backend" / "config_macros.cpp"
MEASURED_MACROS = ROOT / "src" / "backend" / "config_macros_measured.inc"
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
# Headers of the platform's that the wide run adds: -O2 defines some of their functions as macros (record 0011 (6)'s group O).
POSIX_HEADERS = ("arpa/inet.h", "libintl.h", "netinet/in.h")
# The unit with no include: the compilers' own predefined macros.
NONE = ""

TOKEN = re.compile(r'(?:u8|[uUL])?"(?:\\.|[^"\\])*"|(?:u8|[uUL])?\'(?:\\.|[^\'\\])*\'|\.?\d(?:[eEpP][+-]|\'?[A-Za-z0-9_.])*'
                   r'|[A-Za-z_$][A-Za-z0-9_$]*|<<=|>>=|<=>|->\*|\.\.\.|##|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[+\-*/%&|^]=|\.\*|\S')
DEFINE = re.compile(r"#define ([A-Za-z_$][A-Za-z0-9_$]*)(\(([^)]*)\))?(?: (.*))?$")
OWN = re.compile(r"(CERASTES|cerastes|VLIBC)_")
# a row of the closed list: name, group, then (where they are not both true) the languages C and C++, and where it is refused
LISTED_ROW = re.compile(r'^\s*\{"([A-Za-z_0-9]+)", [A-IO](?:, (true|false), (true|false))?(?:, ConfigWhere::(\w+))?\},', re.M)
SPELLINGS = re.compile(r"kOtherSpellings\[\] \{(.*?)\n\};", re.S)
ALIASES = re.compile(r"kPlatformAliases\[\] \{(.*?)\};", re.S)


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


EVERY = "^lib|^c23$"
# A macro that one side writes with another text and that has no value to compare (function-like, or no constant expression):
# the measurement of record 0011 (6) compares these by their text alone, and they stay off the list for the reason given.
NO_VALUE = "another text for a macro with no value to compare (record 0011 (6)): "


def known_text(reason: str, side: str, names: str) -> Known:
    return Known(EVERY, "*", "|".join(names.split()), side, NO_VALUE + reason)


KNOWN: tuple[Known, ...] = (
    known_text("an attribute macro of glibc's, the same in what it says", "g++-text", r"__glibc_clang_prereq"),
    known_text("an intrinsic (a compiler's own by its name; the scalar ones are the assembly lane's A1)", "g++-text",
               r"""_cmpccxadd_epi32 _cmpccxadd_epi64 _cvtss_sh _kshiftli_mask(8|16|32|64) _kshiftri_mask(8|16|32|64)
               _tile_\w+ __cpuid __cpuid_count _MM_EXTRACT_FLOAT _MM_TRANSPOSE4_PS _MM_SET_DENORMALS_ZERO_MODE
               _bit_scan_(forward|reverse) _bswap64 _popcnt(32|64) _xabort"""),
    known_text("an OpenMP or vectorization pragma of the parallel algorithms, which the front end refuses", "g++-text",
               r"_PSTL_PRAGMA_SIMD_(EXCLUSIVE_SCAN|INCLUSIVE_SCAN|SCAN)"),
    known_text("the same value through CHAR_BIT", "g++-text", r"CHAR_WIDTH SCHAR_WIDTH UCHAR_WIDTH"),
    known_text("an attribute of libc++'s configuration, which clang has and the front end does not", "clang-text",
               r"""_LIBCPP_(ACQUIRE_CAPABILITY|ACQUIRE_SHARED_CAPABILITY|CAPABILITY|DISABLE_UBSAN_UNSIGNED_INTEGER_CHECK
               |LIFETIMEBOUND|NAMESPACE_VISIBILITY|NOESCAPE|NO_CFI|NO_DESTROY|PREFERRED_NAME|RELEASE_CAPABILITY
               |RELEASE_SHARED_CAPABILITY|REQUIRES_CAPABILITY|SCOPED_LOCKABLE|SIGNBIT_CONSTEXPR|STANDALONE_DEBUG
               |TRY_ACQUIRE_CAPABILITY|TRY_ACQUIRE_SHARED_CAPABILITY|TYPE_INFO_VTABLE_POINTER_AUTH)"""),
    # record 0011 (6), "not closed": <libintl.h> alone, with -O2, defines these again behind its `gettext`
    *(Known("^c23$", ("libintl.h",), "NULL|LC_[A-Z]+", f"{who}-O2", "with -O in C, <libintl.h> alone (record 0011 (6), not closed)")
      for who in ("clang", "g++")),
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


def table_rows(paths: tuple[Path, ...] = (CONFIG_MACROS, MEASURED_MACROS)) -> list[tuple[str, bool, bool, str]]:
    """(name, listed for C, listed for C++, where it is refused) of every row of the closed list."""
    out = [(name, in_c != "false", in_cpp != "false", where or "everywhere")
           for path in paths for name, in_c, in_cpp, where in LISTED_ROW.findall(path.read_text())]
    if len(out) < 100:
        raise rt.UsageError(f"{', '.join(map(str, paths))}: only {len(out)} rows of the closed list found; its form changed")
    return out


def closed_list(language: str = "c++20", paths: tuple[Path, ...] = (CONFIG_MACROS, MEASURED_MACROS),
                conditions: bool = False) -> frozenset[str]:
    """The names that the list refuses in the language wherever they are read (but in a condition alone: a name that the
    build's -O defines), or, with `conditions`, those alone."""
    c = language == "c23"
    return frozenset(name for name, in_c, in_cpp, where in table_rows(paths)
                     if (in_c if c else in_cpp) and (where == "in_conditions") == conditions)


@dataclasses.dataclass(frozen=True)
class Excuses:
    """What a difference can be besides a listed name (record 0011 (6)); `own`: the headers of the compilers' own
    directories that this run lists; `wide`: reserved names are compared, and each compiler's -O2 macros."""

    spelled: frozenset[str] = frozenset()
    aliases: frozenset[str] = frozenset()
    left_off: frozenset[str] = frozenset()
    presence: frozenset[str] = frozenset()
    own: frozenset[str] = frozenset()
    wide: bool = False
    # listed names whose presence a program may test: every reader must define each
    tested: frozenset[str] = frozenset()

    def excused(self, name: str, side: str) -> bool:
        if side.endswith("-text"):
            return name in self.spelled or name in self.aliases or name in self.left_off or bool(
                measured.INTRINSIC_FUNCTION.match(name))
        return name in self.presence or name in self.left_off or bool(measured.INTRINSIC_FUNCTION.match(name))


def excuses(own: frozenset[str] = frozenset(), wide: bool = False, config: Path = CONFIG_MACROS,
            table: Path = MEASURED_MACROS, measurement: Path = measured.MEASUREMENT) -> Excuses:
    def quoted(pattern: re.Pattern[str], path: Path) -> frozenset[str]:
        block = pattern.search(path.read_text())
        names = frozenset(re.findall(r'"(\w+)"', block.group(1))) if block else frozenset()
        if not names:
            raise rt.UsageError(f"{path}: no names at {pattern.pattern}; its form changed")
        return names

    tested = frozenset(name for name, _c, _cxx, where in table_rows((config, table)) if where == "beyond_presence")
    return Excuses(quoted(SPELLINGS, table), quoted(ALIASES, config), frozenset(measured.LEFT_OFF),
                   frozenset(measured.read_names(measurement / "names-presence.tsv")), own, wide, tested)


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
                 listed: frozenset[str], excuse: Excuses = Excuses()) -> list[Difference]:
    """The differences of one unit: `others` maps "clang" and "g++" to their tables."""
    out: list[Difference] = []
    every = set(front)
    for table in others.values():
        every |= set(table)
    for name in sorted(every):
        if not (excuse.wide or public(name)) or OWN.match(name) or name == "__CERASTES__":
            continue
        # a listed name whose presence may be tested is compared for its presence alone
        if name in listed and name not in excuse.tested:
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
    return [d for d in out if not excuse.excused(d.name, d.side)
            and not (d.name in excuse.tested and d.side.endswith("-text"))]


def compare_optimized(row: str, header: str, who: str, plain: dict[str, tuple], optimized: dict[str, tuple],
                      refused: frozenset[str]) -> list[Difference]:
    """The names that -O2 defines and no -O does, and the public ones that it defines otherwise, that the list does not
    refuse.  A reserved name with another body under -O2 (`__wur`, `__glibc_objsize`) is defined in both builds, and no
    condition of the program's can tell."""
    return [Difference(row, header, name, f"{who}-O2", "another macro with -O2 than without")
            for name in sorted(optimized)
            if name not in refused and (name not in plain or (public(name) and plain[name] != optimized[name]))]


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

    def compiler(self, row: Row, header: str, who: str, optimize: bool = False) -> dict[str, tuple] | None:
        standard = [f"-std={row.language}", *(("-x", "c") if row.language == "c23" else ()), *(("-O2",) if optimize else ())]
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


def own_headers(env: dict[str, str], who: str = "CERASTES_GCC_CXX") -> tuple[str, ...]:
    """The headers of a compiler's own include directory, by name: copies that it brings itself (question 2040)."""
    if not env.get(who):
        raise rt.UsageError(f"--own-headers needs {who}")
    cmd = [env[who], "-print-file-name=include"]
    proc = rt.run_in_group(cmd, env, TIMEOUT_S, text=True)
    directory = Path(proc.stdout.strip())
    names = tuple(sorted(p.name for p in directory.glob("*.h"))) if directory.is_absolute() else ()
    if proc.returncode != 0 or not names:
        raise rt.UsageError(f"{' '.join(cmd)}: no header in {proc.stdout.strip()!r}")
    return names


def check_unit(readers: Readers, row: Row, header: str, listed: frozenset[str], excuse: Excuses = Excuses(),
               refused_in_conditions: frozenset[str] = frozenset()) -> tuple[list[Difference], str]:
    """The differences of one header over one row, and "unreadable" where no reader reads it."""
    front = readers.front(row, header)
    others = {"clang": readers.compiler(row, header, "clang")}
    if row.gxx is not None:
        others["g++"] = readers.compiler(row, header, "g++")
    failed = [who for who, table in (("fe", front), *others.items()) if table is None]
    if failed and header in excuse.own:
        return [], ""
    if front is None and all(table is None for table in others.values()):
        return [], "unreadable"
    if failed:
        return [Difference(row.label, header, "(the header)", failed[0], "does not read it: " + ", ".join(failed))], ""
    out = compare_unit(row.label, header, front, others, listed, excuse)
    if excuse.wide:
        for who, plain in others.items():
            optimized = readers.compiler(row, header, who, True)
            if optimized is None:
                out.append(Difference(row.label, header, "(the header)", f"{who}-O2", "does not read it with -O2"))
            else:
                out += compare_optimized(row.label, header, who, plain, optimized, listed | refused_in_conditions)
    if header and header not in excuse.own and library_header(row, header) and row.version_macro not in front:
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
          headers: tuple[str, ...] = HEADERS, language: str = "", own: bool = False, wide: bool = False):
    """(differences no entry lists, stale entries, stale unreadable entries, unreadable headers no entry lists, units, runs).
    `wide`: the run of the reference toolchain (both languages, the compilers' own headers, reserved names, -O2)."""
    if language and language not in LANGUAGES:
        raise rt.UsageError(f"--language {language!r}: one of {', '.join(LANGUAGES)}")
    languages = (language,) if language else LANGUAGES if wide else LANGUAGES[:1]
    compilers_own: tuple[str, ...] = ()
    if own or wide:
        compilers_own = own_headers(env)
        if wide:
            compilers_own = tuple(sorted(set(compilers_own) | set(own_headers(env, "CERASTES_CLANG_CXX"))))
    rows: list[Row] = []
    tasks: list[tuple[Row, str, frozenset[str], Excuses, frozenset[str]]] = []
    selected: set[str] = set()
    for one in languages:
        wanted = C_HEADERS + C_ONLY_HEADERS if one == "c23" else headers
        if wide:
            wanted += POSIX_HEADERS
        added = tuple(h for h in compilers_own if h not in wanted)
        excuse = excuses(frozenset(added), wide)
        here = [NONE] + [h for h in wanted + added if re.search(header_filter, h)]
        selected.update(here)
        of_language = [r for r in (make_c_rows(env) if one == "c23" else make_rows(env)) if re.search(row_filter, r.label)]
        rows += of_language
        listed, conditions = closed_list(one), closed_list(one, conditions=True)
        tasks += [(row, header, listed, excuse, conditions) for row in of_language for header in here]
    if not rows:
        raise rt.UsageError(f"no row matches --rows {row_filter!r}")
    with tempfile.TemporaryDirectory(prefix="stdlib-macros-") as tmp:
        readers = Readers(env, Path(tmp))
        with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
            results = list(pool.map(lambda t: check_unit(readers, *t), tasks))
    differences: list[Difference] = []
    unread: list[tuple[str, str]] = []
    for (row, header, *_), (found, state) in zip(tasks, results):
        differences.extend(found)
        if state == "unreadable":
            unread.append((row.label, header))
    unlisted, stale = judge(differences, known, rows)
    new_unread = [(r, h) for r, h in unread if not any(re.search(p, r) and h == u for p, u, _ in unreadable)]
    stale_unread = [e for e in unreadable
                    if any(re.search(e[0], r.label) for r in rows) and e[1] in selected
                    and not any(re.search(e[0], r) and e[1] == h for r, h in unread)]
    # the lists are those of the run that is the default here: a part of it, or more than it, reports no stale entry
    if header_filter or row_filter or language or own:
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
    parser.add_argument("--language", default="", choices=LANGUAGES, help="one language of the run (no stale report)")
    parser.add_argument("--own-headers", action="store_true", help="add the headers of GCC's own directory (no stale report)")
    parser.add_argument("--all", action="store_true", help="print every differing name")
    parser.add_argument("-j", "--jobs", type=int, default=None, help="default CERASTES_JOBS, else half the CPUs")
    args = parser.parse_args(argv)
    env = rt.load_env()
    try:
        rt.require(env, "CERASTES_VERIFY", "CERASTES_FE", "CERASTES_CLANG_CXX", "CERASTES_CXX_LIBRARIES", "EDG_BASE")
        jobs = args.jobs or rt.default_jobs()
        counted = is_reference(env)
        unlisted, stale, stale_unread, new_unread, units, runs = check(env, args.headers, args.rows, jobs,
                                                                       language=args.language, own=args.own_headers,
                                                                       wide=counted)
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
