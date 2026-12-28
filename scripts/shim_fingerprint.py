#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""What cerastes sees through vlibc's shim directory is what the build sees (decision 0083 item 4, "The property, kept by a
check"): after each way of including a header of the C library, cerastes sees what g++ and clang see with only
`-I <vlibc>/include`, plus the contracts.

  shim_fingerprint.py [--vlibc DIR] [--forms REGEX] [--rows REGEX] [--all] [-j N]

Four comparisons, in C23 and C++20, over every C++ library of CERASTES_CXX_LIBRARIES:

  overload     the fingerprint of overloads, declarations and guards (PROBES), the front end against clang and g++;
  type         the type of `&f` of every function that the shim declares again (SHIM_HEADERS), at global scope and in namespace
               std: declared or not, and in C++ with `noexcept` or without (0083 item 4 (e)); in C the exact type by `_Generic`;
  shim-macro   every macro, reserved names included, of the front end with vlibc's two directories against the front end
               without them (a `<vlibc/X>` of the form is `<X>` there);
  public-macro the public macros (not beginning with `_`, or `__cpp_lib_*`) of the front end against clang's and g++'s, both
               directions, values compared as preprocessing tokens.

The forms are each header alone and in pairs, the guards defined first, and every macro of the platform's two headers
taken away by `#pragma push_macro` and `pop_macro` before the include.  The script lists the shim directory and refuses a
header that SHIM_HEADERS has no entry for, and a function declared there that the entry does not name.  Each row says in
the output which compilers it is compared with.

A difference that is not in ALLOWED (with its reason) is red.  An ALLOWED entry that no longer occurs where it should is
red on the reference toolchain (REFERENCE: the one the table was measured with) and only printed elsewhere, where the lists
of other compilers and libraries may lack what this one has.  A reader that does not compile a form, where the others do, is
a difference.  g++ is run over the libstdc++ row of its own major only, and not at all where build/env.sh names none.
`--vlibc DIR` puts DIR/include/vlibc and DIR/include in place of the driver's two vlibc directories (the self-test's faulty
shims); `--forms` and `--rows` run a part and do not report stale entries.  Exit status 0: no difference that is not
allowed; 1: one or more; 2: the check did not run."""

from __future__ import annotations

import argparse
import concurrent.futures
import dataclasses
import itertools
import os
import re
import shutil
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import run_tests as rt  # noqa: E402

TIMEOUT_S = 600

DARWIN = sys.platform == "darwin"
# The reference toolchain of the table: platform, clang's major, g++'s major (ci_toolchains.toml's ubuntu-26.04).
REFERENCE = ("linux", "21", "16")

# Every header of vlibc's shim directory, with the C library functions that it declares again and the type each has in the
# platform's header: (return type, parameters).  A header or a function that is not here is refused (`refuse_unknown`).
SIZE = "__SIZE_TYPE__"
SHIM_HEADERS: dict[str, dict[str, tuple[str, str]]] = {
    "stdlib.h": {"abort": ("void", ""), "exit": ("void", "int"), "_Exit": ("void", "int"), "malloc": ("void*", SIZE),
                 "calloc": ("void*", f"{SIZE}, {SIZE}"), "free": ("void", "void*"), "abs": ("int", "int"),
                 "labs": ("long", "long"), "llabs": ("long long", "long long")},
    "string.h": {"memcpy": ("void*", f"void*, const void*, {SIZE}"), "memset": ("void*", f"void*, int, {SIZE}"),
                 "memcmp": ("int", f"const void*, const void*, {SIZE}"), "strlen": (SIZE, "const char*"),
                 "strcmp": ("int", "const char*, const char*"), "strcpy": ("char*", "char*, const char*"),
                 "strncmp": ("int", f"const char*, const char*, {SIZE}"),
                 "strncpy": ("char*", f"char*, const char*, {SIZE}")},
    "cstdlib": {},
}
FUNCTIONS = {name: sig for functions in SHIM_HEADERS.values() for name, sig in functions.items()}
# A declaration of a function at the start of a line of a shim header; vlibc's own names and reserved helpers are not the
# platform's functions.
DECLARED = re.compile(r"^(?!\s|//|#|\{|\}|extern\b|CERASTES_PURE\b)[^(=;\n]*?\(?(?<![A-Za-z0-9_])([A-Za-z_]\w*)\)?\(", re.M)
# The headers whose plain form declares the functions of a shim header in std; the header itself declares them at global scope.
STD_HEADERS = {"cstdlib": "stdlib.h", "cstring": "string.h"}

# The headers that reach vlibc's shim: the six ways of naming the C headers, and library headers of the C++ library that
# include <stdlib.h> (the advisor's and the planning's forms).
CXX_C_HEADERS = ("stdlib.h", "cstdlib", "vlibc/stdlib.h", "string.h", "cstring", "vlibc/string.h")
CXX_LIBRARY_HEADERS = ("string", "algorithm", "cmath", "array")
C_HEADERS = ("stdlib.h", "vlibc/stdlib.h", "string.h", "vlibc/string.h")

# Each guard of vlibc, with the headers it stands in (or behind).
VLIBC_GUARDS = {"VLIBC_STDLIB_H": ("stdlib.h", "vlibc/stdlib.h", "cstdlib"),
                "VLIBC_STRING_H": ("string.h", "vlibc/string.h", "cstring"),
                "VLIBC_CSTDLIB": ("cstdlib", "stdlib.h")}
# libstdc++'s own macro by which its <cstdlib> passes its <stdlib.h> wrapper; the forwarder sets and unsets it.
PASS_MACRO = "_GLIBCXX_INCLUDE_NEXT_C_HEADERS"
PASS_MACRO_HEADERS = (("cstdlib",), ("stdlib.h",), ("cstdlib", "stdlib.h"), ("stdlib.h", "cstdlib"), ("cmath", "cstdlib"))
# The guards of the platform's two headers, glibc's or Apple's.
STDLIB_GUARD, STRING_GUARD = ("_STDLIB_H_", "_STRING_H_") if DARWIN else ("_STDLIB_H", "_STRING_H")
# The names that the other platform's guards have: a program can define them, and the shim must not take them for this
# platform's (Audit P, N1).  No header here defines them, so `unknown_guards` does not ask for them.
OTHER_STDLIB_GUARD, OTHER_STRING_GUARD = ("_STDLIB_H", "_STRING_H") if DARWIN else ("_STDLIB_H_", "_STRING_H_")
OTHER_GUARDS = {OTHER_STDLIB_GUARD: ("stdlib.h", "vlibc/stdlib.h", "cstdlib"),
                OTHER_STRING_GUARD: ("string.h", "vlibc/string.h", "cstring")}
PLATFORM_GUARDS = {STDLIB_GUARD: ("stdlib.h", "vlibc/stdlib.h", "cstdlib"), STRING_GUARD: ("string.h", "vlibc/string.h", "cstring")}
# The C++ library's guards of the headers in the forms, both libraries.
LIBRARY_GUARD_HEADERS = ("cstdlib", "cstring", "stdlib.h", "string.h", "string", "algorithm", "cmath", "array")


# The pre-definitions taken two at a time, with the headers they are tried on: the guards around <stdlib.h> and around
# <string.h>, with EXIT_FAILURE, which a test of a name in place of the guard's event would pass.
GUARD_PAIRS = ((("_GLIBCXX_CSTDLIB", "_LIBCPP_CSTDLIB", "_GLIBCXX_STDLIB_H", "_LIBCPP_STDLIB_H", STDLIB_GUARD, OTHER_STDLIB_GUARD,
                 "VLIBC_CSTDLIB", "VLIBC_STDLIB_H", PASS_MACRO, "EXIT_FAILURE"), ("cstdlib", "stdlib.h")),
               ((STRING_GUARD, OTHER_STRING_GUARD, "_LIBCPP_STRING_H", "VLIBC_STRING_H", "EXIT_FAILURE"), ("string.h", "cstring")))


def definition(macro: str) -> str:
    return f"#define {macro} 1" if macro == "EXIT_FAILURE" else f"#define {macro}"


def library_guards(header: str) -> list[str]:
    stem = header.upper().replace(".", "_")
    return [f"_GLIBCXX_{stem}", f"_LIBCPP_{stem}"]


# The guards of a header of the platform's or of the C++ library's (question 2130); vlibc's own and the pass-through macro
# are not among them.
GUARD_NAMES = (frozenset(PLATFORM_GUARDS) | frozenset(OTHER_GUARDS)
               | frozenset(g for h in LIBRARY_GUARD_HEADERS for g in library_guards(h)))


def guards_of(form_name: str) -> frozenset[str]:
    return frozenset(m for m in re.findall(r"\bdef (\w+)", form_name) if m in GUARD_NAMES)


@dataclasses.dataclass(frozen=True)
class Form:
    name: str
    lines: tuple[str, ...]
    cxx: bool

    def source(self, without_vlibc: bool = False) -> str:
        text = "".join(line + "\n" for line in self.lines)
        return text.replace("<vlibc/", "<") if without_vlibc else text


def include(header: str) -> str:
    return f"#include <{header}>"


# The header that reads the platform's <stdlib.h> before the macros go, and the header that brings vlibc's after.
TAKEN_FROM_PLATFORM = (("cmath", "cstdlib"), ("cstdlib", "vlibc/stdlib.h"), ("cstring", "vlibc/string.h"))


# What a program does with those names before vlibc's header: glibc's request macros of <stddef.h>, its guard of size_t after
# <stddef.h> was read, and a macro of its own under the name of vlibc's helper.
RESERVED_FIRST = (("#define __need_NULL",), ("#define __need_size_t",), (include("stddef.h"), "#undef _SIZE_T"),
                  ("#define __vlibc_noexcept_as noexcept(false)",))


def forms(cxx: bool) -> list[Form]:
    """Each header alone and in pairs; a later <stddef.h>; each guard of vlibc, the pass-through macro, each platform guard
    (and the other platform's name of it) and each of the C++ library's own guards defined first; two of these at once
    (GUARD_PAIRS).  The forms that take macros away are `take_forms`'."""
    core = CXX_C_HEADERS if cxx else C_HEADERS
    singles = list(core) + (list(CXX_LIBRARY_HEADERS) if cxx else [])
    out: dict[str, tuple[str, ...]] = {}

    def add(lines: list[str]) -> None:
        name = " ".join(line.replace("#include <", "<").replace("#define ", "def ") for line in lines)
        out[name] = tuple(lines)

    for h in singles:
        add([include(h)])
    for a in core:
        for b in core:
            if a != b:
                add([include(a), include(b)])
    if cxx:
        add([include("cmath"), include("cstdlib")])
        add([include("cstdlib"), include("cmath")])
    for h in core:
        add([include(h), include("stddef.h")])
    for guard, headers in VLIBC_GUARDS.items():
        for h in headers:
            if h in singles:
                add([f"#define {guard}", include(h)])
                if h != "stdlib.h" and h.startswith("c"):
                    add([f"#define {guard}", include(h), include("stdlib.h" if h == "cstdlib" else "string.h")])
    if cxx:
        for group in PASS_MACRO_HEADERS:
            add([f"#define {PASS_MACRO}"] + [include(h) for h in group])
        # libstdc++'s <cstdlib> in its freestanding branch, which reads no <stdlib.h>: its guard alone says nothing
        # (the C99 names go too: the front end predeclares ::_Exit, and refuses their declaration there)
        add([include("version"), "#undef _GLIBCXX_HOSTED", "#undef _GLIBCXX_USE_C99_STDLIB", include("cstdlib")])
        # what says that the platform's declarations have an exception specification, taken away between its header and
        # vlibc's: the shim must keep the type all the same
        for taken in (("__THROW",), ("__GLIBC__",), ("__THROW", "__GLIBC__")):
            for first, then in TAKEN_FROM_PLATFORM:
                add([include(first)] + [f"#undef {m}" for m in taken] + [include(then)])
    for guard, headers in (PLATFORM_GUARDS | OTHER_GUARDS).items():
        for h in headers:
            if h in singles:
                add([f"#define {guard}", include(h)])
    if cxx:
        for h in LIBRARY_GUARD_HEADERS:
            for guard in library_guards(h):
                add([f"#define {guard}", include(h)])
    add([definition("EXIT_FAILURE"), include("stdlib.h")])
    # reserved names that vlibc's headers use themselves, set or taken away by the program first (Audit P2)
    # in C++ behind <cmath>, which reads the platform's headers past vlibc's: the platform's header would consume the name
    for h in core:
        for first in RESERVED_FIRST:
            add(([include("cmath")] if cxx else []) + [*first, include(h)])
    for macros, headers in GUARD_PAIRS:
        for count in (1, 2):
            for chosen in itertools.combinations(macros, count):
                # a C program has no C++ library and no <cstdlib>
                if not cxx and any(m.startswith(("_GLIBCXX", "_LIBCPP", "VLIBC_CSTDLIB")) for m in chosen):
                    continue
                for h in headers:
                    if h in singles:
                        add([definition(m) for m in chosen] + [include(h)])
    return [Form(name, lines, cxx) for name, lines in out.items()]


# The includes of a form that takes macros away: the header that reads the platform's (<cmath> reaches <stdlib.h> past the
# shim under libstdc++), and the header that is included after the macros are gone.
TAKE_INCLUDES_CXX = (("cmath", "cstdlib"), ("cmath", "stdlib.h"), ("stdlib.h", "cstdlib"), ("stdlib.h", "stdlib.h"),
                     ("string.h", "string.h"), ("cstring", "string.h"), ("cmath", "string.h"), ("cmath", "cstring"))
TAKE_INCLUDES_C = (("stdlib.h", "stdlib.h"), ("string.h", "string.h"), ("stdlib.h", "string.h"), ("string.h", "stdlib.h"))


def take_forms(macros: list[str], cxx: bool) -> list[Form]:
    """The forms that take macros away (Audit P, F3): `#pragma push_macro` before any of them exists, a header that reads the
    platform's and defines them, `pop_macro`, then the include.  Once with NULL alone, once with every one of `macros`."""
    out = []
    for label, taken in (("NULL", ["NULL"]), ("each", macros)):
        for first, then in TAKE_INCLUDES_CXX if cxx else TAKE_INCLUDES_C:
            lines = [f'#pragma push_macro("{m}")' for m in taken]
            lines.append(include(first))
            lines += [f'#pragma pop_macro("{m}")' for m in taken]
            lines.append(include(then))
            out.append(Form(f"take({label}) <{first}> <{then}>", tuple(lines), cxx))
    return out


# The probes of comparison "overload": name, the C++ condition (C: the macro name), C mode.  Each is one line
# `char (*p_<name>)[1 + <cond>] = 1;` whose error names the array's size.  The dependent requirements answer "false" for a
# name that no header declared, without an error.
C_MACRO_PROBES = (STDLIB_GUARD, STRING_GUARD, "EXIT_FAILURE", "NULL", "offsetof", "unreachable", "RAND_MAX")
CXX_MACRO_PROBES = C_MACRO_PROBES + ("_GLIBCXX_STDLIB_H", "_GLIBCXX_CSTDLIB", "_GLIBCXX_CSTRING", "_LIBCPP_STDLIB_H",
                                     "_LIBCPP_CSTDLIB", "_LIBCPP_STRING_H", "_LIBCPP_CSTRING", PASS_MACRO)
CXX_CONCEPTS = """template<class T> constexpr bool abs_same = requires(T x) { requires sizeof(abs(x)) == sizeof(T); };
template<class T> constexpr bool div_wide = requires(T x) { requires sizeof(div(x, x)) == 2 * sizeof(T); };
template<class T> constexpr bool has_exit = requires(T x) { exit(x); };
template<class T> constexpr bool has_Exit = requires(T x) { _Exit(x); };
template<class T> constexpr bool has_malloc = requires(T x) { malloc(x); };
template<class T> constexpr bool has_free = requires(T x) { free(x); };
template<class T> constexpr bool has_atoi = requires(T x) { atoi(x); };
template<class T> constexpr bool has_strlen = requires(T x) { strlen(x); };
template<class T> constexpr bool has_memcpy = requires(T x) { memcpy(x, x, 1); };
template<class T> constexpr bool const_strchr = requires(T x) { requires __is_same(decltype(strchr(x, 0)), T); };
template<class T> constexpr bool const_memchr = requires(T x) { requires __is_same(decltype(memchr(x, 0, 1)), T); };
namespace shim_probe_fallback { struct size_t; struct nullptr_t; struct ptrdiff_t; struct max_align_t; struct div_t; }
using namespace shim_probe_fallback;
"""
CXX_TYPES = ("size_t", "nullptr_t", "ptrdiff_t", "max_align_t", "div_t")
CXX_PROBES = (("abs_long", "abs_same<long>"), ("abs_llong", "abs_same<long long>"), ("abs_double", "abs_same<double>"),
              ("div_long", "div_wide<long>"), ("exit", "has_exit<int>"), ("_Exit", "has_Exit<int>"), ("malloc", "has_malloc<decltype(sizeof 0)>"),
              ("free", "has_free<void*>"), ("atoi", "has_atoi<const char*>"), ("strlen", "has_strlen<const char*>"),
              ("memcpy", "has_memcpy<char*>"), ("strchr_const", "const_strchr<const char*>"),
              ("memchr_const", "const_memchr<const void*>"))


def type_probes(cxx: bool) -> tuple[list[str], list[tuple[str, str]]]:
    """The declarations and the probes of comparison "type": (name, condition), the name "fn_<f>" or "fn_std_<f>".  The
    value is 0 where `f` is not declared (the reader's error on that line says so, `undeclared`); in C++ 1 without `noexcept`
    and 2 with it, in C 1 for the exact type and 2 for another."""
    if not cxx:
        return [], [(f"fn_{f}", f"_Generic(&{f}, {r} (*)({p or 'void'}): 1, default: 2)") for f, (r, p) in FUNCTIONS.items()]
    decls = ["namespace std {}"]
    for f, (r, p) in FUNCTIONS.items():
        # the two second parameters rank the candidates: clang counts a `noreturn` attribute in the type, and two
        # candidates that both drop it would be ambiguous
        decls += [f"char (&shim_k_{f}({r} (*)({p}) noexcept, int))[3];", f"char (&shim_k_{f}({r} (*)({p}), long))[2];"]
    probes = [(f"fn_{f}", f"sizeof(shim_k_{f}(&::{f}, 0)) - 1") for f in FUNCTIONS]
    probes += [(f"fn_std_{f}", f"sizeof(shim_k_{f}(&std::{f}, 0)) - 1") for f in FUNCTIONS]
    return decls, probes


def probe_source(form: Form, first: tuple[str, ...] = ()) -> tuple[str, dict[int, str]]:
    """The lines `first`, the form's text and the probes; and the probe of each line."""
    lines = list(first) + form.source().splitlines()
    macros = CXX_MACRO_PROBES if form.cxx else C_MACRO_PROBES
    for m in macros:
        lines += [f"#ifdef {m}", f"#define HAS_{m} 1", "#else", f"#define HAS_{m} 0", "#endif"]
    if form.cxx:
        lines += CXX_CONCEPTS.splitlines()
    at: dict[int, str] = {}
    probes = [(f"def_{m}", f"HAS_{m}") for m in macros]
    if form.cxx:
        probes += list(CXX_PROBES)
        probes += [(f"type_{t}", f"!__is_same(::{t}, ::shim_probe_fallback::{t})") for t in CXX_TYPES]
    decls, fn_probes = type_probes(form.cxx)
    lines += decls
    probes += fn_probes
    for name, cond in probes:
        lines.append(f"char (*p_{name})[1 + ({cond})] = 1;")
        at[len(lines)] = name
    return "\n".join(lines) + "\n", at


@dataclasses.dataclass(frozen=True)
class Row:
    name: str
    cxx: bool
    words: tuple[str, ...]  # the front end's, with vlibc
    clang: tuple[str, ...]
    gcc: tuple[str, ...] | None  # None: no g++ over this library
    major: str = ""  # of the C++ library; C: none


@dataclasses.dataclass
class Result:
    ok: bool
    value: object = None
    error: str = ""


ERROR_LINE = re.compile(r'(?:^"[^"\n]*", line (\d+): (?:catastrophic )?error|^[^\n:]+:(\d+):\d+: (?:fatal )?error)([^\n]*)', re.M)
ARRAY = re.compile(r"\(\*\)\s*\[(\d+)\]")


# What the three readers say of a name that is not declared, at global scope, in std and in C.
UNDECLARED = (r'the global scope has no "{f}"', r'namespace "std" has no member "{f}"', r'identifier "{f}" is undefined',
              r"no member named '{f}' in (the global namespace|namespace 'std')",
              r"undeclared (identifier|library function) '{f}'", r"['‘](::)?{f}['’] (has not been declared|undeclared)",
              r"['‘]{f}['’] is not a member of ['‘]std['’]", r"built-in function ['‘]{f}['’] must be directly called",
              # clang's name for libc++'s `using ::f _LIBCPP_USING_IF_EXISTS` of a name that no header declared
              r"reference to unresolved using declaration")


def undeclared(name: str) -> re.Pattern:
    """An error that says that the function `name` of a type probe is not declared."""
    return re.compile("|".join(p.replace("{f}", re.escape(name)) for p in UNDECLARED))


def parse_probes(text: str, at: dict[int, str]) -> Result:
    """The value of every probe line from the errors; any other error, or a probe without one, fails the reader.  A type
    probe's line with an error that names its function as undeclared is 0, whatever else it says (clang declares a library
    function itself and goes on)."""
    values: dict[str, int] = {}
    absent: set[int] = set()
    for m in ERROR_LINE.finditer(text):
        line = int(m.group(1) or m.group(2))
        if at.get(line, "").startswith("fn_") and undeclared(at[line].removeprefix("fn_").removeprefix("std_")).search(m.group(3)):
            absent.add(line)
            values[at[line]] = 0
    for m in ERROR_LINE.finditer(text):
        line = int(m.group(1) or m.group(2))
        if line in absent:
            continue
        size = ARRAY.search(m.group(3))
        if line not in at or size is None:
            return Result(False, error=m.group(0).strip()[:200])
        values[at[line]] = int(size.group(1)) - 1
    if len(values) != len(at):
        missing = [n for n in at.values() if n not in values]
        return Result(False, error=f"no answer for the probes {missing[:4]}; {text.strip()[:200]}")
    return Result(True, value=values)


TOKEN = re.compile(r'(?:u8|[uUL])?"(?:\\.|[^"\\])*"|(?:u8|[uUL])?\'(?:\\.|[^\'\\])*\'|\.?\d(?:[eEpP][+-]|\'?[A-Za-z0-9_.])*'
                   r'|[A-Za-z_$][A-Za-z0-9_$]*|<<=|>>=|<=>|->\*|\.\.\.|##|::|->|\+\+|--|<<|>>|<=|>=|==|!=|&&|\|\||[+\-*/%&|^]=|\.\*|\S')
DEFINE = re.compile(r"#define ([A-Za-z_$][A-Za-z0-9_$]*)(\(([^)]*)\))?(?: (.*))?$")


def parse_macros(text: str) -> dict[str, tuple]:
    macros: dict[str, tuple] = {}
    for line in text.split("\n"):
        m = DEFINE.match(line)
        if m:
            params = None if m.group(2) is None else tuple(p.strip().replace("__VA_ARGS__...", "...") for p in m.group(3).split(","))
            macros[m.group(1)] = (params, tuple(TOKEN.findall(m.group(4) or "")))
    return macros


def public(name: str) -> bool:
    return not name.startswith("_") or name.startswith("__cpp_lib_")


class Readers:
    def __init__(self, env: dict[str, str], tmp: Path, vlibc: Path, ordinary_include: str, fortify: bool = False):
        self.env, self.tmp, self.vlibc, self.include = env, tmp, vlibc, ordinary_include
        self.count = 0
        # macOS: the driver's -D_FORTIFY_SOURCE=0, which cerastes-fe refuses on its command line, as the first line of the
        # front end's source; the compilers get an empty line, so that the probes' lines agree
        self.first_front = ("#define _FORTIFY_SOURCE 0",) if fortify else ()
        self.first_compiler = ("",) if fortify else ()

    def run(self, cmd: list[str], source: str, name: str) -> tuple[int, str, str]:
        directory = Path(tempfile.mkdtemp(dir=self.tmp))
        (directory / name).write_text(source)
        proc = rt.run_in_group([*cmd, name], self.env, TIMEOUT_S, cwd=directory, text=True)
        shutil.rmtree(directory, ignore_errors=True)
        self.count += 1
        return proc.returncode, proc.stdout, proc.stderr

    def front_macros(self, row: Row, form: Form, without: bool) -> Result:
        words = [w for w in row.words if not (without and w in (f"-I{self.vlibc / 'include' / 'vlibc'}",
                                                               f"-I{self.vlibc / 'include'}"))]
        source = "".join(line + "\n" for line in self.first_front) + form.source(without)
        rc, out, err = self.run([self.env["CERASTES_FE"], *words, "--list_macros"], source, suffix(form))
        if rc != 0:
            return Result(False, error=first_error(out + err))
        return Result(True, value=parse_macros(out))

    def front_probes(self, row: Row, form: Form) -> Result:
        source, at = probe_source(form, self.first_front)
        _rc, out, err = self.run([self.env["CERASTES_FE"], *row.words, "--error_limit=1000"], source, suffix(form))
        return parse_probes(out + err, at)

    def compiler(self, row: Row, form: Form, which: str) -> list[str]:
        std = "-std=c++20" if form.cxx else "-std=c23"
        flags = row.clang if which == "clang" else row.gcc
        key = ("CERASTES_CLANG_" if which == "clang" else "CERASTES_GCC_") + ("CXX" if form.cxx else "CC")
        return [self.env[key], std, *flags, "-I", self.include, "-I", str(self.vlibc / "include")]

    def compiler_macros(self, row: Row, form: Form, which: str) -> Result:
        source = "".join(line + "\n" for line in self.first_compiler) + form.source()
        rc, out, err = self.run([*self.compiler(row, form, which), "-dM", "-E"], source, suffix(form))
        if rc != 0:
            return Result(False, error=first_error(out + err))
        return Result(True, value=parse_macros(out))

    def compiler_probes(self, row: Row, form: Form, which: str) -> Result:
        source, at = probe_source(form, self.first_compiler)
        limit = ["-ferror-limit=0"] if which == "clang" else []
        _rc, out, err = self.run([*self.compiler(row, form, which), *limit, "-fsyntax-only"], source, suffix(form))
        return parse_probes(out + err, at)


def suffix(form: Form) -> str:
    return "t.cpp" if form.cxx else "t.c"


def first_error(text: str) -> str:
    m = ERROR_LINE.search(text)
    return (m.group(0) if m else text.strip().split("\n")[0] if text.strip() else "no message").strip()[:200]


@dataclasses.dataclass(frozen=True)
class Difference:
    check: str  # "overload", "type", "shim-macro", "public-macro", "reader", "guard"
    row: str
    form: str
    name: str
    detail: str
    major: str = ""


@dataclasses.dataclass(frozen=True)
class Allowed:
    """One difference that the record states, by its check, names, rows and forms (regular expressions, searched).  With
    `guards`, only in a form that predefines these guards: a form with more of them is covered too, and only a form with
    exactly these counts as the entry's occurrence."""
    check: str
    name: str
    reason: str
    form: str = ""
    row: str = ""
    detail: str = ""
    guards: frozenset[str] = frozenset()
    platform: str = ""  # "linux": covers nothing elsewhere
    major: str = ""  # of the row's C++ library

    def covers(self, d: Difference) -> bool:
        return (self.check == d.check and re.fullmatch(self.name, d.name) is not None and re.search(self.form, d.form) is not None
                and re.search(self.row, d.row) is not None and re.search(self.detail, d.detail) is not None
                and self.guards <= guards_of(d.form) and (not self.platform or sys.platform.startswith(self.platform))
                and (not self.major or self.major == d.major))

    def used_by(self, d: Difference) -> bool:
        return not self.guards or self.guards == guards_of(d.form)

    def expected_in(self, row: Row, form: Form) -> bool:
        """Whether a run of this form over this row could show the difference."""
        return (re.search(self.row, row.name) is not None and re.search(self.form, form.name) is not None
                and (not self.guards or self.guards == guards_of(form.name)) and (not self.major or self.major == row.major))


FRONT_END_ONLY = r"^only the front end"
OWN_NAMES = r"(CERASTES|cerastes|VLIBC)_\w*"
# The one reason of every leak under a predefined guard.
Q2130 = ("question 2130 (0083 item 4 (c)): under a guard of the platform's or the C++ library's header that the program "
         "defined itself, what the shim declares or brings itself is in no build")
# What leaks, listed for each guard (or pair of guards) and each family of rows: the names of the fingerprint that only the
# front end has, of the public macros that only the front end has, and of the macros that only vlibc's directories bring.
ROW_FAMILIES = {"C": r"^C$", "libstdc++": r"^libstdc", "libc++": r"^libc\+\+$"}
LEAK_DETAIL = {"overload": r"^front end 1", "type": r"^front end [12], (clang|g\+\+) 0$", "public-macro": FRONT_END_ONLY,
               "shim-macro": r"^only with vlibc"}
# Under these two guards libc++'s <stddef.h>, which the shim includes, brings what <__config> and <features.h> define:
# several hundred reserved names that another version of libc++ or glibc has otherwise.  They are one name here
# (shim_macros).  (The wrapper's guard alone keeps the platform's header unread, and the shim then adds nothing.)
OF_STDDEF = "(of <stddef.h>)"
COLLAPSING_GUARDS = frozenset({"_LIBCPP_STRING_H", STRING_GUARD})
# listed by their own names all the same: ordinary code tests the first two (0011 does not refuse __GLIBC__)
NOT_COLLAPSED = frozenset({"__GLIBC__", "__GLIBC_MINOR__", "_SIZE_T", "_LIBCPP_STDDEF_H"})
LEAKS: tuple[tuple[tuple[str, ...], str, str, str], ...] = (
    (("_STDLIB_H",), "C", "shim-macro", "_SIZE_T"),
    (("_STDLIB_H",), "C", "type", "abort abs calloc exit free labs llabs malloc"),
    (("_STDLIB_H",), "libstdc++", "overload", "exit free malloc type_size_t"),
    (("_STDLIB_H",), "libstdc++", "shim-macro", "_SIZE_T"),
    (("_STDLIB_H",), "libstdc++", "type", "_Exit abort abs calloc exit free labs llabs malloc"),
    (("_STRING_H",), "C", "shim-macro", "_SIZE_T"),
    (("_STRING_H",), "C", "type", "memcmp memcpy memset strcmp strcpy strlen strncmp strncpy"),
    (("_STRING_H",), "libstdc++", "overload", "memcpy strlen type_size_t"),
    (("_STRING_H",), "libstdc++", "shim-macro", "_SIZE_T"),
    (("_STRING_H",), "libstdc++", "type", "memcmp memcpy memset strcmp strcpy strlen strncmp strncpy"),
    (("_LIBCPP_STDLIB_H", "_STDLIB_H"), "libc++", "overload", "_Exit exit free malloc type_nullptr_t type_size_t"),
    (("_LIBCPP_STDLIB_H", "_STDLIB_H"), "libc++", "shim-macro", "_LIBCPP_STDDEF_H _SIZE_T"),
    (("_LIBCPP_STDLIB_H", "_STDLIB_H"), "libc++", "type",
     "_Exit abort abs calloc exit free labs llabs malloc std::_Exit std::abort std::abs std::calloc "
     "std::exit std::free std::labs std::llabs std::malloc"),
    (("_LIBCPP_STRING_H", "_STRING_H"), "libc++", "overload", "memcpy strlen type_nullptr_t type_size_t"),
    (("_LIBCPP_STRING_H", "_STRING_H"), "libc++", "shim-macro", "_LIBCPP_STDDEF_H _SIZE_T __GLIBC_MINOR__ __GLIBC__"),
    (("_LIBCPP_STRING_H", "_STRING_H"), "libc++", "type",
     "memcmp memcpy memset std::memcmp std::memcpy std::memset std::strcmp std::strcpy std::strlen "
     "std::strncmp std::strncpy strcmp strcpy strlen strncmp strncpy"),
)


Q2148 = "question 2148 (0083 item 4 (e)), stated"
NO_STDLIB = r"^(?!.*<(vlibc/)?c?stdlib(\.h)?>)"
PREDECLARED = "the front end predeclares ::_Exit (no build reads a declaration of it in this form)"


def leak_entries() -> list[Allowed]:
    return [Allowed(check, re.escape(name), Q2130, row=ROW_FAMILIES[family], detail=LEAK_DETAIL[check], guards=frozenset(guards))
            for guards, family, check, names in LEAKS for name in names.split()]


ALLOWED: tuple[Allowed, ...] = (
    Allowed("public-macro", OWN_NAMES, "the names of <cerastes.h>, which the shim includes for its contracts, and vlibc's guards "
                                       "(0083 item 4 (iii) and item 10); beside <vlibc/...> the compilers have them too, where "
                                       "they expand to nothing", detail=r"^(only the front end|another text)"),
    Allowed("shim-macro", OWN_NAMES, "the names of <cerastes.h> and vlibc's guards (0083 item 4 (ii))", detail=r"^only with vlibc"),
    *(Allowed("public-macro", name, "the front end predefines it in every mode, clang and g++ in a GNU mode only "
                                    "(0083 item 4 (iii))", detail=FRONT_END_ONLY, platform="linux") for name in ("linux", "unix")),
    *(Allowed("public-macro", name, "g++ alone predefines it (0083 item 7; question 2137)", row=r"^libstdc", detail=r"^only g\+\+")
      for name in ("__cpp_lib_is_layout_compatible", "__cpp_lib_is_pointer_interconvertible")),
    Allowed("public-macro", "__cpp_lib_modules", "libstdc++'s <version> builds it from __cpp_modules, which only the front end "
                                                 "predefines (0083 item 7; question 2137)", form=r"<version>", row=r"^libstdc",
            detail=FRONT_END_ONLY),
    Allowed("public-macro", r"\w*[Ff]128\w*", "g++ 14's <math.h> over libstdc++ 14 alone has the f128 names (0083 item 7)",
            row=r"^libstdc", detail=r"^only g\+\+", major="14"),
    Allowed("public-macro", "offsetof", "g++ reads its own <stddef.h>, the front end clang's: another text (0083 item 7)",
            form=r"<stddef\.h>|<string>", row=r"^(C|libstdc)", detail=r"^another text \(g\+\+\)"),
    Allowed("public-macro", "unreachable", "g++ reads its own <stddef.h>, the front end clang's: another text (0083 item 7)",
            form=r"<stddef\.h>", row=r"^C$", detail=r"^another text \(g\+\+\)"),
    Allowed("overload", "type_nullptr_t", "g++'s <stddef.h> declares ::nullptr_t, clang's, which the front end reads, does not",
            form=r"<stddef\.h>|<string>", row=r"^libstdc", detail=r"g\+\+ 1$"),
    # the front end predeclares ::_Exit: only where no build reads a declaration of it, in the forms that include no stdlib
    # header or pass it by with a guard, and only the global name
    *(Allowed(check, "_Exit", PREDECLARED, form=form, row=row, detail=r"^front end 1, (clang|g\+\+) 0$")
      for check, row, form in (
          ("type", r"^C$", NO_STDLIB + r"|\bdef _STDLIB_H "),
          *((check, r"^lib", NO_STDLIB + r"|\bdef (_GLIBCXX_CSTDLIB|_LIBCPP_CSTDLIB|_GLIBCXX_STDLIB_H) "
                                         r"|\bdef _STDLIB_H def _GLIBCXX_INCLUDE_NEXT_C_HEADERS |#undef _GLIBCXX_USE_C99_STDLIB")
            for check in ("overload", "type")))),
    Allowed("reader", "no reader", "glibc's <stdlib.h>, first read after __THROW is taken away, does not compile: no build, "
                                   "nothing to compare", form=r"#undef __THROW ", row=r"^libc\+\+$"),
    Allowed("reader", "no reader", "the libraries' own headers do not compile when the program defines a guard of the platform's "
                                   "header: no build, nothing to compare", form=rf"\bdef ({STDLIB_GUARD}|{STRING_GUARD}) ",
            row=r"^lib"),
    Allowed("reader", "no reader", "libstdc++'s <stdlib.h> wrapper does not compile when the program defines _GLIBCXX_CSTDLIB: "
                                   "no build, nothing to compare", form=r"\bdef _GLIBCXX_CSTDLIB .*<stdlib\.h>", row=r"^libstdc"),
    Allowed("shim-macro", re.escape(OF_STDDEF), Q2130, form=r"<string\.h>", row=r"^libc\+\+$", detail=r"^only with vlibc",
            guards=COLLAPSING_GUARDS),
    # behind <cmath> the platform's header has been read and the program's name stays for vlibc's: its include of <stddef.h>
    # consumes a request macro, or defines size_t's guard again
    *(Allowed("shim-macro", name, Q2148, row=r"^libstdc", detail=detail,
              form=rf"^<cmath> {before} <(cstdlib|stdlib\.h|vlibc/stdlib\.h)>$")
      for name, before, detail in (("_SIZE_T", r"<stddef\.h> #undef _SIZE_T", r"^only with vlibc$"),
                                   ("__need_NULL", "def __need_NULL", r"^only without vlibc$"),
                                   ("__need_size_t", "def __need_size_t", r"^only without vlibc$"))),
    *leak_entries(),
)


def fails_in_a_header(error: str) -> bool:
    """Whether the reader's first error stands in a header, not in the form's own file or for want of a probe's answer."""
    return not (error.startswith(('"t.', "t.", "no answer")))


def stddef_reference(readers: Readers, row: Row, form: Form) -> Result:
    """The macros of what the shim's <string.h> includes itself, under the form's own definitions and without vlibc."""
    lines = tuple(line for line in form.lines if line.startswith("#define")) + ("#define __need_size_t", include("stddef.h"))
    return readers.front_macros(row, Form(form.name, lines, form.cxx), without=True)


def shim_macros(readers: Readers, row: Row, form: Form, with_vlibc: dict, without: dict) -> list[tuple[str, str]]:
    """Comparison "shim-macro": (name, detail) of every difference."""
    found = []
    for name in sorted(set(with_vlibc) | set(without)):
        a, b = with_vlibc.get(name), without.get(name)
        if a != b:
            found.append((name, "only with vlibc" if b is None else "only without vlibc" if a is None else "another text"))
    # not where vlibc's guard, defined by the program, keeps the shim from including anything
    if not (row.name == "libc++" and COLLAPSING_GUARDS <= guards_of(form.name) and include("string.h") in form.lines
            and definition("VLIBC_STRING_H") not in form.lines):
        return found
    reference = stddef_reference(readers, row, form)
    if not reference.ok:
        return found + [(OF_STDDEF, f"the reference unit does not preprocess: {reference.error}")]
    # one name for the reserved names that <stddef.h> alone brings, with the same definition
    collapsed = {name for name, detail in found
                 if detail == "only with vlibc" and not public(name) and name not in NOT_COLLAPSED
                 and reference.value.get(name) == with_vlibc[name]}
    found = [(name, detail) for name, detail in found if name not in collapsed]
    if collapsed:
        found.append((OF_STDDEF, "only with vlibc"))
    # and the other direction: all of them must be there, or what leaks has changed
    missing = sorted(name for name in set(reference.value) - set(without) if name not in with_vlibc)
    found += [(name, "of <stddef.h> and not with vlibc") for name in missing]
    return found


def refuse_unknown(vlibc: Path) -> None:
    """The shim directory is listed: a file that SHIM_HEADERS has no entry for is refused, and so is a function that a header
    there declares and its entry does not name, since no probe would ask for its type (Audit P, F5)."""
    shim = vlibc / "include" / "vlibc"
    if not shim.is_dir():
        raise rt.UsageError(f"{vlibc} is not a vlibc source tree")
    for path in sorted(p for p in shim.rglob("*") if not p.is_dir()):
        name = str(path.relative_to(shim))
        if name not in SHIM_HEADERS:
            raise rt.UsageError(f"{path}: a header of vlibc's shim directory that the script has no entry for (SHIM_HEADERS)")
        unknown = sorted(f for f in set(DECLARED.findall(path.read_text())) - set(SHIM_HEADERS[name])
                         if not f.startswith(("vlibc_", "__")))
        if unknown:
            raise rt.UsageError(f"{path} declares {', '.join(unknown)}, for which the script has no type probe (SHIM_HEADERS)")


def dead_probes(form: Form, values: dict) -> list[str]:
    """The functions that a plain form `<header>` of the shim's (or its C++ name) must declare and the front end's probe says
    are not there: a probe that answers "not declared" for every reader would compare nothing."""
    if len(form.lines) != 1:
        return []
    header = form.lines[0].removeprefix("#include <").removesuffix(">")
    if header in SHIM_HEADERS:
        return [f for f in SHIM_HEADERS[header] if not values.get(f"fn_{f}")]
    if header in STD_HEADERS:
        return [f"std::{f}" for f in SHIM_HEADERS[STD_HEADERS[header]] if not values.get(f"fn_std_{f}")]
    return []


def compare_form(readers: Readers, row: Row, form: Form) -> list[Difference]:
    out: list[Difference] = []
    compilers = ["clang"] + (["g++"] if row.gcc is not None else [])
    which = {"clang": "clang", "g++": "gcc"}

    def differ(check: str, name: str, detail: str) -> None:
        out.append(Difference(check, row.name, form.name, name, detail, row.major))

    probes = {"front end": readers.front_probes(row, form)}
    for c in compilers:
        probes[c] = readers.compiler_probes(row, form, which[c])
    failed = [n for n, r in probes.items() if not r.ok]
    if failed and len(failed) != len(probes):
        for n in failed:
            differ("reader", n, probes[n].error)
    for c in compilers:
        fe, other = probes["front end"], probes[c]
        if fe.ok and other.ok:
            for name, value in fe.value.items():
                if other.value[name] != value:
                    if name.startswith("fn_"):
                        differ("type", name[3:].replace("std_", "std::", 1) if name.startswith("fn_std_") else name[3:],
                               f"front end {value}, {c} {other.value[name]}")
                    else:
                        differ("overload", name, f"front end {value}, {c} {other.value[name]}")
    if failed and len(failed) == len(probes):
        errors = "; ".join(f"{n}: {probes[n].error}" for n in failed)[:300]
        if all(fails_in_a_header(probes[n].error) for n in failed):
            # no build: nothing can be verified, so there is nothing to compare
            differ("reader", "no reader", errors)
            return out
        differ("reader", "probes", errors)
    if probes["front end"].ok:
        for name in dead_probes(form, probes["front end"].value):
            differ("type", name, "the probe finds no declaration in the plain form")

    with_vlibc = readers.front_macros(row, form, without=False)
    without = readers.front_macros(row, form, without=True)
    if not with_vlibc.ok or not without.ok:
        if with_vlibc.ok != without.ok:
            differ("reader", "front end macros", f"with vlibc: {with_vlibc.error or 'ok'}; without: {without.error or 'ok'}")
    else:
        for name, detail in shim_macros(readers, row, form, with_vlibc.value, without.value):
            differ("shim-macro", name, detail)
    for c in compilers:
        theirs = readers.compiler_macros(row, form, which[c])
        if not with_vlibc.ok or not theirs.ok:
            if with_vlibc.ok != theirs.ok:
                differ("reader", f"{c} macros", f"front end: {with_vlibc.error or 'ok'}; {c}: {theirs.error or 'ok'}")
            continue
        for name in sorted(set(with_vlibc.value) | set(theirs.value)):
            if not public(name):
                continue
            a, b = with_vlibc.value.get(name), theirs.value.get(name)
            if a != b:
                detail = f"only the front end ({c})" if b is None else f"only {c}" if a is None else f"another text ({c})"
                differ("public-macro", name, detail)
    return out


def unknown_guards(readers: Readers, rows: list[Row]) -> list[Difference]:
    """A platform guard that no row's header defines: the forms that predefine it would test nothing."""
    out = []
    for guard, headers in PLATFORM_GUARDS.items():
        form = lambda row: Form("", (include(headers[0]),), row.cxx)
        results = [readers.front_macros(row, form(row), without=True) for row in rows]
        if not any(r.ok and guard in r.value for r in results):
            out.append(Difference("guard", "", "", guard, f"<{headers[0]}> defines it in no row"))
    return out


def gcc_major(env: dict[str, str]) -> str:
    """The major of build/env.sh's g++, "" where it names none."""
    if not env.get("CERASTES_GCC_CXX") or not env.get("CERASTES_GCC_CC"):
        return ""
    return major_of(env, env["CERASTES_GCC_CXX"])


def major_of(env: dict[str, str], compiler: str) -> str:
    proc = rt.run_in_group([compiler, "-dumpversion"], env, TIMEOUT_S, text=True)
    return proc.stdout.strip().split(".")[0]


def is_reference(env: dict[str, str]) -> bool:
    return (sys.platform, major_of(env, env["CERASTES_CLANG_CXX"]), gcc_major(env)) == REFERENCE


def rows_of(env: dict[str, str], mode: str, gcc: str) -> list[tuple[str, tuple[str, ...], tuple[str, ...], tuple[str, ...] | None, str]]:
    """The rows of one language: name, front end words, clang flags, g++ flags (None where g++ has another library, or there
    is none), the library's major."""
    libraries = env.get("CERASTES_CXX_LIBRARIES", "").split() if mode == "c++20" else [""]
    if not libraries:
        raise rt.UsageError("CERASTES_CXX_LIBRARIES is empty; run scripts/bootstrap.sh")
    out = []
    for library in libraries:
        words = driver_words(env, mode, library)
        if not library:
            out.append(("C", words, (), () if gcc else None, ""))
            continue
        key = "CERASTES_CXX_LIBRARY_" + library.replace("+", "X").replace("-", "_").upper() + "_"
        major = env.get(key + "MAJOR", "")
        if library == "libc++":
            out.append((library, words, () if DARWIN else ("-stdlib=libc++",), None, major))
        else:
            clang = ("-stdlib=libstdc++", f"--gcc-install-dir={env[key + 'GCC_INSTALL_DIR']}")
            out.append((library, words, clang, () if major == gcc else None, major))
    return out


def driver_words(env: dict[str, str], mode: str, library: str) -> tuple[str, ...]:
    cmd = [env["CERASTES_VERIFY"], "--cerastes_print_edg_command", mode] + ([f"--stdlib={library}"] if library else [])
    proc = rt.run_in_group(cmd, env, TIMEOUT_S, text=True)
    if proc.returncode != 0:
        raise rt.UsageError(f"{' '.join(cmd)} failed: {proc.stdout}{proc.stderr}")
    # cerastes-fe defines __CERASTES__ itself and refuses a -D of it
    return tuple(w for w in proc.stdout.split("\n") if w and not w.startswith("-D__CERASTES__"))


FORTIFY_WORD = "-D_FORTIFY_SOURCE=0"


def vlibc_words(words: tuple[str, ...]) -> tuple[str, str]:
    """The driver's two vlibc words: its first two `-I`, the shim directory and then include/."""
    dirs = [w for w in words if w.startswith("-I")][:2]
    if len(dirs) != 2 or Path(dirs[0][2:]) != Path(dirs[1][2:]) / "vlibc":
        raise rt.UsageError(f"the driver's first two -I words are not vlibc's two directories: {dirs}")
    return dirs[0], dirs[1]


def make_rows(env: dict[str, str], vlibc: Path | None) -> tuple[list[Row], Path, bool]:
    """The rows, the vlibc tree they read, and whether the driver's words hold FORTIFY_WORD (macOS)."""
    out: list[Row] = []
    used: Path | None = vlibc
    fortify = False
    gcc = gcc_major(env)
    if not gcc:
        print("shim_fingerprint: build/env.sh names no g++: the front end is compared with clang only")
    for mode in ("c++20", "c23"):
        for name, words, clang, gcc_flags, major in rows_of(env, mode, gcc):
            shim, inc = vlibc_words(words)
            if used is None:
                used = Path(inc[2:]).parent
            replaced = {shim: f"-I{used / 'include' / 'vlibc'}", inc: f"-I{used / 'include'}"}
            fortify = fortify or FORTIFY_WORD in words
            words = tuple(replaced.get(w, w) for w in words if w != FORTIFY_WORD)
            out.append(Row(name, mode == "c++20", words, clang, gcc_flags, major))
    return out, used, fortify


def platform_macros(readers: Readers, row: Row) -> list[str]:
    """The public macros that the platform's <stdlib.h> and <string.h> define over this row, without vlibc."""
    def macros(*lines: str) -> dict:
        result = readers.front_macros(row, Form("", lines, row.cxx), without=True)
        if not result.ok:
            raise rt.UsageError(f"the platform's headers do not preprocess over {row.name}: {result.error}")
        return result.value

    names = sorted(n for n in set(macros(include("stdlib.h"), include("string.h"))) - set(macros()) if public(n))
    if "NULL" not in names:
        raise rt.UsageError(f"over {row.name} <stdlib.h> and <string.h> define no NULL: the macros taken away would be none")
    return names


def describe(env: dict[str, str], row: Row) -> str:
    """Which compilers the front end is compared with over this row (Audit P, N2)."""
    key = "CXX" if row.cxx else "CC"
    clang = " ".join([Path(env.get("CERASTES_CLANG_" + key, "clang")).name, *row.clang])
    if row.gcc is not None:
        other = f"and {Path(env.get('CERASTES_GCC_' + key, 'g++')).name}"
    else:
        other = f"not with g++ (build/env.sh's g++ is over another library{'' if row.cxx else ' or none'})"
    return f"shim_fingerprint: row {row.name}{' ' + row.major if row.major else ''}: compared with {clang}, {other}"


def check(env: dict[str, str], vlibc: Path | None, form_filter: str, row_filter: str, jobs: int,
          allowed: tuple[Allowed, ...]) -> tuple[list[Difference], list[Allowed], int, int]:
    """(differences that no entry allows, entries that no difference used, forms compared, tool runs)."""
    rows, used_vlibc, fortify = make_rows(env, vlibc)
    refuse_unknown(used_vlibc)
    rows = [r for r in rows if re.search(row_filter, r.name)]
    whole = not form_filter and not row_filter
    differences: list[Difference] = []
    with tempfile.TemporaryDirectory(prefix="cerastes-shim-") as tmp:
        readers = Readers(env, Path(tmp), used_vlibc, env["CERASTES_INCLUDE_DIR"], fortify)
        tasks = [(row, form) for row in rows for form in forms(row.cxx) + take_forms(platform_macros(readers, row), row.cxx)
                 if re.search(form_filter, form.name)]
        if not tasks:
            raise rt.UsageError("no form and row match the filters")
        for row in rows:
            print(describe(env, row))
        with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
            futures = [pool.submit(compare_form, readers, row, form) for row, form in tasks]
            for f in futures:
                differences += f.result()
        if whole:
            differences += unknown_guards(readers, rows)
    used = set()
    unallowed = []
    for d in differences:
        entries = [a for a in allowed if a.covers(d)]
        if entries:
            used.update(a for a in entries if a.used_by(d))
        else:
            unallowed.append(d)
    stale = []
    if whole:
        stale = [a for a in allowed if a not in used and (not a.platform or sys.platform.startswith(a.platform))
                 and any(a.expected_in(r, f) for r, f in tasks)]
    return unallowed, stale, len(tasks), readers.count


def report(unallowed: list[Difference], stale: list[Allowed], every_name: bool = False) -> None:
    # one line for the names that differ alike: the same comparison and detail, in the same forms and rows
    per_name: dict[tuple[str, str, str], list[Difference]] = {}
    for d in unallowed:
        per_name.setdefault((d.check, d.detail, d.name), []).append(d)
    grouped: dict[tuple, list[str]] = {}
    for (kind, detail, name), found in per_name.items():
        rows = tuple(sorted({d.row for d in found}))
        forms_ = tuple(sorted({d.form for d in found}))
        grouped.setdefault((kind, detail, forms_, rows), []).append(name)
    for (kind, detail, forms_, rows), names in sorted(grouped.items()):
        names.sort()
        shown = len(names) if every_name else 12
        more = f" and {len(names) - shown} more" if len(names) > shown else ""
        forms_shown = forms_ if every_name else forms_[:3]
        print(f"DIFFERENCE {kind} {' '.join(names[:shown])}{more}: {detail} [rows {', '.join(rows)}; {len(forms_)} forms: "
              f"{' | '.join(forms_shown)}]")
    for a in stale:
        print(f"STALE ALLOWED ENTRY {a.check} {a.name} (form {a.form!r}, row {a.row!r}, guards {sorted(a.guards)}): no such "
              f"difference occurred; {a.reason}")


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    parser.add_argument("--vlibc", type=Path, help="a vlibc source tree in place of the driver's")
    parser.add_argument("--forms", default="", help="run the forms whose name matches (no stale report)")
    parser.add_argument("--rows", default="", help="run the rows whose name matches (no stale report)")
    parser.add_argument("--all", action="store_true", help="print every differing name")
    parser.add_argument("-j", "--jobs", type=int, default=None, help="default CERASTES_JOBS, else half the CPUs")
    args = parser.parse_args(argv)
    env = rt.load_env()
    try:
        rt.require(env, "CERASTES_VERIFY", "CERASTES_FE", "CERASTES_INCLUDE_DIR", "CERASTES_CLANG_CC", "CERASTES_CLANG_CXX",
                   "CERASTES_CXX_LIBRARIES", "EDG_BASE")
        jobs = args.jobs or rt.default_jobs()
        unallowed, stale, tasks, runs = check(env, args.vlibc.resolve() if args.vlibc else None, args.forms, args.rows, jobs,
                                              ALLOWED)
        counted = is_reference(env)
    except (rt.UsageError, OSError) as err:
        print(f"shim_fingerprint.py: {err}", file=sys.stderr)
        return 2
    report(unallowed, stale, args.all)
    note = "" if counted or not stale else " (not the reference toolchain: they do not fail the check)"
    print(f"shim_fingerprint: {tasks} forms over rows, {runs} runs, {len(unallowed)} differences not allowed, "
          f"{len(stale)} stale entries{note}")
    return 1 if unallowed or (stale and counted) else 0


if __name__ == "__main__":
    rt.install_stop_handlers()
    sys.exit(main())
