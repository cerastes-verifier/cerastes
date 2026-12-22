# edg-backend-683 report 1 (M4.6 session 11): c2b, c2d (679's commit), c3 (683)

All [R] unless marked. No commit. No process of mine is running. W = the m4.6 worktree, S = W/build/m4.6/s11.

## Builds
- `frozen/c2b` (`c2b-src/`): c2 + command-line macro ambiguity at the last gate (684) + a null character shown as a blank in the excerpt
  (our code, diagnostics.cpp `source_line`; no front-end change). Self-test 783.
- `frozen/c2d` (`c2d-src/`): **679's commit is cut from this**: c2b + audit A's B1, B2, B3, S2. Self-test 800, format 141 conform.
- `frozen/c3` (worktree `src/`; copy `edg-backend-683/c3-src-copy/`): **683's commit is c3 minus c2d**: annotation_checks.{cpp,h},
  encode.cpp, macro_channel.cpp, pp_scan.{cpp,h}, diagnostics.def, selftest.cpp, internal/encoding.md. Self-test 872, format 141 conform.

## Existing tests
- Base (session start) against c3, hook runs, diagnostics' tags and lines: 163 runs over every TRACKED test and doc example with a trigger
  (`#if`/`#elif`, `__LINE__`, push/pop_macro, `, ##`, `-D`, raw strings, computed includes, and includers of such headers): **163 same, 0 differ**
  (`edg-backend-683/sweep-base-c3.txt`). c2d lies between the two. Not the whole suite.
- The new tests (`source_*`, `pp_*`, `config_read_*`, the doc example): 376 hook runs on c3, each as its header says (`expect-c3.txt`).
- Not run: check.sh, run_tests.py (so warnings and native-ok are not checked), harness/vir/walk/checks self-tests, build_docs.sh.

## (a) the GNU comma, what I built
Refused per use, at the line of the outermost invocation, unless the call is WRITTEN IN THE PROGRAM'S TEXT (its name and `)` lie inside the
outermost invocation: a direct call, or one inside another macro's argument such as `assert(F(0) == 1)` or a `CERASTES_REQUIRES(..)`) and its
variadic argument is omitted with every named parameter given, or holds a token as written. I accept the argument case: gcc 16, clang 21 and
EDG agree there for c23 and c++20 (`edg-backend-683/gnu/g.c`, `h.c`). Refused although harmless: a call written in a replacement list
(`#define R (F(1))`). Unused definitions are accepted. A condition that reaches the form: refused at its line. A `-D` macro with the form: at
the use, nothing at its definition. Records exist for calls inside attribute arguments (probed both ways).

## Audit and 683 items
- B1: exactly your rule. It also refuses a splice between `)` and the delimiter, or inside it, which the auditor found read alike
  (over-refusal, contrived). B2: basic characters, no splice. B3 done. S2 stated in pp_scan.h. All of `audits/a/` b3, b4, b8, b10, b11 that
  reached Viper is now refused but `cinc0.c` and `delim_apos.cpp` (controls) (`audit-c2d.txt`).
- B4 (g): a computed include reaching a macro whose list holds `<`; b13 probes all refused (`analyst-c3.txt`).
- N1: from 2^63 a constant is accepted only if it is unsigned (non-decimal or `u`) AND its suffix is only `u`/`l`: the probe found `wb`, `z`,
  `uz` (gcc) and decimal `L`/`LL` differ. **A system file's macro is exempt from the 2^63 part** (char constants and above 2^64 - 1 only): glibc's
  `UINT64_MAX` holds a bare `18446744073709551615` as a paste argument, and `#if SIZE_MAX == UINT64_MAX` would be refused.
- cpu/machine/system: confirmed gcc predefines exactly these (probe over 21 names); `#assert` agrees in both.

## Residuals for the record (both reach "verified" with a wrong postcondition)
1. A system macro's paste fed with the program's pieces: `#include <stdint.h>` / `#if __CONCAT(u, 'a') - 98 > 0` (`p/res.c`: c3 reaches Viper
   with `ensures r == 0`; gcc and clang return 1). Contrived; reserved name. Closing it: refuse a condition that names a function-like system
   macro reaching a paste, but the INT*_C constant macros (not built).
2. Stated already: `__LINE__` formed by a paste; two `#pragma once` copies with one mtime.

## Choices you should know
- All 683 causes are reported at the last gate (after the configuration rule and the command-line ambiguities), one cause per line. So a
  program with another error shows only that one, and `cerastes-fe` never reports them.
- The shared reader now sees `args /* c */ ...` as a named variadic parameter. This also strengthens the older unchecked-paste rule
  (`## args` is then `preprocessor_state_change`; before, it was missed). Fail closed; no test changed.
- `__LINE__` among the identifier runs of a raw string or character literal is refused too, as the other name rules.
- A `-D` macro's constants and predicate names count only when a condition reaches it; its `__LINE__` counts used or not.
- c3 changes the tag's message to "do not all read and evaluate this text the same way ... (decisions 0011 item 4 and 0074 item 18)".
- The user page needs: (a)'s per-use rule, (b) to (g), the last-gate reporting, and c2d's three raw-string/include refusals.
