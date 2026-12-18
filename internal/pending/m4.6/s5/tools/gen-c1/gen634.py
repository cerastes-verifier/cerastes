import os
W = "/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/"
H = W + "tests/scalar/headers/"
N = W + "tests/scalar/negative/"
FUNC = "static inline int %s(int x)\n{\n  return x;\n}\n"
made = []
# A header that ends without a newline makes EDG print warning #1-D (last_line_incomplete) in the header, and the
# harness cannot list a warning of a header (tests/README.md: `@ <file>:L<n>` is not for frontend-* lines), so the
# header cases all end with a newline; the primary-file controls list their own warning.


def header(name, fname, last, extra=""):
    txt = extra + FUNC % fname + last + "\n"
    with open(H + name, "w") as f:
        f.write(txt)
    return txt.count("\n")


def test(name, hdr, lineno, pins, prereg, include=None):
    include = include or hdr
    body = f'''// expect: rejected cerastes-line_directive_in_verify @ tests/scalar/headers/{hdr}:L{lineno}
// mode: c23, c++20
// twin: tests/scalar/header_use.c
// Pins: {pins}
// Pre-registered from decision 0011 item 4 and question 634 (owner answer (a): line_directive_in_verify walks the source-file records), before the fix and before any run on it: {prereg}
#include <cerastes.h>

#include "../headers/{include}"

int use(int x)
    CERASTES_REQUIRES(x >= 0)
{{
  return x;
}}
'''
    with open(N + name, "w") as f:
        f.write(body)
    made.append(name)


n = header("line_marker_last.h", "last_marker_h", '# 1 "x.h"')
test("reject_header_linemarker_last.c", "line_marker_last.h", n,
     "0011 item 4 (question 634, SYS3's q16b.c): a linemarker on the last line of a quoted program header (no line follows it) is refused at that line in the header; before the fix the run reached Silicon (exit 3 through the hook, on the session-5 base binary)",
     "rejected cerastes-line_directive_in_verify at the directive's line in the header (5), the header's last line")
n = header("line_directive_last.h", "last_line_h", '#line 200')
test("reject_header_line_last.c", "line_directive_last.h", n,
     "0011 item 4 (question 634): a #line directive on the last line of a quoted program header is refused at that line in the header (before the fix it reached Silicon: the record walk, not the directive, was missing)",
     "rejected cerastes-line_directive_in_verify at the directive's line in the header (5)")
n = header("line_marker_last_flag3.h", "last_marker_flag3_h", '# 1 "x.h" 3')
test("reject_header_linemarker_last_system_flag.c", "line_marker_last_flag3.h", n,
     "0011 item 4 (question 634): a linemarker with the system flag (3) on a header's last line: a user header cannot make later lines a system file, and the directive is refused wherever it stands",
     "rejected cerastes-line_directive_in_verify at the directive's line in the header (5)")
n = header("line_marker_last.h", "last_marker_h", '# 1 "x.h"')
with open(H + "line_marker_last_outer.h", "w") as f:
    f.write('#include "line_marker_last.h"\n\nstatic inline int outer_marker_h(int x)\n{\n  return last_marker_h(x);\n}\n')
test("reject_header_linemarker_last_nested.c", "line_marker_last.h", n,
     "0011 item 4 (question 634): the header whose last line is a linemarker is reached through another quoted header, whose own lines follow the include (the includer resumes after the nested one); the error is reported in the nested header",
     "rejected cerastes-line_directive_in_verify at the nested header's directive line (5)", include="line_marker_last_outer.h")


def primary(name, last, trailing_nl, pins, prereg):
    warn = "" if trailing_nl else "// expect: frontend-warning last_line_incomplete @ L{L}\n"
    pre = f'''// expect: rejected cerastes-line_directive_in_verify @ L{{L}}
{warn}// mode: c23, c++20
// twin: tests/scalar/if_else.c
// Pins: {pins}
// Pre-registered from decision 0011 item 4 and question 634 (a control of the walk of the primary file: it already refuses these today, but at the line BEFORE the directive, see the report): {prereg}
#include <cerastes.h>

int renumbered(int x)
    CERASTES_REQUIRES(x >= 0)
{{
  return x;
}}
'''
    n = (pre.count("\n") + 1)
    txt = pre.replace("{L}", str(n)) + last + ("\n" if trailing_nl else "")
    with open(N + name, "w") as f:
        f.write(txt)
    made.append(name)


primary("reject_line_directive_last.c", "#line 100", False,
        "0011 item 4: a #line directive on the primary file's own last line (no newline after it) is refused at that line; the front end's warning for the missing newline is listed",
        "rejected cerastes-line_directive_in_verify at the directive's line (the last line); the base binary reports it one line earlier (the closing brace)")
primary("reject_linemarker_last.c", '# 1 "x.h"', False,
        "0011 item 4: a linemarker on the primary file's own last line (no newline after it) is refused at that line; the missing-newline warning is listed",
        "rejected cerastes-line_directive_in_verify at the last line; the base binary reports it one line earlier")
primary("reject_linemarker_last_nl.c", '# 1 "x.h"', True,
        "0011 item 4: a linemarker on the primary file's own last line, with a newline after it, is refused at that line",
        "rejected cerastes-line_directive_in_verify at the last line; the base binary reports it one line earlier")
print(made)
