# edg-backend-683b report 2 (M4.6 session 11): c3d

**Outcome.** N1 is refused: clause (h) is built, frozen `frozen/c3d` (README written), sources `c3d-src/` (683's commit = c3d minus
c2d). No existing test changed. No commit; no process of mine is running. All [R].

## Built
`pp_defined_uses` reads each condition line and each replacement list; `refused_defined` judges a condition. Refused at the line: a
`defined` inside a parenthesis that can be a call's (opened after a name or a value), one followed by anything but a name, `(name)` or
the end of the list, a name inside such a parenthesis that reaches a `defined`, and a reached list with unbalanced parentheses where a
`defined` is reached.

## Your two questions
- `#define HAS_X (defined(X) && X > 3)` / `#if HAS_X` with `X` = `extern`: the three agree (C23, C++20), so it stays accepted.
  (Live, gcc and clang warn `-Wexpansion-to-defined` under `-Wextra`.)
- Accepted, as simple: the operand may be a parameter (`#define D(x) defined x`, `D(FOO)`), `#define D defined(FOO)`, and
  `#define D defined` / `#if D FOO`. 11 such shapes agree in all three. `E(not defined FOO)` in C++ is refused.

## Narrower or wider than your wording (for the record; fail closed)
1. A program macro that a SYSTEM condition expands may reach no `defined` at all: the system line is not read, so whether the macro
   stands in an argument there is unknown.
2. The unbalanced-list rule covers every list the line reaches, not only the list that holds the `defined` (Audit's fix): otherwise
   `#define OPEN E(` / `#define CLOSE )` / `#if OPEN defined FOO CLOSE` passes.
3. In C++ the operators spelled as words (`not`, `and`, ...) count as operators before a `(`; in C they are names (iso646 macros), so
   `not (defined A)` is refused in C.

## Item 2: a name that a system condition forms by pasting
It reaches the program-macro check. Probe with temporary code, removed and rebuilt before the freeze (a header marked protected, a
print of the macros found): `PROG_x`, `Q_x`, `R_x` formed by a function-like, a two-level and an object-like paste on `#if` lines all
have invocation records (`edg-backend-683b/probe2/`). It was a header forced to "protected", not a real system include.

## Checks
- -Werror clean; driver self-test 936; format 141 conform.
- Hook runs on every untracked and `source_*`/`pp_*`/`config_read_*` test: 484, each as its header says (6 by hand, as before).
- Sweep, 514 tracked files with a trigger (now `defined` too), 823 runs: none differs (737 against base, 86 against c2d).
- System headers: no refusal. Audit C's `d/` probes, `glibc_pre.c` and both `full/n1_*`: refused where the natives differ, accepted
  where the report says they must stay.
- NOT run: check.sh, run_tests.py, harness/vir/walk self-tests, lint, build_docs.sh.
