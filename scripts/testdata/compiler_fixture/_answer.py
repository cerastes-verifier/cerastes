# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""The answers of the stand-in compilers of this directory (record 0083 item 3).  Each executable beside this file is a
program that cerastes runs for `--compiler=`.  `gxx_like` answers as g++ does and `clangxx_libcxx_like` as a clang++ that
uses libc++; every other one is one of the two with one thing changed.  The directories and the versions are those of the
table of build/env.sh, read from the environment, which the driver hands on.  Nothing is written."""

import os
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
# the words of record 0083 item 3 and the one line on standard input: a program asked otherwise fails
ASKED = ["-x", "c++", "-std=c++20", "-E", "-dM", "-v", "-"]
INPUT = "#include <version>\n"
# gcc translates the lines of its search list; these are its German ones
ENGLISH = ('#include "..." search starts here:', "#include <...> search starts here:", "End of search list.")
GERMAN = ('#include "..."-Suche beginnt hier:', "#include <...>-Suche beginnt hier:", "Ende der Suchliste.")


def here(*parts):
    """A path inside this directory."""
    return os.path.join(HERE, *parts)


def variable(library, what):
    return "CERASTES_CXX_LIBRARY_" + library.upper().replace("+", "X").replace("-", "_") + "_" + what


def fail(message):
    sys.stderr.write(message + "\n")
    sys.exit(1)


def asked(takes_stdlib):
    """Require the words and the input of record 0083 item 3.  The library that `-stdlib=` names, else None."""
    words = sys.argv[1:]
    stdlib = [w for w in words if w.startswith("-stdlib=")]
    if stdlib and not takes_stdlib:
        fail(f"g++: error: unrecognized command-line option '{stdlib[0]}'")
    if [w for w in words if w not in stdlib] != ASKED or len(stdlib) > 1:
        fail(f"fixture: error: asked with other words than record 0083 item 3 gives: {words}")
    given = sys.stdin.read()
    if given != INPUT:
        fail(f"fixture: error: standard input is not the one line `#include <version>`: {given!r}")
    return stdlib[0][len("-stdlib="):] if stdlib else None


def translated():
    """Whether gettext would translate a gcc's messages in this environment."""
    locale = os.environ.get("LC_ALL") or os.environ.get("LC_MESSAGES") or os.environ.get("LANG") or "C"
    if locale in ("C", "POSIX") or locale.startswith("C."):
        return False
    return not (os.environ.get("LANGUAGE") or locale).startswith("en")


class Answer:
    """What a compiler says over the row `library` of the table: the search list is `library_dirs`, then `own`, then
    `c_dirs`.  `own` is the compiler's own directory, by default the row's (clang's)."""

    def __init__(self, library, own=None):
        listed = os.environ[variable(library, "INCLUDES")].split(":")
        at = next(i for i, d in enumerate(listed) if os.path.isfile(os.path.join(d, "stdarg.h")))
        self.library_dirs = listed[:at]
        self.own = [own if own and os.path.isfile(os.path.join(own, "stdarg.h")) else listed[at]]
        self.c_dirs = listed[at + 1:]
        major = os.environ[variable(library, "MAJOR")]
        if library.startswith("libstdc++"):
            # a line that only mentions the macro, as libstdc++'s own <version> gives one; then what every answer of a
            # compiler of this machine holds beside the version (it is asked without -O, so _GLIBCXX_ASSERTIONS is there)
            self.macros = ["#define _PSTL_CPP17_EXECUTION_POLICIES_PRESENT (_GLIBCXX_RELEASE >= 9)",
                           "#define _GLIBCXX_ASSERTIONS 1", "#define _GLIBCXX_USE_CXX11_ABI 1",
                           f"#define _GLIBCXX_RELEASE {major}"]
        else:
            self.macros = ["#define _LIBCPP_ABI_VERSION 1", "#define _LIBCPP_HARDENING_MODE_DEFAULT 2",
                           f"#define _LIBCPP_VERSION {int(major) * 10000 + 108}"]
        self.quoted = []
        self.stray = []  # lines inside the list that are no entries of it
        self.extra = []  # lines of the list after the C directories
        self.words = ENGLISH
        self.lists = 1  # how many times the search list is printed
        self.end = True  # whether the list ends as it should

    def define(self):
        """Apply what a test row asks for: CERASTES_FIXTURE_UNDEFINE names a macro whose definition is taken away, and
        CERASTES_FIXTURE_DEFINE, `<name>[(<params>)] <value>`, gives a definition that replaces the macro's own."""
        line = os.environ.get("CERASTES_FIXTURE_DEFINE")
        name = os.environ.get("CERASTES_FIXTURE_UNDEFINE") or (line.split(" ")[0].split("(")[0] if line else None)
        self.macros = [m for m in self.macros if m.split(" ")[1] != name]
        if line is not None:
            self.macros.append(f"#define {line}")

    @property
    def angled(self):
        return self.library_dirs + self.own + self.c_dirs

    def listing(self):
        quote, angle, end = self.words
        lines = [quote, *(f" {d}" for d in self.quoted), angle, *self.stray, *(f" {d}" for d in self.angled), *self.extra]
        lines += [end] if self.end else []
        return "Using built-in specs.\n" + "".join(f"{line}\n" for line in lines * self.lists)

    def preprocessed(self):
        return "".join(f"{line}\n" for line in ["#define __cplusplus 202002L", *self.macros])

    def emit(self, status=0):
        sys.stderr.write(self.listing())
        sys.stderr.flush()
        sys.stdout.write(self.preprocessed())
        sys.stdout.flush()
        sys.exit(status)


def gxx_answer(library="libstdc++"):
    """The answer of g++ over a row of libstdc++: its own headers are its GCC installation's."""
    a = Answer(library, os.path.join(os.environ.get(variable(library, "GCC_INSTALL_DIR"), ""), "include"))
    a.words = GERMAN if translated() else ENGLISH
    return a


def gxx():
    """gxx_answer over the default libstdc++, asked as a g++ can be."""
    asked(takes_stdlib=False)
    return gxx_answer()


def clangxx_answer(named):
    """The answer of a clang++ whose default library is libc++: libstdc++ with `-stdlib=libstdc++`."""
    a = Answer("libstdc++" if named == "libstdc++" else "libc++")
    first = a.library_dirs[0]
    # as clang prints its directories: not canonical
    a.library_dirs[0] = os.path.join(first, "..", os.path.basename(first))
    # and one C directory: the driver compares what the directories are, not how they are written
    last = a.c_dirs[-1]
    a.c_dirs[-1] = os.path.join(last, "..", os.path.basename(last))
    return a


def installations():
    """The rows `libstdc++-<N>` of the table, the oldest first."""
    rows = [r for r in os.environ["CERASTES_CXX_LIBRARIES"].split() if r.startswith("libstdc++-")]
    return sorted(rows, key=lambda r: int(os.environ[variable(r, "MAJOR")]))


def sleeper():
    """Become a `sleep` that holds the two outputs open; CERASTES_FIXTURE_SLEEP tells it apart in a process list."""
    os.execvp("sleep", ["sleep", os.environ.get("CERASTES_FIXTURE_SLEEP", "60")])


def without_end(stream):
    """Print until the reader is gone, a minute at most."""
    block = b"#define ENDLESS 1\n" * 4096
    stop = time.monotonic() + 60
    try:
        while time.monotonic() < stop:
            os.write(stream, block)
    except OSError:
        pass
    os._exit(1)
