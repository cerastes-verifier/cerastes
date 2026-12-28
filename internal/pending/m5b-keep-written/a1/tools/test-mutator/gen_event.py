#!/usr/bin/env python3
"""Writes the fork's tests of the pragma operator's event (record 0084, E).

python3 gen_event.py <dir>   writes the test files below <dir> (F/tests/tests/changes) and, beside <dir>, nothing else;
python3 gen_event.py <dir> --expected   also writes <name>.expected, the predicted lines, for review.

Every line of the listing is PREDICTED here from the source text (the line format is edg-backend-A3's), so a
difference from a recording is either a wrong position or chain, or a wrong prediction: read it against the text.
Each test exists twice, because "written at" is printed only where FULLY_RESOLVED_MACRO_POSITIONS is TRUE (the
standard suite configurations have it FALSE, cerastes's configuration TRUE).
"""
import pathlib
import re
import sys

PRIMARY = "primary"
SYS = "sys"

# ---- the sources ----------------------------------------------------------------------------------------------------
SYS_H = r'''#pragma GCC system_header
#define SYS_OP "push_macro(\"s1\")"
#define SYS_PR _Pragma("push_macro(\"s2\")")
#define SYS_ARG(x) _Pragma(x)
#define SYS_STRARG(x) _Pragma(#x)
#define SYS_STR(x) #x
#define SYS_MID(w) _Pragma(SYS_STR(push_macro(w)))
#define SYS_PASTE(x) _Pragma(L ## x)
'''

MS_SYS_H = r'''#pragma GCC system_header
#define SYS_OFF(n) __pragma(warning(disable : n))
'''

COMMON = r'''// The event of a pragma operator carries the macros that the tokens of its
// operand came through, and the positions of "(", the string and ")".
#include "pp-operand-sys.h"
#define OP "push_macro(\"E\")"
#define OP2 OP
#define OP3 OP2
#define PR(x) _Pragma(x)
#define PR2(x) PR(x)
#define STR(x) #x
#define PASTE(a, b) a##b
#define LP (
#define RP )
#define P _Pragma
#define TWICE_PR _Pragma(OP) _Pragma(OP2) _Pragma(OP3)
#define TWICE(x) x x
#define CNT(x) STR(x)
// the operand written directly
_Pragma("push_macro(\"a1\")")
// by a macro of the program
_Pragma(OP)
// by a macro's argument
PR("push_macro(\"a3\")")
// built by a stringized argument
_Pragma(STR(push_macro("a4")))
// built by a pasted token
_Pragma(PASTE(L, "push_macro(\"a5\")"))
// by nested macros
_Pragma(OP3)
PR2("push_macro(\"a7\")")
// by a system header's macro, as the operand and as the whole operator
_Pragma(SYS_OP)
SYS_PR
// a system header's macro with what the program wrote as its argument
SYS_ARG("push_macro(\"c2\")")
SYS_ARG(OP)
SYS_STRARG(push_macro("c3"))
SYS_MID("c4")
SYS_PASTE("push_macro(\"c5\")")
// "(" and ")" from other macros than the string
_Pragma LP "push_macro(\"b1\")" RP
_Pragma ( OP RP
_Pragma LP OP )
// the operator, "(", the string and ")" each on a line of its own
_Pragma
(
"push_macro(\"b2\")"
)
// the operator from a macro and the operand from the program
P("push_macro(\"b3\")")
// several events in one invocation, whose chains share storage
TWICE_PR
// an operator in a macro's argument that is expanded twice
TWICE(_Pragma("push_macro(\"c1\")"))
// "(" from a macro of the command line
_Pragma CMD_LP "push_macro(\"d1\")" )
// an operand that raises an event of its own: the operator's event comes first
_Pragma(CNT(__COUNTER__))
// a skipped group raises no event
#if 0
_Pragma("push_macro(\"zz\")")
SYS_PR SYS_PR
#endif
'''

# "(" and ")" from macros are not cases of __pragma: the front end rejects both.
MS = r'''// The Microsoft __pragma operator: its operand is a list of tokens, of
// which the event carries the first and the last.
#include "pp-operand-ms-sys.h"
#define NUM 4996
#define POP __pragma(warning(pop))
#define OFF(n) __pragma(warning(disable : n))
#define WARNING warning
#define PK 1
__pragma(warning(push))
__pragma(warning(disable : NUM))
__pragma(WARNING(push))
OFF(NUM)
POP
__pragma
(
warning(pop)
)
// a pragma that the front end reads: the operand's macro is expanded
__pragma(pack(push, PK))
__pragma(pack(pop))
// a system header's macro: the program's argument is a macro, then a number in
// the middle of the operand
SYS_OFF(NUM)
SYS_OFF(4997)
#if 0
__pragma(warning(disable : 1))
#endif
'''


# ---- positions ------------------------------------------------------------------------------------------------------
class Src:
    def __init__(self, name, text, prefix):
        self.name = name
        self.lines = prefix + text.split("\n")

    def line(self, key):
        hits = [i for i, ln in enumerate(self.lines, 1) if ln == key or (key.endswith("...") and ln.startswith(key[:-3]))]
        assert len(hits) == 1, (self.name, key, hits)
        return hits[0]

    def col(self, key, token, nth=1):
        ln = self.lines[self.line(key) - 1]
        at = -1
        for _ in range(nth):
            at = ln.index(token, at + 1)
        return at + 1


class Listing:
    def __init__(self, fr, primary, sysf, sysname):
        self.fr, self.files, self.sysname = fr, {PRIMARY: primary, SYS: sysf}, sysname
        self.out = []

    def at(self, spec):
        """spec = (file, line key, token[, nth]) or None (no position)."""
        if spec is None:
            return "no position"
        f, key, token, *nth = spec
        src = self.files[f]
        head = f"file {self.sysname} " if f == SYS else ""
        return f"{head}line {src.line(key)} column {src.col(key, token, *nth)}"

    def tok(self, outer, written="same"):
        """A token of the operand: outer = where it stands in the source (the outermost invocation for a token out of
        a macro), written = the place of the token's own text ("same": a token of the source text)."""
        s = self.at(outer)
        if written != "same" and self.fr:
            w = self.at(written)
            if w != s:
                s += f" written at {w}"
        return s

    def define(self, f, name):
        src = self.files[f]
        hits = [i for i, ln in enumerate(src.lines, 1) if re.match(rf"#define {name}\b", ln)]
        assert len(hits) == 1, (name, hits)
        head = f"file {self.sysname} " if f == SYS else ""
        return f"{head}line {hits[0]} column 9"

    def chain(self, outer, names):
        parts = []
        for n in names:
            if isinstance(n, tuple):
                # an entry that stands at a place of its own
                n, own = n
            else:
                own = outer
            if n in ("CMD_LP", "__COUNTER__", "_Pragma"):
                parts.append(f"{n} ({self.at(own)}; defined at no position)")
                continue
            f = SYS if n.startswith("SYS_") else PRIMARY
            parts.append(f"{n} ({self.at(own)}; defined at {self.define(f, n)})")
        return "[" + ", ".join(parts) + "]"

    def pragma(self, op, lp, s, rp, names, chain_at=None):
        self.out.append(f"preprocessing event: _Pragma at {self.at(op)}, lparen {lp}, string {s}, rparen {rp} in "
                        f"{self.chain(chain_at or op, names)}")

    def ms(self, op, lp, first, last, rp, names, chain_at=None):
        self.out.append(f"preprocessing event: __pragma at {self.at(op)}, lparen {lp}, tokens {first} to {last}, "
                        f"rparen {rp} in {self.chain(chain_at or op, names)}")


def listing_common(fr, primary, sysf):
    g = Listing(fr, primary, sysf, "pp-operand-sys.h")
    P, S, t = PRIMARY, SYS, g.tok

    def plain(key, names=(), op="_Pragma", nth=1):
        k = (P, key)
        g.pragma((*k, op), t((*k, "(")), t((*k, '"')), t((*k, ")", nth)), list(names))

    plain(r'_Pragma("push_macro(\"a1\")")', nth=2)
    # by a macro of the program
    k = (P, "_Pragma(OP)")
    d = (P, r'#define OP "push_macro(\"E\")"')
    g.pragma((*k, "_Pragma"), t((*k, "(")), t((*k, "OP"), (*d, '"')), t((*k, ")")), ["OP"], (*k, "OP"))
    # by a macro's argument
    k = (P, r'PR("push_macro(\"a3\")")')
    d = (P, "#define PR(x) _Pragma(x)")
    u = (*k, "PR")
    g.pragma(u, t(u, (*d, "(", 2)), t(u, (*k, '"')), t(u, (*d, ")", 2)), ["PR"])
    # stringized
    k = (P, '_Pragma(STR(push_macro("a4")))')
    u = (*k, "STR")
    g.pragma((*k, "_Pragma"), t((*k, "(")), t(u, (*k, "push_macro")), t((*k, ")", 3)), ["STR"], u)
    # pasted
    k = (P, r'_Pragma(PASTE(L, "push_macro(\"a5\")"))')
    u = (*k, "PASTE")
    g.pragma((*k, "_Pragma"), t((*k, "(")), t(u, (*k, "L,")), t((*k, ")", 3)), ["PASTE"], u)
    # nested
    k = (P, "_Pragma(OP3)")
    u = (*k, "OP3")
    g.pragma((*k, "_Pragma"), t((*k, "(")), t(u, (P, r'#define OP "push_macro(\"E\")"', '"')), t((*k, ")")),
             ["OP3", "OP2", "OP"], u)
    k = (P, r'PR2("push_macro(\"a7\")")')
    u = (*k, "PR2")
    d = (P, "#define PR(x) _Pragma(x)")
    g.pragma(u, t(u, (*d, "(", 2)), t(u, (*k, '"')), t(u, (*d, ")", 2)), ["PR2", "PR"])
    # system header's macro
    k = (P, "_Pragma(SYS_OP)")
    u = (*k, "SYS_OP")
    g.pragma((*k, "_Pragma"), t((*k, "(")), t(u, (S, r'#define SYS_OP "push_macro(\"s1\")"', '"')), t((*k, ")")),
             ["SYS_OP"], u)
    u = (P, "SYS_PR", "SYS_PR")
    d = (S, r'#define SYS_PR _Pragma("push_macro(\"s2\")")')
    g.pragma(u, t(u, (*d, "(")), t(u, (*d, '"')), t(u, (*d, ")", 2)), ["SYS_PR"])
    # the program's text as the argument of a system header's macro: the operator stands in the program's line
    arg = (S, "#define SYS_ARG(x) _Pragma(x)")
    k = (P, r'SYS_ARG("push_macro(\"c2\")")')
    u = (*k, "SYS_ARG")
    g.pragma(u, t(u, (*arg, "(", 2)), t(u, (*k, '"')), t(u, (*arg, ")", 2)), ["SYS_ARG"])
    k = (P, "SYS_ARG(OP)")
    u = (*k, "SYS_ARG")
    g.pragma(u, t(u, (*arg, "(", 2)), t(u, (P, r'#define OP "push_macro(\"E\")"', '"')), t(u, (*arg, ")", 2)),
             ["SYS_ARG", "OP"])
    k = (P, 'SYS_STRARG(push_macro("c3"))')
    u = (*k, "SYS_STRARG")
    d = (S, "#define SYS_STRARG(x) _Pragma(#x)")
    g.pragma(u, t(u, (*d, "(", 2)), t(u, (*k, "push_macro")), t(u, (*d, ")", 2)), ["SYS_STRARG"])
    k = (P, 'SYS_MID("c4")')
    u = (*k, "SYS_MID")
    d = (S, "#define SYS_MID(w) _Pragma(SYS_STR(push_macro(w)))")
    g.pragma(u, t(u, (*d, "(", 2)), t(u, (*d, "push_macro")), t(u, (*d, ")", 4)), ["SYS_MID", "SYS_STR"])
    k = (P, r'SYS_PASTE("push_macro(\"c5\")")')
    u = (*k, "SYS_PASTE")
    d = (S, "#define SYS_PASTE(x) _Pragma(L ## x)")
    g.pragma(u, t(u, (*d, "(", 2)), t(u, (*d, "L ##")), t(u, (*d, ")", 2)), ["SYS_PASTE"])
    # "(" and ")" from other macros
    lpd, rpd = (P, "#define LP (", "("), (P, "#define RP )", ")")
    opd = (P, r'#define OP "push_macro(\"E\")"', '"')
    k = (P, r'_Pragma LP "push_macro(\"b1\")" RP')
    g.pragma((*k, "_Pragma"), t((*k, "LP"), lpd), t((*k, '"')), t((*k, "RP"), rpd), ["LP", "RP"], (*k, "LP"))
    # (the two entries of this chain stand at their own places: patched below)
    g.out[-1] = g.out[-1][:g.out[-1].index(" in [")] + " in [" + \
        g.chain((*k, "LP"), ["LP"])[1:-1] + ", " + g.chain((*k, "RP"), ["RP"])[1:]
    k = (P, "_Pragma ( OP RP")
    g.pragma((*k, "_Pragma"), t((*k, "(")), t((*k, "OP"), opd), t((*k, "RP"), rpd), ["OP"], (*k, "OP"))
    g.out[-1] = g.out[-1][:-1] + ", " + g.chain((*k, "RP"), ["RP"])[1:]
    k = (P, "_Pragma LP OP )")
    g.pragma((*k, "_Pragma"), t((*k, "LP"), lpd), t((*k, "OP"), opd), t((*k, ")")), ["LP"], (*k, "LP"))
    g.out[-1] = g.out[-1][:-1] + ", " + g.chain((*k, "OP"), ["OP"])[1:]
    # four lines
    g.pragma((P, "_Pragma", "_Pragma"), t((P, "(", "(")), t((P, r'"push_macro(\"b2\")"', '"')), t((P, ")", ")")), [])
    # the operator from a macro
    k = (P, r'P("push_macro(\"b3\")")')
    u = (*k, "P")
    g.pragma(u, t((*k, "(")), t((*k, '"')), t((*k, ")", 2)), ["P"])
    # several events in one invocation
    k = (P, "TWICE_PR")
    u = (*k, "TWICE_PR")
    d = (P, "#define TWICE_PR _Pragma(OP) _Pragma(OP2) _Pragma(OP3)")
    # each chain holds the macros of its own operand, not those of the operators before it
    chains = [["TWICE_PR", "OP"], ["TWICE_PR", "OP2", "OP"], ["TWICE_PR", "OP3", "OP2", "OP"]]
    for n, names in enumerate(chains, 1):
        g.pragma(u, t(u, (*d, "(", n)), t(u, opd), t(u, (*d, ")", n)), names)
    # expanded twice
    k = (P, r'TWICE(_Pragma("push_macro(\"c1\")"))')
    u = (*k, "TWICE")
    for _ in range(2):
        g.pragma(u if not fr else u, t(u, (*k, "(", 2)), t(u, (*k, '"')), t(u, (*k, ")", 2)), ["TWICE"])
    # the command line's "("
    k = (P, r'_Pragma CMD_LP "push_macro(\"d1\")" )')
    g.pragma((*k, "_Pragma"), t((*k, "CMD_LP"), None), t((*k, '"')), t((*k, ")", 2)), ["CMD_LP"], (*k, "CMD_LP"))
    # an operand with an event of its own: the operator's event comes first, the inner
    # one's chain holds the operator
    k = (P, "_Pragma(CNT(__COUNTER__))")
    u = (*k, "CNT")
    d = (P, "#define CNT(x) STR(x)")
    g.pragma((*k, "_Pragma"), t((*k, "(")), t(u, (*k, "__COUNTER__")), t((*k, ")", 2)), ["CNT", "__COUNTER__", "STR"], u)
    g.out.append(f"preprocessing event: __COUNTER__ at {g.at(u)} in {g.chain(u, [('_Pragma', (*k, '_Pragma')), 'CNT'])}")
    return g.out


def listing_ms(fr, primary, sysf):
    g = Listing(fr, primary, sysf, "pp-operand-ms-sys.h")
    P, S, t = PRIMARY, SYS, g.tok
    numd = (P, "#define NUM 4996", "4996")
    k = (P, "__pragma(warning(push))")
    g.ms((*k, "__pragma"), t((*k, "(")), t((*k, "warning")), t((*k, ")")), t((*k, ")", 2)), [])
    k = (P, "__pragma(warning(disable : NUM))")
    g.ms((*k, "__pragma"), t((*k, "(")), t((*k, "warning")), t((*k, ")")), t((*k, ")", 2)), [])
    k = (P, "__pragma(WARNING(push))")
    g.ms((*k, "__pragma"), t((*k, "(")), t((*k, "WARNING")), t((*k, ")")), t((*k, ")", 2)), [])
    k = (P, "OFF(NUM)")
    u = (*k, "OFF")
    d = (P, "#define OFF(n) __pragma(warning(disable : n))")
    g.ms(u, t(u, (*d, "(", 2)), t(u, (*d, "warning")), t(u, (*d, ")", 2)), t(u, (*d, ")", 3)), ["OFF", "NUM"])
    k = (P, "POP")
    u = (*k, "POP")
    d = (P, "#define POP __pragma(warning(pop))")
    g.ms(u, t(u, (*d, "(")), t(u, (*d, "warning")), t(u, (*d, ")")), t(u, (*d, ")", 2)), ["POP"])
    g.ms((P, "__pragma", "__pragma"), t((P, "(", "(")), t((P, "warning(pop)", "warning")),
         t((P, "warning(pop)", ")")), t((P, ")", ")")), [])
    k = (P, "__pragma(pack(push, PK))")
    g.ms((*k, "__pragma"), t((*k, "(")), t((*k, "pack")), t((*k, ")")), t((*k, ")", 2)), ["PK"], (*k, "PK"))
    k = (P, "__pragma(pack(pop))")
    g.ms((*k, "__pragma"), t((*k, "(")), t((*k, "pack")), t((*k, ")")), t((*k, ")", 2)), [])
    d = (S, "#define SYS_OFF(n) __pragma(warning(disable : n))")
    for key, names in (("SYS_OFF(NUM)", ["SYS_OFF", "NUM"]), ("SYS_OFF(4997)", ["SYS_OFF"])):
        u = (P, key, "SYS_OFF")
        g.ms(u, t(u, (*d, "(", 2)), t(u, (*d, "warning")), t(u, (*d, ")", 2)), t(u, (*d, ")", 3)), names)
    return g.out


# ---- the files ------------------------------------------------------------------------------------------------------
CXX = "--c++20 --gnu_version=150000:--c++20 --clang_version=210108"
CC = "--c17 --gnu_version=150000:--c23 --clang_version=210108"
TESTS = [
    # stem, extension, options, remark, body, header name, header, listing, extra options, extra requires
    ("GH-pp-events-operand", "cpp", CXX, "Preprocessing events: the operand of a pragma operator", COMMON,
     "pp-operand-sys.h", SYS_H, listing_common, "-DCMD_LP=(", ()),
    ("GH-pp-events-operand-c", "c", CC, "Preprocessing events: the operand of a pragma operator in C", COMMON,
     "pp-operand-sys.h", SYS_H, listing_common, "-DCMD_LP=(", ()),
    ("GH-pp-events-operand-ms", "cpp", "--microsoft --c++20",
     "Preprocessing events: the operand of the Microsoft __pragma operator", MS,
     "pp-operand-ms-sys.h", MS_SYS_H, listing_ms, "", ()),
]


def build(stem, ext, options, remark, body, hname, header, listing, extra, requires, fr):
    head = ["//type:fp", f"//options:{options}",
            "//options_all:--list_preprocessing_events" + (f" {extra}" if extra else ""),
            f"//remark:[GH #?] {remark}" + (", with the places of the tokens' own text" if fr else ""),
            "//require:INCLUDE_EDG_TEST_ATTRIBUTES 1", f"//require:FULLY_RESOLVED_MACRO_POSITIONS {int(fr)}"]
    head += [f"//require:{r}" for r in requires]
    head += [f"//source_files:{hname}", f"//cases:{len(options.split(':'))}"]
    tail = ["// 12/27/26  [GH #?]", "//"]

    def assemble(match):
        return head + match + tail

    # The line numbers depend on the header lines, which do not depend on the positions: two passes.
    n_head = len(assemble(["//match_regex:"]))
    primary = Src(stem, body, [""] * n_head)
    sysf = Src(hname, header, [])
    lines = listing(fr, primary, sysf)
    rx = (r"\A(?:(?!preprocessing event:)[\s\S])*" + "".join(re.escape(ln).replace("\\ ", " ").replace("\\#", "#")
                                                             + r"\n" for ln in lines)
          + r"(?![\s\S]*preprocessing event:)")
    text = "\n".join(assemble([f"//match_regex:{rx}"])) + "\n" + body
    name = f"{stem}{'-written' if fr else ''}.sft.{ext}"
    return name, text, lines


def main(out, want_expected):
    out = pathlib.Path(out)
    out.mkdir(parents=True, exist_ok=True)
    for t in TESTS:
        for fr in (False, True):
            name, text, lines = build(*t, fr=fr)
            (out / name).write_text(text)
            if want_expected:
                (out / f"{name}.expected").write_text("\n".join(lines) + "\n")
        (out / t[5]).write_text(t[6])


if __name__ == "__main__":
    main(sys.argv[1], "--expected" in sys.argv[2:])
