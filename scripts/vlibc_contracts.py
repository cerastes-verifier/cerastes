#!/usr/bin/env python3
# Part of cerastes, under the Apache License v2.0 with LLVM Exceptions.
# SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
"""vlibc's trusted contracts as cerastes reads them (decision 0046, items 6 and 8).

vlibc (third_party/vlibc, decision 0030) holds C library headers whose bodyless
declarations carry cerastes contracts.  Every such declaration is trusted, and
trust is only as good as the list of what is trusted, so this script reads the
shim directory `<vlibc>/include/vlibc` (every `*.h` in it, not recursively) and
understands exactly one shape, the one vlibc's CLAUDE.md fixes:

    // cerastes:trusted-contract vlibc: <name> <reason text>
    <declaration of <name>, ending with ';' on one or more lines, with contracts>

Fail closed: any doubt is an error `file:line: message` and exit status 1.

  * a tag line (a `//` comment alone on its line) must be followed, on the very
    next line, by a bodyless declaration of a function whose declarator name (the
    identifier directly before the first `(`, after leaving out attributes and
    `CERASTES_*(...)` groups) is <name>, with one declarator and a contract
    (`CERASTES_*` macro or `[[cerastes::...]]`);
  * a declaration in a header that has a contract and no tag directly above it is
    an error (M4.6's verified implementations will get a marker of their own);
  * a tag whose prefix is not exactly `vlibc:`, a name tagged twice (in any
    header) and a tag with no reason are errors;
  * comments and preprocessor lines are not declarations;
  * a shim header has no `#define` or `#undef` but its own include guard
    (`#ifndef VLIBC_<NAME>_H` directly followed by `#define VLIBC_<NAME>_H`, no value) and the helper macro below, no
    `#pragma` but the helper's, no `_Pragma`, no `#line` or linemarker and no digraph or trigraph spelling of
    `#`: a macro in vlibc's own header could rewrite its contracts (audit round 2, S1);
  * a shim header has no C23 digit separator (`1'2`), no raw string literal (`R"`) and no
    unterminated string or character literal: each could make the reading of comments and
    directives lose its place (audit round 3, note 5);
  * a trusted declaration holds no comment (a `)` in one would end the reading of the
    contract's identifiers, audit round 2, note 11);
  * every identifier in an argument of a contract macro (`CERASTES_REQUIRES(...)`,
    `CERASTES_ENSURES(...)`, any `CERASTES_*(...)` or `[[cerastes::...(...)]]`) is reserved
    (starts with `__` or `cerastes_`) or one of `nullptr`, `false`, `true` (`NULL` too in a shim directory without the
    forwarder, an older vlibc) (decision 0047
    item 1, question 2146): a program's macro over a name such as `size` could otherwise change what a
    trusted contract says, so a contract names its parameters `__size`, its result `__r`
    and uses `cerastes_*` spec functions;
  * a trusted declaration with `void *` in its signature has exactly one of the two contract shapes of decision 0047 item 2 (the
    encoder reads no other, audit S5), checked textually: (A) an allocation `void *f(<integer __params>)` (or `void* f(...)`: the space around the `*` is free) whose contract is one
    `CERASTES_ENSURES(__r, __r == nullptr || cerastes_owns_block(__r, S))` with `CERASTES_REF_TO_UNINIT` after the declarator, or
    `CERASTES_ENSURES(__r, __r == nullptr || (cerastes_owns_block(__r, S) && cerastes_zeroed(__r)))` without it (exactly one of the
    two), `S` a parameter or a product of parameters, and no `requires`; (D) a deallocation `void f(void *__p CERASTES_REF_TO_UNINIT)`
    with `CERASTES_REQUIRES(__p == nullptr || cerastes_owns_block(__p))` and nothing else (`NULL` for `nullptr` in an older
    vlibc);
  * a bare marker (`CERASTES_REF_TO_UNINIT`, `CERASTES_OWNING`, ...) after a declarator, or
    after a parameter's declarator-id, is not a contract group and hides no name;
  * the pairing (decision 0048 item 2, M4.5d2v): a trusted `vlibc_<X>` has a trusted `<X>` in the same header, its declaration
    is `<X>`'s token for token once the declarator name is substituted (so the contract, the markers and the parameter
    names are the same), it is declared after `<X>` in the header, and it sits inside an `extern "C" { }` block of the header (the platform's declaration gives it
    no C language linkage); a tagged declaration that itself begins with `extern` (the one-line `extern "C" void *f(...)`
    form) is refused, since the block is what the check reads.  A declaration with no contract and no tag
    (`vlibc_realloc`, decision 0048 question 130) is not read and not listed;
  * a shim header takes from <stddef.h> only `size_t` (decision 0083 item 4 (c), question 2146): `#define __need_size_t`
    may stand only on the line directly before `#include <stddef.h>`.  In a shim directory that holds the forwarder
    `cstdlib` (a vlibc of decision 0083) it must: the whole header declares `offsetof`, which no compiler has behind
    <stdlib.h>, and `NULL`, which a program may have taken away; no other include of <stddef.h> or <cstddef> stands there;
  * stdlib.h and string.h declare only where the platform's header has really been read (question 2141): the one line
    of PLATFORM_READ, `#if defined(_STDLIB_H) || (defined(__APPLE__) && defined(_STDLIB_H_))` (string.h: `_STRING_H`,
    `_STRING_H_`; the macOS SDK's guard counts on macOS only), stands directly between `#include_next` and the include
    guard, and its `#endif` is the header's last directive.  In a shim directory that holds the forwarder `cstdlib` it
    must stand there;
  * in C++ on glibc a redeclaration is `noexcept`, as glibc's declarations are (question 2144): the lines of
    NOEXCEPT_MACRO define the one helper macro, saving the program's own macros of its name and of `noexcept` by
    `push_macro` and taking them away, so that the declarations say the keyword; NOEXCEPT_END restores them after the
    last declaration.  The helper takes no argument and no operand names a function,
    so that a declaration stands where a program has skipped the platform's.  Its condition is one that no macro of a
    program's decides.  Each trusted declaration holds exactly `__vlibc_noexcept_as` directly after its parameter list,
    for a name of NOEXCEPT_FUNCTIONS (a `vlibc_` twin: its standard name).  In a shim directory that holds the forwarder
    `cstdlib` both are required.  The reader takes the helper out of the declaration: the listing, the contracts and the
    pairing are read without it;
  * in a shim directory that holds the forwarder `cstdlib`, a header of SHIM_HEADERS declares nothing without a tag but
    the functions of UNTAGGED_NAMES, vlibc's own functions that have no contract: a second declaration of a standard
    function, or one of a function with no contract (`atoi`), could change its type unread;
  * a shim directory holds no header that this script has no entry for (SHIM_HEADERS): with the forwarder any other
    `*.h` is refused, and a header of a C standard header's name without an entry is refused in any shim directory;
  * a shim header has no `//` comment that ends in a backslash (it would continue into the next line, which this reader
    takes for a line of its own);
  * the shim directory holds only `*.h` files and the one file `cstdlib` (decision 0083 item 4 (a): no subdirectory, no
    other file), and `cstdlib` is read by its exact text: `//` comment lines and blank lines, then exactly the directive
    lines of FORWARDER_DIRECTIVES, nothing else;
  * its parent `<vlibc>/include` holds nothing but the shim directory (decision 0046 item 3: that directory is
    the library class, and every file under it is trusted by path).

Subcommands:

  names --include-dir DIR --out FILE
        write a C++ fragment for the encoder, one `{"<name>", "<header file
        name>", "<paired>"},` initializer per reserved name (`<paired>`: the standard name a `vlibc_` entry is paired with,
        `""` for a standard name; the encoder's name class is what the pairing check read, decision 0050 item 2), sorted by name (reproducible: no timestamp, and the file is rewritten only
        when its contents change, since CMake runs this at configure time).
  list --include-dir DIR
        print the canonical listing of every trusted declaration, one line each,
        sorted by name:  name | header | declaration | reason
  check --include-dir DIR --list FILE
        compare `list`'s output with the committed file (lines starting with `#`
        and blank lines in the file are ignored); a difference prints a unified
        diff and exits 1.  A pin move that changes a trusted contract fails here
        until the file changes, and that change is a golden change (invariant 1)
        that the soundness-auditor reads (record 0030 item 5).
"""

from __future__ import annotations

import argparse
import dataclasses
import difflib
import re
import sys
from pathlib import Path

TAG_LINE_RE = re.compile(r"^[ \t]*//[ \t]*cerastes:trusted-contract(?P<rest>.*)$")
TAG_BLOCK_RE = re.compile(r"^[ \t]*/\*[ \t]*cerastes:trusted-contract")
TAG_REST_RE = re.compile(r"^[ \t]+vlibc:[ \t]+(?P<name>[A-Za-z_][A-Za-z0-9_]*)(?:[ \t]+(?P<reason>\S.*?))?[ \t]*$")
TAG_PREFIX_RE = re.compile(r"^[ \t]+(?P<prefix>\S+)")
CONTRACT_RE = re.compile(r"\bCERASTES_[A-Z0-9_]+\b|\bcerastes\s*::")
LINKAGE_BLOCK_RE = re.compile(r'^extern\s*"[^"\n]*"$')
NAMESPACE_BLOCK_RE = re.compile(r"^(?:inline\s+)?namespace\b[^;(){}=]*$")
IDENT_BEFORE_RE = re.compile(r"([A-Za-z_][A-Za-z0-9_]*)\s*$")

# Decision 0083 item 4 (a): the one file of the shim directory that is not a *.h header, and the directive lines it is
# admitted by.  Its exact text: a change of vlibc's forwarder is a change here, and audited.
FORWARDER_NAME = "cstdlib"
FORWARDER_DIRECTIVES = (
    # The library's guard was defined before: the library's header alone, as in the program's build.
    "#ifdef _GLIBCXX_CSTDLIB",
    "#include_next <cstdlib>",
    "#else",
    "#include_next <cstdlib>",
    # libstdc++'s own <cstdlib> was read just now, and the platform's <stdlib.h> has been read: vlibc's contracts.
    "#if defined(_GLIBCXX_CSTDLIB) && defined(_STDLIB_H)",
    "#ifndef VLIBC_CSTDLIB",
    "#define VLIBC_CSTDLIB",
    "#ifdef _GLIBCXX_INCLUDE_NEXT_C_HEADERS",
    "#include <stdlib.h>",
    "#else",
    "#define _GLIBCXX_INCLUDE_NEXT_C_HEADERS",
    "#include <stdlib.h>",
    "#undef _GLIBCXX_INCLUDE_NEXT_C_HEADERS",
    "#endif",
    "#endif",
    "#endif",
    "#endif",
)
# A comment line of the forwarder: no backslash (it would splice the next line into the comment) and no carriage return
# (a compiler reads a lone one as the end of the line).
FORWARDER_COMMENT_RE = re.compile(r"//[^\\\r]*")

# Decision 0083 item 4 (c), question 2146: what a header defines directly before its `#include <stddef.h>`.
STDDEF_NEEDS = ("__need_size_t",)
# Question 2141: the condition under which a header of a platform header's name declares anything (glibc's guard, and on
# macOS the SDK's), by its exact text.
PLATFORM_READ = {
    "stdlib.h": "#if defined(_STDLIB_H) || (defined(__APPLE__) && defined(_STDLIB_H_))",
    "string.h": "#if defined(_STRING_H) || (defined(__APPLE__) && defined(_STRING_H_))",
}
# The headers this script has an entry for: the shim directory's *.h files with a C library header's name.
SHIM_HEADERS = frozenset(PLATFORM_READ)
# The C standard headers (C23 7.1.2): a shim header of one of these names would stand in for the platform's.
C_STANDARD_HEADERS = frozenset(
    "assert.h complex.h ctype.h errno.h fenv.h float.h inttypes.h iso646.h limits.h locale.h math.h setjmp.h signal.h "
    "stdalign.h stdarg.h stdatomic.h stdbit.h stdbool.h stdckdint.h stddef.h stdint.h stdio.h stdlib.h stdnoreturn.h "
    "string.h tgmath.h threads.h time.h uchar.h wchar.h wctype.h".split())
# Question 2144: the helper macro by which a declaration keeps the platform's exception specification in C++, by its
# exact lines, and the standard names whose declarations must hold it.
NOEXCEPT_NAME = "__vlibc_noexcept_as"
NOEXCEPT_MACRO = (
    '#pragma push_macro("noexcept")',
    '#pragma push_macro("__vlibc_noexcept_as")',
    "#undef noexcept",
    "#undef __vlibc_noexcept_as",
    "#if defined(__cplusplus) && defined(__gnu_linux__)",
    "#define __vlibc_noexcept_as noexcept",
    "#else",
    "#define __vlibc_noexcept_as",
    "#endif",
)
NOEXCEPT_END = ('#pragma pop_macro("__vlibc_noexcept_as")', '#pragma pop_macro("noexcept")')
NOEXCEPT_FUNCTIONS = frozenset({"abort", "exit", "_Exit", "malloc", "calloc", "free", "abs", "labs", "llabs", "memcpy", "memset",
                                "memcmp", "strlen", "strcmp", "strcpy", "strncmp", "strncpy"})
# What a header declares without a tag beside the forwarder (decision 0048, question 130): vlibc's own functions whose
# standard names have no contract.
UNTAGGED_NAMES = {"stdlib.h": frozenset({"vlibc_realloc", "vlibc_aligned_alloc", "vlibc_free_sized",
                                         "vlibc_free_aligned_sized"})}
STDDEF_NAME_RE = re.compile(r'^[<"](?:c?stddef(?:\.h)?)[>"]')


@dataclasses.dataclass
class Tag:
    file: str
    line: int
    name: str
    reason: str


@dataclasses.dataclass
class Statement:
    start: int
    end: int
    text: str          # comments and preprocessor lines blanked, whitespace not yet collapsed
    term: str          # ';' or '}' (a function body)
    has_top_comma: bool
    start_col: int = 0   # the column of its first character on line `start`
    end_col: int = 0     # the column of its terminator on line `end`
    extern_c: bool = False   # inside an `extern "C" { }` block (any depth)


@dataclasses.dataclass
class Trusted:
    name: str
    header: str
    declaration: str
    reason: str
    file: str
    line: int
    paired: str = ""       # the standard name a `vlibc_<X>` is paired with ("X"), "" for any other name
    extern_c: bool = False  # declared inside an `extern "C" { }` block
    kind: str = "contract"  # "contract" (a tagged bodyless declaration) or "helper" (a `__vlibc_` function with a body)
    bare: str = ""          # `declaration` with a parenthesized declarator name written without its parentheses


class Problems:
    def __init__(self) -> None:
        self.items: list[tuple[str, int, str]] = []

    def add(self, file: str, line: int, message: str) -> None:
        self.items.append((file, line, message))

    def __bool__(self) -> bool:
        return bool(self.items)

    def report(self, out) -> None:
        for file, line, message in self.items:
            print(f"{file}:{line}: {message}", file=out)


# ---------------------------------------------------------------------------
# Lexing: comments, preprocessor lines, tags


def scan(text: str, file: str, problems: Problems):
    """Blank the comments and the preprocessor lines of `text`.  Returns the code
    lines (same line numbering and columns, comments and preprocessor lines replaced by
    spaces), the tag lines found (line number, text after `//`), the preprocessor
    directives (line number of its `#`, its text without comments and continuations) and
    the comments ((line, column) of its start and of its end)."""
    lines: list[list[str]] = [[]]
    tags: list[tuple[int, str]] = []
    directives: list[tuple[int, str]] = []
    comments: list[tuple[tuple[int, int], tuple[int, int]]] = []
    cur_dir: list[str] = []
    dir_line = 0
    block_start = (0, 0)
    i, n = 0, len(text)
    lineno = 1
    in_block = False
    preproc = False
    line_has_code = False   # a code (non-space, non-comment) character on this line

    def emit(ch: str) -> None:
        lines[-1].append(ch)

    def newline() -> None:
        nonlocal lineno, line_has_code
        lines.append([])
        lineno += 1
        line_has_code = False

    while i < n:
        c = text[i]
        if in_block:
            if text.startswith("*/", i):
                in_block = False
                emit(" ")
                emit(" ")
                comments.append((block_start, (lineno, len(lines[-1]))))
                i += 2
            elif c == "\n":
                newline()
                i += 1
            else:
                emit(" ")
                i += 1
            continue
        if c == "\n":
            # a preprocessor line ends at a newline not preceded by a backslash
            if preproc and not (i > 0 and text[i - 1] == "\\"):
                preproc = False
                directives.append((dir_line, "".join(cur_dir)))
            elif preproc and cur_dir and cur_dir[-1] == "\\":
                cur_dir.pop()
            newline()
            i += 1
            continue
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            comment = text[i + 2:j].rstrip("\r")
            if comment.rstrip().endswith(("\\", "??/")):
                problems.add(file, lineno, "a `//` comment that ends in a backslash continues into the next line")
            comments.append(((lineno, len(lines[-1])), (lineno, len(lines[-1]) + (j - i))))
            if not line_has_code and not preproc:
                m = TAG_LINE_RE.match("//" + comment)
                if m:
                    tags.append((lineno, m.group("rest")))
            for _ in range(j - i):
                emit(" ")
            i = j
            continue
        if text.startswith("/*", i):
            if not line_has_code and not preproc:
                end = text.find("\n", i)
                end = n if end < 0 else end
                if TAG_BLOCK_RE.match(text[i:end]):
                    problems.add(file, lineno, "a cerastes:trusted-contract tag must be a `//` comment "
                                               "alone on its line")
            in_block = True
            block_start = (lineno, len(lines[-1]))
            emit(" ")
            emit(" ")
            i += 2
            continue
        if c == "#" and not line_has_code and not preproc:
            preproc = True
            dir_line = lineno
            cur_dir = []
        if preproc:
            cur_dir.append(c)
            emit(" ")
            i += 1
            continue
        if c == '"' or c == "'":
            # A string or character literal stays as code.  What would make the reading above lose its place is
            # refused instead (audit round 3, note 5): a C23 digit separator (`1'2`, a `'` after an identifier or
            # number that is not an encoding prefix) would start a "character literal" that swallows a quote and
            # hides a comment opener, and a raw string literal has no closing quote on its line.
            k = i
            while k > 0 and (text[k - 1].isalnum() or text[k - 1] == "_"):
                k -= 1
            before = text[k:i]
            if c == "'" and before and before not in ("u8", "u", "U", "L"):
                problems.add(file, lineno, "a `'` after an identifier or number (a C23 digit separator?): only "
                                           "character literals are read in a shim header")
            if c == '"' and before in ("R", "u8R", "uR", "UR", "LR"):
                problems.add(file, lineno, "a raw string literal in a shim header")
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            end = min(j + 1, n)
            terminated = j < n and text[j] == c
            for k in range(i, end):
                if text[k] == "\n":      # an unterminated literal: do not swallow lines
                    end = k
                    terminated = False
                    break
            if not terminated:
                problems.add(file, lineno, "an unterminated string or character literal in a shim header")
            for k in range(i, end):
                emit(text[k])
            line_has_code = True
            i = end
            continue
        emit(c)
        if not c.isspace():
            line_has_code = True
        i += 1
    if in_block:
        problems.add(file, lineno, "unterminated /* comment")
    if preproc:
        directives.append((dir_line, "".join(cur_dir)))
    return ["".join(ln) for ln in lines], tags, directives, comments


GUARD_RE = re.compile(r"^VLIBC_[A-Z0-9_]+_H$")
DIRECTIVE_RE = re.compile(r"^#\s*([A-Za-z_][A-Za-z0-9_]*|[0-9]+)?(.*)$", re.S)


def directive_parts(text: str) -> tuple[str, str]:
    """(name, rest) of a preprocessor line's text."""
    m = DIRECTIVE_RE.match(text.strip())
    return ((m.group(1) or ""), m.group(2).strip()) if m else ("", "")


def stddef_needs(directives: list[tuple[int, str]], file: str, problems: Problems, required: bool) -> set[int]:
    """Decision 0083 item 4 (c): the indices of the `#define __need_size_t` lines that stand directly before an
    `#include <stddef.h>` of the header, which are admitted.  With `required`, an include of <stddef.h> or <cstddef>
    without it is a problem."""
    needs = STDDEF_NEEDS
    admitted: set[int] = set()
    for k, (line, text) in enumerate(directives):
        name, rest = directive_parts(text)
        if name not in ("include", "include_next", "import") or not STDDEF_NAME_RE.match(rest):
            continue
        first = k - len(needs)
        block = [(line - len(needs) + i, ("define", need)) for i, need in enumerate(needs)]
        if (name == "include" and rest == "<stddef.h>" and first >= 0
                and [(at, directive_parts(t)) for at, t in directives[first:k]] == block):
            admitted.update(range(first, k))
            continue
        if not required:
            continue
        problems.add(file, line, "a shim header includes <stddef.h> only as `#include <stddef.h>` directly after "
                                 + " and ".join(f"`#define {need}`" for need in needs)
                                 + ", on consecutive lines: the whole header declares more than the platform's header "
                                   "does (`offsetof`, and `NULL` that a program may have taken away: decision 0083 item 4 "
                                   "(c), question 2146)")
    return admitted


def platform_read(directives: list[tuple[int, str]], file: str, problems: Problems, required: bool) -> int | None:
    """Question 2141: the index of the admitted `#if` of PLATFORM_READ, which stands directly after the header's
    `#include_next` of its own name and directly before the include guard.  With `required`, a header of PLATFORM_READ
    without it is a problem."""
    name = Path(file).name
    want = PLATFORM_READ.get(name)
    if want is None:
        return None
    guard = f"VLIBC_{name[:-2].upper()}_H"
    texts = [text.strip() for _line, text in directives]
    for k in range(1, len(texts) - 2):
        if (texts[k] == want and directive_parts(texts[k - 1]) == ("include_next", f"<{name}>")
                and directive_parts(texts[k + 1]) == ("ifndef", guard)):
            return k
    if required:
        problems.add(file, directives[0][0] if directives else 1,
                     f"a shim header <{name}> declares only where the platform's header has been read: `{want}` "
                     f"directly between `#include_next <{name}>` and `#ifndef {guard}`, closed by the last `#endif` "
                     "(question 2141)")
    return None


def noexcept_macro(directives: list[tuple[int, str]], file: str, problems: Problems, required: bool) -> set[int]:
    """Question 2144: the indices of the admitted lines of the helper macro: NOEXCEPT_MACRO on consecutive lines, and its
    NOEXCEPT_END after it with only `#endif`s behind.  With `required`, a header without both is a problem."""
    texts = [text.strip() for _line, text in directives]
    n = len(NOEXCEPT_MACRO)
    for k in range(len(texts) - n + 1):
        if (tuple(texts[k:k + n]) == NOEXCEPT_MACRO
                and [directives[k + i][0] for i in range(n)] == list(range(directives[k][0], directives[k][0] + n))):
            m = len(NOEXCEPT_END)
            for u in range(k + n, len(texts) - m + 1):
                if (tuple(texts[u:u + m]) == NOEXCEPT_END
                        and all(directive_parts(t)[0] == "endif" for t in texts[u + m:])):
                    return set(range(k, k + n)) | set(range(u, u + m))
            problems.add(file, directives[k][0], f"`{NOEXCEPT_NAME}` is defined and not restored after the header's "
                                                 f"last declaration with {', '.join(NOEXCEPT_END)} (question 2144)")
            return set(range(k, k + n))
    if required:
        problems.add(file, directives[0][0] if directives else 1,
                     f"no helper macro `{NOEXCEPT_NAME}`: in C++ a redeclaration must keep the platform's exception "
                     f"specification (the lines {', '.join(NOEXCEPT_MACRO)}, then {', '.join(NOEXCEPT_END)} after the last "
                     "declaration; question 2144)")
    return set()


def check_directives(directives: list[tuple[int, str]], file: str, problems: Problems,
                     code_lines: list[str] | None = None, require_needs: bool = False) -> None:
    """A shim header's preprocessor lines (decision 0046 item 3, audit round 2 S1): conditionals and includes only,
    and the header's own include guard as its one `#define`.  A macro, a pragma or a `#line` in vlibc's own header
    would rewrite the contracts cerastes trusts.

    Only two conditionals are allowed (decision 0050 item 2, audit round 1 S5): the include guard (`#ifndef VLIBC_<NAME>_H`
    directly followed by `#define VLIBC_<NAME>_H`, closed by an `#endif`), and `#ifdef __cplusplus` ... `#endif` wrapped
    exactly around one line, `extern "C" {` or `}` (`code_lines`: the header's code, comments and directives blanked).
    This reader takes every branch as live, so any other conditional (`#if 0` hiding a tagged contract, an `#else` with
    another declaration) would list a contract the compiler never sees: it is refused."""
    admitted = stddef_needs(directives, file, problems, require_needs)
    platform = platform_read(directives, file, problems, require_needs)
    helper = noexcept_macro(directives, file, problems, require_needs and Path(file).name in SHIM_HEADERS)
    guard_seen = False
    prev = ("", "")
    stack: list[tuple[str, int]] = []   # ("platform" | "guard" | "cxx", line of the opening directive)

    def refuse_conditional(line: int, what: str) -> None:
        problems.add(file, line, f"{what} in a shim header: the only conditionals are the include guard (`#ifndef "
                                 "VLIBC_<NAME>_H` then `#define`) and `#ifdef __cplusplus` around exactly the `extern \"C\" {` "
                                 "line or its closing `}` line, since every branch is read as live and a hidden or "
                                 "alternative declaration would be listed as trusted (decision 0050 item 2)")

    for k, (line, text) in enumerate(directives):
        m = DIRECTIVE_RE.match(text.strip())
        name = (m.group(1) or "") if m else ""
        rest = (m.group(2) if m else "").strip()
        words = rest.split()
        if k in helper:
            pass
        elif name == "define":
            if k in admitted:
                pass
            elif not guard_seen and len(words) == 1 and GUARD_RE.match(words[0]) and prev == ("ifndef", words[0]):
                guard_seen = True
            else:
                problems.add(file, line, "a `#define` in a shim header other than its own include guard "
                                         "(`#ifndef VLIBC_<NAME>_H` directly followed by `#define "
                                         "VLIBC_<NAME>_H`): a macro could rewrite vlibc's contracts")
        elif name == "undef":
            problems.add(file, line, "an `#undef` in a shim header: a macro could rewrite vlibc's contracts")
        elif name == "pragma":
            problems.add(file, line, "a `#pragma` in a shim header")
        elif name == "line" or name.isdigit():
            problems.add(file, line, "a `#line` or linemarker in a shim header")
        elif name == "ifndef":
            nm = DIRECTIVE_RE.match(directives[k + 1][1].strip()) if k + 1 < len(directives) else None
            define_next = (nm is not None and nm.group(1) == "define" and nm.group(2).split() == words)
            if not guard_seen and [kind for kind, _l in stack] in ([], ["platform"]) and len(words) == 1 and GUARD_RE.match(words[0]) and define_next:
                stack.append(("guard", line))
            else:
                refuse_conditional(line, "a `#ifndef` that is not the include guard")
                stack.append(("other", line))
        elif name == "ifdef":
            if words == ["__cplusplus"]:
                stack.append(("cxx", line))
            else:
                refuse_conditional(line, "an `#ifdef` that is not `#ifdef __cplusplus`")
                stack.append(("other", line))
        elif name == "if" and k == platform:
            stack.append(("platform", line))
        elif name in ("if", "elif", "elifdef", "elifndef", "else"):
            refuse_conditional(line, f"a `#{name}`")
            if name == "if":
                stack.append(("other", line))
        elif name == "endif":
            if not stack:
                problems.add(file, line, "an `#endif` with no conditional before it in a shim header")
            else:
                kind, opened = stack.pop()
                if kind == "platform" and k != len(directives) - 1:
                    problems.add(file, line, "the condition that the platform's header was read closes at the "
                                             "header's last directive (question 2141)")
                if kind == "cxx":
                    inside = [(i, c.strip()) for i, c in enumerate((code_lines or [])[opened:line - 1], opened + 1) if c.strip()]
                    flat = [re.sub(r"\s+", " ", c) for _i, c in inside]
                    if code_lines is not None and flat not in (['extern "C" {'], ["}"]):
                        refuse_conditional(opened, "an `#ifdef __cplusplus` around something other than exactly the `extern \"C\" {` "
                                                   "line or its closing `}` line")
        prev = (name, words[0] if words else "")
    for kind, opened in stack:
        if kind != "other":
            refuse_conditional(opened, "a conditional that is never closed")


# ---------------------------------------------------------------------------
# Statements


def split_statements(code_lines: list[str], file: str, problems: Problems) -> list[Statement]:
    out: list[Statement] = []
    cur: list[str] = []
    start = 0
    paren = brace = 0
    blocks: list[bool] = []     # the open transparent blocks: True for `extern "C"`, False for the rest
    fn_body = False
    top_comma = False

    def reset() -> None:
        nonlocal cur, start, paren, brace, fn_body, top_comma
        cur, start, paren, brace, fn_body, top_comma = [], 0, 0, 0, False, False

    def text() -> str:
        return "".join(cur)

    start_col = 0
    for lineno, line in enumerate(code_lines, 1):
        for col, c in enumerate(line + "\n"):
            if not cur and c.isspace():
                continue
            if not cur:
                start = lineno
                start_col = col
            if c == "{":
                if brace == 0 and paren == 0:
                    pre = re.sub(r"\s+", " ", text().strip())
                    if LINKAGE_BLOCK_RE.match(pre) or NAMESPACE_BLOCK_RE.match(pre):
                        blocks.append(bool(re.fullmatch(r'extern "C"', pre)))
                        reset()
                        continue
                    fn_body = pre.endswith(")")
                brace += 1
                cur.append(c)
                continue
            if c == "}":
                if brace == 0:
                    if cur and text().strip():
                        problems.add(file, lineno, "`}` inside a declaration that is not closed")
                    elif blocks:
                        blocks.pop()
                    else:
                        problems.add(file, lineno, "unbalanced `}`")
                    reset()
                    continue
                brace -= 1
                cur.append(c)
                if brace == 0 and paren == 0 and fn_body:
                    out.append(Statement(start, lineno, text(), "}", top_comma, start_col, col, any(blocks)))
                    reset()
                continue
            if c in "([":
                paren += 1
            elif c in ")]":
                paren = max(paren - 1, 0)
            elif c == "," and paren == 0 and brace == 0:
                top_comma = True
            elif c == ";" and paren == 0 and brace == 0:
                cur.append(c)
                out.append(Statement(start, lineno, text(), ";", top_comma, start_col, col, any(blocks)))
                reset()
                continue
            cur.append(c)
    if cur and text().strip():
        problems.add(file, start, "a declaration that does not end (no `;` or function body before "
                                  "the end of the file)")
    return out


def strip_groups(text: str) -> str:
    """Leave out `[[...]]`, `__attribute__((...))` and `CERASTES_*(...)` so that
    the first `(` that remains belongs to the declarator."""
    out = []
    i, n = 0, len(text)
    while i < n:
        if text.startswith("[[", i):
            depth, j = 0, i
            while j < n:
                if text[j] == "[":
                    depth += 1
                elif text[j] == "]":
                    depth -= 1
                    if depth == 0:
                        break
                j += 1
            out.append(" ")
            i = j + 1
            continue
        m = re.match(r"(?:__attribute__|CERASTES_[A-Z0-9_]+)\s*\(", text[i:])
        if m and (i == 0 or not (text[i - 1].isalnum() or text[i - 1] == "_")):
            j = i + m.end()
            depth = 1
            while j < n and depth:
                depth += (text[j] == "(") - (text[j] == ")")
                j += 1
            out.append(" ")
            i = j
            continue
        out.append(text[i])
        i += 1
    return "".join(out)


ALLOWED_PLAIN_IDENTIFIERS = frozenset({"NULL", "false", "true"})
# Question 2146: beside the forwarder the header gives no NULL again (a program may have taken it away): `nullptr`.
ALLOWED_PLAIN_IDENTIFIERS_FORWARDS = frozenset({"nullptr", "false", "true"})
HELPER_REASON = "pure helper of the contracts, verified like user code; its body is part of what they say (decision 0075 item 14)"
CONTRACT_GROUP_RE = re.compile(r"(?<![A-Za-z0-9_])CERASTES_[A-Z0-9_]+\s*\(|\[\[\s*cerastes\s*::\s*[A-Za-z_][A-Za-z0-9_]*\s*\(")
TOKEN_RE = re.compile(r"\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'|\.?[0-9](?:[eEpP][+-]|[A-Za-z0-9_.])*|[A-Za-z_][A-Za-z0-9_]*")


def contract_arguments(text: str) -> list[tuple[int, str]]:
    """The argument text of every contract group of a declaration (`CERASTES_X(...)`, `[[cerastes::x(...)]]`), with
    its offset in `text`.  A group that does not close is read to the end of the text."""
    out: list[tuple[int, str]] = []
    pos = 0
    while True:
        m = CONTRACT_GROUP_RE.search(text, pos)
        if not m:
            return out
        start = m.end()
        depth, j, n = 1, start, len(text)
        while j < n and depth:
            c = text[j]
            if c in "\"'":
                k = j + 1
                while k < n and text[k] != c:
                    k += 2 if text[k] == "\\" else 1
                j = k + 1
                continue
            depth += (c == "(") - (c == ")")
            j += 1
        out.append((start, text[start:j - 1 if depth == 0 else j]))
        pos = j


CAST_RE = re.compile(r"\(\s*(?P<const>const\s+)?char\s*\*\s*\)\s*(?P<name>__[A-Za-z0-9_]+)\b")
SIZE_T_ZERO_RE = re.compile(r"\(\s*size_t\s*\)\s*0(?![A-Za-z0-9_.])")
VOID_PARAM_RE = re.compile(r"(?<![A-Za-z0-9_])(?P<const>const\s+)?void\s*\*\s*(?P<name>__[A-Za-z0-9_]+)\b")


def void_parameters(declaration: str) -> dict[str, bool]:
    """The `void *` parameters of a declaration, name to whether the pointee is `const` (the text outside the contract groups)."""
    return {m.group("name"): m.group("const") is not None for m in VOID_PARAM_RE.finditer(strip_groups(declaration))}


def blank_allowed_casts(arg: str, void_params: dict[str, bool]) -> str:
    """Decision 0075 item 12: in the contract of a routine with `void *` parameters, the explicit cast of such a parameter to a
    pointer to plain `char` with the parameter's own qualifiers (`(const char *)__s1` for `const void *__s1`, `(char *)__dest` for
    `void *__dest`) is the only cast accepted; it reads as that parameter.  Each such cast is blanked (same length, so offsets
    stay), which leaves any other cast, with its `char` and `const`, to the identifier rule."""
    out = list(arg)
    for m in CAST_RE.finditer(arg):
        name = m.group("name")
        if name in void_params and void_params[name] == (m.group("const") is not None):
            for k in range(m.start(), m.end() - len(name)):
                out[k] = " "
    # The lower bound of a quantifier over a `size_t` parameter is written `(size_t)0` (the argument check of decision 0061 wants the
    # parameter's own type, and the literal `0` is an `int`): exactly that spelling, directly an argument of `cerastes_forall`.
    for m in SIZE_T_ZERO_RE.finditer(arg):
        if enclosing_callee(arg, m.start()) == "cerastes_forall" and arg[:m.start()].rstrip().endswith(","):
            for k in range(m.start(), m.end()):
                out[k] = " "
    return "".join(out)


def unreserved_identifiers(text: str, void_params: dict[str, bool] | None = None,
                           plain: frozenset[str] = ALLOWED_PLAIN_IDENTIFIERS) -> list[tuple[int, str]]:
    """The identifiers of the contract arguments of `text` that are not reserved (decision 0047 item 1), each with
    its offset in `text`.  The cast of a `void *` parameter of `void_params` that decision 0075 item 12 allows is not read."""
    bad = []
    for start, arg in contract_arguments(text):
        arg = blank_allowed_casts(arg, void_params or {})
        for m in TOKEN_RE.finditer(arg):
            tok = m.group(0)
            if not (tok[0].isalpha() or tok[0] == "_"):
                continue        # a number or a string or character literal
            if tok.startswith("__") or tok.startswith("cerastes_") or tok in plain:
                continue
            bad.append((start + m.start(), tok))
    return bad


VOID_POINTER_RE = re.compile(r"\bvoid\s*\*")
_INT_TYPE = r"(?:size_t|(?:unsigned |signed )?(?:char|short|int|long|long long))"
_ALLOC_PARAM = rf"{_INT_TYPE} __[A-Za-z0-9_]+"
ALLOC_SHAPE_RE = re.compile(
    rf"^void ?\* ?(?P<name>[A-Za-z_][A-Za-z0-9_]*)\((?P<params>{_ALLOC_PARAM}(?:, {_ALLOC_PARAM}){{0,2}})\)"
    r"(?P<marker> CERASTES_REF_TO_UNINIT)? CERASTES_ENSURES\(__r, __r == (?:nullptr|NULL) \|\| (?P<body>.*)\);$")
ALLOC_OWNS_RE = re.compile(r"cerastes_owns_block\(__r, (?P<size>__[A-Za-z0-9_]+(?: \* __[A-Za-z0-9_]+)*)\)")
DEALLOC_SHAPE_RE = re.compile(
    r"^void (?P<name>[A-Za-z_][A-Za-z0-9_]*)\(void ?\* ?(?P<p>__[A-Za-z0-9_]+) CERASTES_REF_TO_UNINIT\) "
    r"CERASTES_REQUIRES\((?P=p) == (?:nullptr|NULL) \|\| cerastes_owns_block\((?P=p)\)\);$")


BYTE_RANGE_HEAD_RE = re.compile(
    rf"^(?P<ret>void ?\* ?|{_INT_TYPE} ?)(?:\(\s*(?P<pname>[A-Za-z_][A-Za-z0-9_]*)\s*\)|(?P<name>[A-Za-z_][A-Za-z0-9_]*))"
    r"\((?P<params>[^()]*)\)(?P<tail>[^;]*);$")
BYTE_RANGE_VOID_PARAM_RE = re.compile(r"^(?P<const>const )?void ?\* ?(?P<name>__[A-Za-z0-9_]+)(?P<marker> CERASTES_MUST_INIT)?$")
BYTE_RANGE_INT_PARAM_RE = re.compile(rf"^{_INT_TYPE} (?P<name>__[A-Za-z0-9_]+)$")
RANGE_ATOM_RE = re.compile(r"cerastes_(?P<kind>owns|reads)_range\((?P<p>__[A-Za-z0-9_]+), (?P<size>__[A-Za-z0-9_]+)\)")
ANY_RANGE_ATOM_RE = re.compile(r"cerastes_(?:owns|reads)_range\b")


def contract_groups(tail: str) -> list[tuple[str, str]] | None:
    """`tail` read as a sequence of `CERASTES_REQUIRES(...)` and `CERASTES_ENSURES(...)` groups (and nothing else): the list of
    (macro, argument text), or None when anything else stands there."""
    out: list[tuple[str, str]] = []
    pos = 0
    tail = tail.strip()
    while pos < len(tail):
        m = re.compile(r"(CERASTES_REQUIRES|CERASTES_ENSURES)\(").match(tail, pos)
        if not m:
            return None
        depth, j = 1, m.end()
        while j < len(tail) and depth:
            depth += (tail[j] == "(") - (tail[j] == ")")
            j += 1
        if depth:
            return None
        out.append((m.group(1), tail[m.end():j - 1]))
        pos = j
        while pos < len(tail) and tail[pos] == " ":
            pos += 1
    return out


def enclosing_callee(text: str, pos: int) -> str:
    """The identifier before the innermost `(` of `text` that is open at `pos`, or ''."""
    depth = 0
    for k in range(pos - 1, -1, -1):
        if text[k] == ")":
            depth += 1
        elif text[k] == "(":
            if depth == 0:
                m = IDENT_BEFORE_RE.search(text[:k])
                return m.group(1) if m else ""
            depth -= 1
    return ""


def byte_range_problem(declaration: str) -> str | None:
    """Decision 0075 item 12, shape (B): the reason why a declaration with `void *` in its signature is not a byte-range routine,
    or None when it is.  The shape, checked textually (the encoder reads no other): the result is `void *` or an integer; the
    parameters are `void *`/`const void *` parameters (named `__name`; `CERASTES_MUST_INIT` after exactly those under an
    `cerastes_owns_range`) and integer parameters; one `CERASTES_REQUIRES` and one `CERASTES_ENSURES(__r, ...)`; every `void *`
    parameter `__p` is the first argument of exactly one `cerastes_owns_range(__p, __n)` or `cerastes_reads_range(__p, __n)` in
    each (the same one, `__n` an integer parameter) and is otherwise written only as the explicit cast `(char *)__p` (`(const char *)__p`
    for a `const void *`) as an argument of `cerastes_forall` or of a `__vlibc_` helper, and, for a `void *` result, as the one
    `__r == __p` of the ensures (`__p` an `cerastes_owns_range` one).  A size that is not an integer parameter, a second atom of
    the same parameter and any other use of the parameter are refused."""
    m = BYTE_RANGE_HEAD_RE.match(declaration)
    if m is None:
        return "its head is not `<void * or integer type> name(<parameters>)` followed by contract groups only"
    ret_void = m.group("ret").startswith("void")
    params = m.group("params").split(", ")
    voids: dict[str, tuple[bool, bool]] = {}      # name -> (const, has the must_init marker)
    ints: set[str] = set()
    for p in params:
        pm = BYTE_RANGE_VOID_PARAM_RE.match(p)
        if pm:
            if pm.group("name") in voids or pm.group("name") in ints:
                return f"the parameter `{pm.group('name')}` is declared twice"
            voids[pm.group("name")] = (pm.group("const") is not None, pm.group("marker") is not None)
            continue
        im = BYTE_RANGE_INT_PARAM_RE.match(p)
        if im:
            if im.group("name") in voids or im.group("name") in ints:
                return f"the parameter `{im.group('name')}` is declared twice"
            ints.add(im.group("name"))
            continue
        return (f"the parameter `{p}` is neither a `void *` / `const void *` parameter named `__name` (with at most "
                "`CERASTES_MUST_INIT` after it) nor an integer parameter named `__name`")
    if not voids:
        return "it has no `void *` parameter (a `void *` result alone is not a byte-range routine)"
    groups = contract_groups(m.group("tail"))
    if groups is None:
        return "what follows its parameters is not `CERASTES_REQUIRES(...)` and `CERASTES_ENSURES(...)` groups only"
    requires = [a for k, a in groups if k == "CERASTES_REQUIRES"]
    ensures = [a for k, a in groups if k == "CERASTES_ENSURES"]
    if len(requires) != 1 or len(ensures) != 1 or len(groups) != 2:
        return "it does not have exactly one `CERASTES_REQUIRES` and one `CERASTES_ENSURES`"
    if not ensures[0].startswith("__r, "):
        return "its `CERASTES_ENSURES` does not start with the result binder `__r`"
    req, ens = requires[0], ensures[0][len("__r, "):]
    result_params: list[str] = []
    for name, (const, marker) in voids.items():
        atoms_req = [a for a in RANGE_ATOM_RE.finditer(req) if a.group("p") == name]
        atoms_ens = [a for a in RANGE_ATOM_RE.finditer(ens) if a.group("p") == name]
        if len(atoms_req) != 1 or len(atoms_ens) != 1:
            return (f"the `void *` parameter `{name}` is not named in exactly one `cerastes_owns_range`/`cerastes_reads_range` "
                    "atom in its `requires` and in exactly one in its `ensures`")
        a, b = atoms_req[0], atoms_ens[0]
        if (a.group("kind"), a.group("size")) != (b.group("kind"), b.group("size")):
            return f"the atoms of `{name}` in the `requires` and the `ensures` differ"
        if a.group("size") not in ints:
            return f"the size `{a.group('size')}` of the atom of `{name}` is not an integer parameter"
        if marker != (a.group("kind") == "owns"):
            return (f"`{name}` carries `CERASTES_MUST_INIT` exactly when its atom is `cerastes_owns_range` "
                    "(record 0075 item 14)")
        if a.group("kind") == "owns":
            result_params.append(name)
        # every other occurrence of the parameter: only an allowed cast, as an argument of the quantifier or a helper
        for label, text in (("requires", req), ("ensures", ens)):
            rest = text
            for atom in RANGE_ATOM_RE.finditer(text):
                if atom.group("p") == name:
                    rest = rest[:atom.start()] + " " * (atom.end() - atom.start()) + rest[atom.end():]
            rest_chars = list(rest)
            for c in CAST_RE.finditer(text):
                if c.group("name") != name:
                    continue
                if (c.group("const") is not None) != const:
                    return f"the cast of `{name}` does not have the parameter's own qualifiers (decision 0075 item 12)"
                callee = enclosing_callee(text, c.start())
                if not (callee == "cerastes_forall" or callee.startswith("__vlibc_")):
                    return f"the cast of `{name}` is not an argument of `cerastes_forall` or of a `__vlibc_` helper"
                for k in range(c.start(), c.end()):
                    rest_chars[k] = " "
            rest = "".join(rest_chars)
            if label == "ensures" and ret_void:
                eq = re.findall(rf"__r == {re.escape(name)}(?![A-Za-z0-9_])", rest)
                if eq:
                    if name not in result_params:
                        return f"`__r == {name}` names a parameter that is not an `cerastes_owns_range` one"
                    rest = re.sub(rf"__r == {re.escape(name)}(?![A-Za-z0-9_])", " ", rest)
            if re.search(rf"(?<![A-Za-z0-9_]){re.escape(name)}(?![A-Za-z0-9_])", rest):
                return (f"the `void *` parameter `{name}` is used in its `{label}` other than as its one range atom, "
                        "an explicit cast to a pointer to plain `char` (`cerastes_forall` or helper argument) or `__r == "
                        f"{name}` (decision 0075 item 12)")
    if ret_void:
        eqs = [n for n in voids if re.search(rf"__r == {re.escape(n)}(?![A-Za-z0-9_])", ens)]
        if len(eqs) != 1:
            return "a `void *` result needs `__r == <one `cerastes_owns_range` `void *` parameter>` in its `ensures`"
    for label, text in (("requires", req), ("ensures", ens)):
        for atom in RANGE_ATOM_RE.finditer(text):
            if atom.group("p") not in voids:
                return f"the first argument of the atom `{atom.group(0)}` in its `{label}` is not a `void *` parameter"
        if ANY_RANGE_ATOM_RE.search(RANGE_ATOM_RE.sub(" ", text)):
            return (f"a range atom in its `{label}` is not `cerastes_owns_range(<void * parameter>, <integer parameter>)` "
                    "(or `cerastes_reads_range`)")
    return None


def void_pointer_problem(declaration: str) -> str | None:
    """Decision 0047 item 2 (audit S5) and decision 0075 item 12: the reason why a declaration with `void *` in its signature is neither
    the (A) allocation shape, the (D) deallocation shape nor the (B) byte-range shape, or None (also None when the signature has no
    `void *`)."""
    if not VOID_POINTER_RE.search(strip_groups(declaration)):
        return None
    m = DEALLOC_SHAPE_RE.match(declaration)
    if m:
        return None
    m = ALLOC_SHAPE_RE.match(declaration)
    if m:
        params = [p.split()[-1] for p in m.group("params").split(", ")]
        body = m.group("body")
        marker = m.group("marker") is not None
        zeroed = re.fullmatch(r"\((?P<owns>cerastes_owns_block\(__r, [^()]*\)) && cerastes_zeroed\(__r\)\)", body)
        owns = ALLOC_OWNS_RE.fullmatch(zeroed.group("owns") if zeroed else body)
        if owns is None:
            return "its `ensures` is not `__r == nullptr || cerastes_owns_block(__r, <size>)` (optionally `&& cerastes_zeroed(__r)` in parentheses)"
        if marker == bool(zeroed):
            return ("an allocation carries exactly one of `CERASTES_REF_TO_UNINIT` (contents indeterminate) and `cerastes_zeroed(__r)` "
                    "(contents zero): with neither the flags would be set over unspecified values")
        if not all(n in params for n in re.findall(r"__[A-Za-z0-9_]+", owns.group("size"))):
            return "the size is not a parameter or a product of parameters"
        return None
    why = byte_range_problem(declaration)
    if why is None:
        return None
    return ("`void *` in its signature, but its contract is neither (A) `void *f(<integer __params>) [CERASTES_REF_TO_UNINIT] "
            "CERASTES_ENSURES(__r, __r == nullptr || ...)` nor (D) `void f(void *__p CERASTES_REF_TO_UNINIT) CERASTES_REQUIRES(__p == nullptr || "
            "cerastes_owns_block(__p))` nor (B) a byte-range routine (decision 0075 item 12; not (B) because " + why + ") "
            "(decision 0047 item 2: the encoder reads those three shapes only)")


# Decision 0075 item 14 (P93 (b)): the names vlibc covers that the macOS SDK makes function-like macros in C (its <string.h>
# includes <secure/_string.h> whenever _FORTIFY_SOURCE > 0, and <_types.h> defaults that to 2) are declared with their names in
# parentheses, `void* (memcpy)(...)`, which no function-like macro expands.  Exactly these, and each of them so.
PARENTHESIZED_NAMES = frozenset({"memcpy", "memset", "strcpy", "strncpy"})
PAREN_DECLARATOR_RE = re.compile(r"^[^()]*\(\s*(?P<name>[A-Za-z_][A-Za-z0-9_]*)\s*\)\s*\(")


def declarator(text: str) -> tuple[str | None, bool]:
    """The declarator name of a declaration and whether it is written in parentheses (`void* (memcpy)(...)`: a name
    directly before the first `(` is the ordinary form; a parenthesized one only when no identifier ends the text before it)."""
    t = strip_groups(text)
    k = t.find("(")
    if k < 0:
        return None, False
    m = IDENT_BEFORE_RE.search(t[:k])
    if m:
        return m.group(1), False
    pm = PAREN_DECLARATOR_RE.match(t.strip())
    if pm:
        return pm.group("name"), True
    return None, False


def declarator_name(text: str) -> str | None:
    return declarator(text)[0]


# Decision 0075 item 14: a helper of the contracts is a `CERASTES_PURE` function with a body, under a reserved `__vlibc_` name, of
# exactly this shape (checked textually): `CERASTES_PURE bool __vlibc_<name>(<parameters>) <groups> { return <expression>; }` where
# a parameter is `size_t`, `int`, `const char *` or `char *` named `__name`, the groups are `CERASTES_REQUIRES`, `CERASTES_ENSURES`
# and `CERASTES_DECREASES` ones, and every identifier of the groups and of the expression is reserved (or NULL, false, true).
# Its body is part of what vlibc's contracts say (they apply it), so `list` lists it and `check` compares it.
HELPER_RE = re.compile(
    r"^CERASTES_PURE bool (?P<name>__vlibc_[A-Za-z0-9_]+)\((?P<params>[^()]*)\)(?P<groups>[^{};]*?) ?"
    r"\{ return (?P<expr>[^{};]*); \}$")
HELPER_PARAM_RE = re.compile(r"^(?:(?:size_t|int) |const char ?\* ?|char ?\* ?)__[A-Za-z0-9_]+$")
HELPER_GROUP_RE = re.compile(r"CERASTES_(?:REQUIRES|ENSURES|DECREASES)\(")


def helper_problem(declaration: str) -> tuple[str | None, str | None]:
    """(name, None) when the collapsed text of a statement with a body is a helper of the allowed shape, else (name or None, the
    reason)."""
    m = HELPER_RE.match(declaration)
    if m is None:
        return None, ("it is not `CERASTES_PURE bool __vlibc_<name>(<parameters>) <contract groups> { return <expression>; }`")
    name = m.group("name")
    params = m.group("params").split(", ") if m.group("params").strip() else []
    for p in params:
        if not HELPER_PARAM_RE.match(p):
            return name, (f"the parameter `{p}` is not a `size_t`, `int`, `const char *` or `char *` named `__name`")
    groups = m.group("groups").strip()
    pos = 0
    while pos < len(groups):
        g = HELPER_GROUP_RE.match(groups, pos)
        if not g:
            return name, "what follows its parameters is not `CERASTES_REQUIRES`, `CERASTES_ENSURES` and `CERASTES_DECREASES` groups only"
        depth, j = 1, g.end()
        while j < len(groups) and depth:
            depth += (groups[j] == "(") - (groups[j] == ")")
            j += 1
        if depth:
            return name, "a contract group does not close"
        pos = j
        while pos < len(groups) and groups[pos] == " ":
            pos += 1
    for tok in TOKEN_RE.finditer(m.group("expr")):
        s = tok.group(0)
        if (s[0].isalpha() or s[0] == "_") and not (s.startswith("__") or s.startswith("cerastes_") or s in ALLOWED_PLAIN_IDENTIFIERS):
            return name, f"the identifier `{s}` in its body is not reserved (it is `__name`, `cerastes_*`, NULL, false or true only)"
    return name, None


def collapse(text: str) -> str:
    return re.sub(r"\s+", " ", text).strip()


def take_noexcept(text: str, name: str, required: bool) -> tuple[str, int, str | None]:
    """Question 2144: the declaration `text` of the trusted function `name` with its helper macro blanked (same length and
    lines), the number taken out, and why it is wrong (None when it is right).  It is exactly `__vlibc_noexcept_as`,
    directly after the parameter list, and no `(` follows it (`noexcept (false)` would be its expansion there)."""
    base = name[len("vlibc_"):] if name.startswith("vlibc_") else name
    found = len(re.findall(NOEXCEPT_NAME, text))
    if base not in NOEXCEPT_FUNCTIONS:
        if required or found:
            return text, 0, (f"`{base}` is not listed in NOEXCEPT_FUNCTIONS, so whether glibc declares it `noexcept` "
                             "is not known (question 2144)")
        return text, 0, None
    if found == 0 and not required:
        return text, 0, None
    declared = re.search(rf"(?<![A-Za-z0-9_]){re.escape(name)}(?![A-Za-z0-9_])\s*\)?\s*\(", text)
    open_at = declared.end() - 1 if declared else -1
    depth, j = 0, open_at
    while 0 <= j < len(text):
        depth += (text[j] == "(") - (text[j] == ")")
        if depth == 0:
            break
        j += 1
    held = re.compile(rf"\s*({NOEXCEPT_NAME})(?![A-Za-z0-9_])(?!\s*\()").match(text, j + 1) if open_at >= 0 else None
    if found != 1 or held is None:
        return text, 0, (f"the declaration of `{name}` does not hold exactly `{NOEXCEPT_NAME}` directly after its "
                         "parameter list (question 2144: in C++ it keeps the platform's exception specification)")
    return text[:held.start(1)] + " " * len(NOEXCEPT_NAME) + text[held.end(1):], 1, None


# ---------------------------------------------------------------------------
# One header, a directory


def read_header(path: Path, shown: str, problems: Problems, require_needs: bool = False) -> list[Trusted]:
    try:
        text = path.read_text(encoding="utf-8")
    except (OSError, UnicodeDecodeError) as e:
        problems.add(shown, 1, f"cannot read the header: {e}")
        return []
    text = text.replace("\r\n", "\n")
    code, raw_tags, directives, comments = scan(text, shown, problems)
    check_directives(directives, shown, problems, code, require_needs)
    # spellings of `#` and of the pragma operator that the line reader above would not see as directives
    for n, line in enumerate(text.split("\n"), 1):
        if "%:" in line or "??=" in line:
            problems.add(shown, n, "a digraph or trigraph spelling of `#` in a shim header")
    for n, line in enumerate(code, 1):
        if re.search(r"\b_Pragma\b|\b__pragma\b", line):
            problems.add(shown, n, "a `_Pragma` operator in a shim header")
    statements = split_statements(code, shown, problems)

    tags: list[Tag] = []
    for lineno, rest in raw_tags:
        m = TAG_REST_RE.match(rest)
        if not m:
            p = TAG_PREFIX_RE.match(rest)
            if p and p.group("prefix") != "vlibc:":
                problems.add(shown, lineno, f"the tag's prefix is `{p.group('prefix')}`, "
                                            "it must be exactly `vlibc:`")
            else:
                problems.add(shown, lineno, "malformed tag, expected "
                                            "`// cerastes:trusted-contract vlibc: <name> <reason>`")
            continue
        if not m.group("reason"):
            problems.add(shown, lineno, f"the tag of `{m.group('name')}` has no reason text")
            continue
        tags.append(Tag(shown, lineno, m.group("name"), m.group("reason")))

    by_start: dict[int, Statement] = {}
    for st in statements:
        by_start.setdefault(st.start, st)

    tagged: set[int] = set()    # ids of the statements a tag claims
    result: list[Trusted] = []
    groups = 0                  # the helper groups taken out of trusted declarations
    for tag in tags:
        inside = [st for st in statements if st.start < tag.line <= st.end]
        if inside:
            problems.add(shown, tag.line, f"the tag of `{tag.name}` is inside a declaration "
                                          f"(which starts at line {inside[0].start})")
            continue
        st = by_start.get(tag.line + 1)
        if st is None:
            problems.add(shown, tag.line, f"the tag of `{tag.name}` is not directly above a declaration "
                                          "(the next line must start it)")
            continue
        tagged.add(id(st))
        if st.term != ";":
            problems.add(shown, st.start, f"the declaration of `{tag.name}` has a body: a trusted "
                                          "declaration is bodyless")
            continue
        if st.has_top_comma:
            problems.add(shown, st.start, f"the declaration under the tag of `{tag.name}` has more "
                                          "than one declarator")
            continue
        if re.match(r"extern\b", st.text.lstrip()):
            problems.add(shown, st.start, f"the declaration of `{tag.name}` begins with `extern`: declare it inside "
                                          "the header's `extern \"C\" { }` block under `#ifdef __cplusplus`, "
                                          "not with a one-line `extern` (the pairing check reads the block)")
            continue
        got, parenthesized = declarator(st.text)
        if got != tag.name:
            problems.add(shown, st.start, f"the tag names `{tag.name}` but the declaration below it "
                                          f"declares `{got if got else '(no function)'}`")
            continue
        if parenthesized and got not in PARENTHESIZED_NAMES:
            problems.add(shown, st.start, f"the declarator name `{tag.name}` is in parentheses: only "
                                          f"{', '.join(sorted(PARENTHESIZED_NAMES))} are declared so (decision 0075 item 14, P93 (b))")
            continue
        if got in PARENTHESIZED_NAMES and not parenthesized:
            problems.add(shown, st.start, f"`{tag.name}` is not declared with its name in parentheses (`(<name>)`): the macOS SDK "
                                          "makes it a function-like macro in C (decision 0075 item 14, P93 (b))")
            continue
        if not CONTRACT_RE.search(st.text):
            problems.add(shown, st.start, f"the declaration of `{tag.name}` is tagged trusted but carries "
                                          "no contract")
            continue
        if any((st.start, st.start_col) < c0 and c1 <= (st.end, st.end_col) for c0, c1 in comments):
            problems.add(shown, st.start, f"a comment inside the trusted declaration of `{tag.name}`: a `)` in "
                                          "it would end the reading of the contract's identifiers")
            continue
        st.text, taken, why = take_noexcept(st.text, tag.name, require_needs)
        if why is not None:
            problems.add(shown, st.start, why)
            continue
        groups += taken
        unreserved = unreserved_identifiers(st.text, void_parameters(st.text),
                                            ALLOWED_PLAIN_IDENTIFIERS_FORWARDS if require_needs
                                            else ALLOWED_PLAIN_IDENTIFIERS)
        for off, ident in unreserved:
            problems.add(shown, st.start + st.text.count("\n", 0, off),
                         f"the identifier `{ident}` in the contract of `{tag.name}` is not reserved: a contract "
                         "names its parameters `__name`, its result `__r` and uses `cerastes_*` functions, "
                         f"{'`nullptr`' if require_needs else '`NULL`'}, `false` or `true` only (decision 0047 item 1, "
                         "question 2146)")
        if unreserved:
            continue
        shape = void_pointer_problem(collapse(st.text))
        if shape is not None:
            problems.add(shown, st.start, f"`{tag.name}`: {shape}")
            continue
        declaration = collapse(st.text)
        bare = re.sub(rf"\(\s*{re.escape(got)}\s*\)", got, declaration, count=1) if parenthesized else declaration
        result.append(Trusted(tag.name, Path(shown).name, declaration, tag.reason, shown, tag.line,
                              extern_c=st.extern_c, bare=bare))

    for st in statements:
        if id(st) in tagged:
            continue
        if st.term == "}" and re.match(r"CERASTES_PURE\b", st.text.lstrip()):
            # a helper of the contracts: read positively or refused (decision 0075 item 14)
            name, why = helper_problem(collapse(st.text))
            if why is None and any((st.start, st.start_col) < c0 and c1 <= (st.end, st.end_col) for c0, c1 in comments):
                why = "it holds a comment"
            if why is None:
                unreserved = unreserved_identifiers(st.text)
                if unreserved:
                    why = f"the identifier `{unreserved[0][1]}` in its contract is not reserved"
            if why is not None:
                problems.add(shown, st.start, f"a function with a body that is not a helper of the allowed shape"
                                              f"{' (`' + name + '`)' if name else ''}: {why} (decision 0075 item 14)")
                continue
            result.append(Trusted(name, Path(shown).name, collapse(st.text), HELPER_REASON, shown, st.start,
                                  extern_c=st.extern_c, kind="helper", bare=collapse(st.text)))
        elif CONTRACT_RE.search(st.text):
            problems.add(shown, st.start, "a contract without a cerastes:trusted-contract tag directly "
                                          "above its declaration (M4.6 will add verified implementations "
                                          "with a marker of their own)")
        elif require_needs:
            got, _parenthesized = declarator(st.text)
            if not (st.term == ";" and not st.has_top_comma and got in UNTAGGED_NAMES.get(Path(shown).name, ())):
                problems.add(shown, st.start, f"a declaration{f' of `{got}`' if got else ''} without a tag in a shim "
                                              "header: beside the forwarder only the functions of UNTAGGED_NAMES are "
                                              "declared so (question 2144: it could change a function's type unread)")
    # a use of the helper macro anywhere else would change a declaration that is not read
    uses = sum(line.count(NOEXCEPT_NAME) for line in code)
    if uses > groups and not problems:
        at = next(n for n, line in enumerate(code, 1) if NOEXCEPT_NAME in line)
        problems.add(shown, at, f"`{NOEXCEPT_NAME}` is used other than after the parameter list of a trusted declaration "
                                "(question 2144)")
    return result


def check_forwarder(path: Path, shown: str, problems: Problems) -> None:
    """Decision 0083 item 4 (a): the shim directory's `cstdlib` is `//` comment lines and blank lines, then exactly
    FORWARDER_DIRECTIVES.  Anything else (a declaration, a contract, another macro, another include) is a problem."""
    try:
        text = path.read_bytes().decode("utf-8")
    except (OSError, UnicodeDecodeError) as e:
        problems.add(shown, 1, f"cannot read the header: {e}")
        return
    lines = text.replace("\r\n", "\n").split("\n")
    if lines.pop() != "":
        problems.add(shown, len(lines) + 1, "no newline at the end of vlibc's forwarder")
        return
    first = 0
    while first < len(lines) and (lines[first] == "" or
                                  (FORWARDER_COMMENT_RE.fullmatch(lines[first]) and "??" not in lines[first])):
        first += 1
    body = lines[first:]
    if body == list(FORWARDER_DIRECTIVES):
        return
    at = next((i for i, (a, b) in enumerate(zip(body, FORWARDER_DIRECTIVES)) if a != b),
              min(len(body), len(FORWARDER_DIRECTIVES)))
    want = f"`{FORWARDER_DIRECTIVES[at]}`" if at < len(FORWARDER_DIRECTIVES) else "the end of the file"
    problems.add(shown, first + at + 1, f"vlibc's forwarder is not its admitted text (decision 0083 item 4 (a)): "
                                        f"expected {want} here; after the `//` comment lines at its top, which end "
                                        "in no backslash, it holds exactly the directive lines of "
                                        "FORWARDER_DIRECTIVES")


def read_dir(include_dir: Path, problems: Problems) -> list[Trusted]:
    if not include_dir.is_dir():
        problems.add(str(include_dir), 0, "not a directory")
        return []
    headers = sorted(p for p in include_dir.iterdir() if p.is_file() and p.suffix == ".h")
    if not headers:
        problems.add(str(include_dir), 0, "no *.h files: not vlibc's shim directory?")
        return []
    # The library class is exactly this directory (decision 0046 item 3): cerastes trusts every file under
    # `<vlibc>/include/vlibc`, and a bare `<name>` reaches any file of it, so nothing else may be there.  A
    # subdirectory would put headers behind `<name/...>`; a file without the `.h` suffix could shadow a C++ header
    # such as `<array>`; and a header elsewhere under `<vlibc>/include` is reachable as `<vlibc/..>`'s sibling
    # without being read here (audit S1).
    for p in sorted(include_dir.iterdir()):
        if p.is_dir():
            problems.add(str(p), 0, "a subdirectory of the shim directory: every file there is a library file "
                                    "and only the headers of this directory are read")
        elif p.name == FORWARDER_NAME:
            check_forwarder(p, str(p), problems)
        elif p.suffix != ".h":
            problems.add(str(p), 0, "a file of the shim directory that is not a *.h header (it could shadow a "
                                    "standard header such as <array>)")
    real = include_dir.resolve()
    for p in sorted(real.parent.iterdir()):
        if p.name != real.name:
            problems.add(str(p), 0, f"a file or directory under {real.parent} other than {real.name}/: every "
                                    f"file under the vlibc include directory is a library file, and only "
                                    f"{real.name}/ is read")
    trusted: list[Trusted] = []
    seen: dict[str, Trusted] = {}
    # a shim directory with the forwarder is a vlibc of decision 0083, whose headers take only what they need from <stddef.h>
    forwards = (include_dir / FORWARDER_NAME).is_file()
    for h in headers:
        # fail closed: a header with no entry here would be read without the rules that its platform header needs
        if h.name not in SHIM_HEADERS and (forwards or h.name in C_STANDARD_HEADERS):
            problems.add(str(h), 0, f"a shim header that this script has no entry for (it knows "
                                    f"{', '.join(sorted(SHIM_HEADERS))}): add one, with the platform header's condition "
                                    "and the calls of its functions, before vlibc adds a header")
        for t in read_header(h, str(h), problems, forwards):
            if t.name in seen:
                first = seen[t.name]
                problems.add(t.file, t.line, f"`{t.name}` is {'defined' if t.kind == 'helper' else 'tagged'} twice (first at "
                                             f"{first.file}:{first.line})")
                continue
            seen[t.name] = t
            trusted.append(t)
    check_pairing(trusted, seen, problems)
    return sorted(trusted, key=lambda t: t.name)


def check_pairing(trusted: list[Trusted], seen: dict[str, Trusted], problems: Problems) -> None:
    """Decision 0048 item 2: every trusted `vlibc_<X>` has the contract of the trusted `<X>` of its header, and C linkage."""
    for t in trusted:
        if t.kind != "contract" or not t.name.startswith("vlibc_"):
            continue
        base = t.name[len("vlibc_"):]
        std = seen.get(base)
        if std is None:
            problems.add(t.file, t.line, f"`{t.name}` is tagged trusted but vlibc has no trusted `{base}` to pair it "
                                         f"with (decision 0048 item 2: a function implemented before its standard name "
                                         f"has a contract is declared without a contract and without a tag)")
            continue
        if std.header != t.header:
            problems.add(t.file, t.line, f"`{t.name}` is in {t.header} but its pair `{base}` is tagged in {std.header} "
                                         f"({std.file}:{std.line}): a pair is declared in one header")
            continue
        if t.line < std.line:
            problems.add(t.file, t.line, f"`{t.name}` is declared before its pair `{base}` ({std.file}:{std.line}): a pair "
                                         f"is declared after the standard name's redeclaration (decision 0048 item 2)")
            continue
        pattern = rf"(?<![A-Za-z0-9_]){re.escape(t.name)}(?![A-Za-z0-9_])"
        substituted = re.sub(pattern, base, t.declaration, count=1)
        if substituted != std.bare:
            problems.add(t.file, t.line, f"the declaration of `{t.name}` is not `{base}`'s ({std.file}:{std.line}) with "
                                         f"the name substituted: a pair carries the same contract token for token "
                                         f"(decision 0048 item 2); `{t.name}` reads `{t.declaration}`, "
                                         f"`{base}` reads `{std.declaration}`")
            continue
        if not t.extern_c:
            problems.add(t.file, t.line, f"`{t.name}` is not inside an `extern \"C\" {{ }}` block: it has no platform "
                                         "declaration to give it C language linkage in C++ (decision 0048 item 2)")
            continue
        t.paired = base


def listing(trusted: list[Trusted]) -> list[str]:
    return [f"{t.name} | {t.header} | {t.declaration} | {t.reason}" for t in trusted]


# ---------------------------------------------------------------------------
# Subcommands


def load(include_dir: str) -> list[Trusted] | None:
    problems = Problems()
    trusted = read_dir(Path(include_dir), problems)
    if problems:
        problems.report(sys.stderr)
        return None
    return trusted


def cmd_list(args) -> int:
    trusted = load(args.include_dir)
    if trusted is None:
        return 1
    for line in listing(trusted):
        print(line)
    return 0


def names_fragment(trusted: list[Trusted], include_dir: str) -> str:
    out = [f"// Generated by scripts/vlibc_contracts.py from {include_dir}; do not edit.\n"]
    out += [f'{{"{t.name}", "{t.header}", "{t.paired}"}},\n' for t in trusted if t.kind == "contract"]
    return "".join(out)


def cmd_names(args) -> int:
    trusted = load(args.include_dir)
    if trusted is None:
        return 1
    content = names_fragment(trusted, args.include_dir)
    out = Path(args.out)
    try:
        if out.exists() and out.read_text(encoding="utf-8") == content:
            return 0
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(content, encoding="utf-8")
    except OSError as e:
        print(f"{out}: cannot write: {e}", file=sys.stderr)
        return 1
    return 0


def committed_lines(path: Path) -> list[str]:
    out = []
    for line in path.read_text(encoding="utf-8").splitlines():
        if not line.strip() or line.lstrip().startswith("#"):
            continue
        out.append(line.rstrip())
    return out


def cmd_check(args) -> int:
    trusted = load(args.include_dir)
    if trusted is None:
        return 1
    path = Path(args.list)
    try:
        have = committed_lines(path)
    except (OSError, UnicodeDecodeError) as e:
        print(f"{path}: cannot read the committed list: {e}", file=sys.stderr)
        return 1
    want = listing(trusted)
    if have == want:
        return 0
    diff = difflib.unified_diff(have, want, fromfile=str(path), tofile=f"{args.include_dir} (current)",
                                lineterm="")
    for line in diff:
        print(line, file=sys.stderr)
    print(f"a trusted vlibc contract changed: review it (record 0030 item 5: the soundness-auditor "
          f"reads every trusted contract diff) and update {path}", file=sys.stderr)
    return 1


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description="vlibc's trusted contracts (decision 0046)")
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("names", help="write the encoder's reserved-name fragment")
    p.add_argument("--include-dir", required=True)
    p.add_argument("--out", required=True)
    p.set_defaults(fn=cmd_names)
    p = sub.add_parser("list", help="print the canonical listing of the trusted declarations")
    p.add_argument("--include-dir", required=True)
    p.set_defaults(fn=cmd_list)
    p = sub.add_parser("check", help="compare the listing with the committed file")
    p.add_argument("--include-dir", required=True)
    p.add_argument("--list", required=True)
    p.set_defaults(fn=cmd_check)
    args = ap.parse_args(argv)
    return args.fn(args)


if __name__ == "__main__":
    sys.exit(main())
