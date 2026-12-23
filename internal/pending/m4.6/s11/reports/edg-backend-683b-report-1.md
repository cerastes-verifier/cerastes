# edg-backend-683b report 1 (M4.6 session 11): c3c

**Outcome.** c3c is frozen (`frozen/c3c`, sources `c3c-src/`, 683's commit = c3c minus c2d). H1, H2, H3, H4 are refused, the three
additions are in. No existing test changed. No commit; no process of mine is running. All [R] unless marked.

## Built
- (c), (d): every macro of a verified file or the command line with such a constant is one error at its `#define` (none for `-D`); the
  condition that reaches it is not reported again. A system macro's constant is reported at the condition, as before.
- (f): `refused_paste`. Accepted on a line: an object-like system macro, or `NAME(number)` with a function-like system macro; every
  other reached `##`/`%:%:` refuses the line. Also a program macro that a system file's `#if` expands
  (`program_macros_in_protected_conditions`): its list passes the same rules, refused at its `#define`.
- (g): the operand is one identifier; object-like, not predefined, every definition one plain string (or one such macro). The `<`
  rule is gone (subsumed).
- GNU comma: in a system condition, refused at the program's `#define` (through the reach); a use on a line that is no valid UTF-8
  is refused. The wrong comment is corrected.

## Shapes narrower than the rule's words (yours to accept and put in the record; all fail closed)
1. The object-like system macro must have its list in parentheses (as `SIZE_MAX`, `UINT64_MAX`, `INT64_MIN`), so that no token after
   it can become an argument of what it expands to.
2. `NAME(number)`: nothing it reaches may paste with written text on the LEFT (`u ## c`), so every paste starts with the number.
   "Plain number" is ASCII letters and digits starting with a digit (no `'`, `.`, sign).
3. `defined X` is exempt from (f) only when nothing but `defined`s and their operands precede it on the line.
4. In a system condition's program macro, `NAME(number)` is not accepted.

## The front end's column (addition 2, probed with a temporary print, removed)
`r->start` is the PHYSICAL line (after splices too) and the column counts characters from 1: a valid multibyte character is 1, a tab
is 1, a BOM none, CR LF as LF, a byte that is no UTF-8 is 1 each. `offset_of` skips continuation bytes, so only the last differs
(`/* \x80 */` shifted the window by one). The check covers the call's physical lines and those a splice joins to the first.

## Checks
- Build -Werror clean; driver self-test 905 passed; `scripts/format.sh --check` 141 conform.
- Every untracked and `source_*`/`pp_*`/`config_read_*` test and doc example, hook runs: 462, each as its header says (6 name a
  header file in `expect:`, compared by hand); Job C's 49 are among them.
- Sweep, 438 tracked files with a trigger, 711 runs, tags and lines: none differs (626 against base; 85 runs of 679's committed
  tests against c2d; `edg-backend-683b/sweep-base-c3c.txt`, `sweep-c2d-c3c.txt`).
- System headers (the all-headers C and C++ files, feature macros defined, and a file of conditions over limits/stdint/wchar/signal
  macros and `defined(INT64_C)`): no refusal by these rules.
- Audit B's probes: every refusal wanted is there; `COUNT(E)` with an empty `E` stays accepted and is alike in all three.
- NOT run: check.sh, run_tests.py (so warnings and native-ok are unchecked), harness/vir/walk self-tests, lint, build_docs.sh.

## To know (over-refusals, extra errors)
- `cond_sys.c` (`#define _POSIX_C_SOURCE (COUNT() ...)`) gives TWO errors, at `COUNT`'s `#define` and at `_POSIX_C_SOURCE`'s: both
  are program macros that the system condition expands.
- `#if SIZE_MAX == UINT64_C(18446744073709551615)` is refused by (d) (Audit's O5, as c3b). `#include FT_X` with `<...>` is refused (O4).
- A program macro named as a parameter of a system constant's chain (`#define c ...`) makes `UINT64_MAX` in a condition refused.
- A computed include in a skipped group whose macro is not defined there or anywhere is refused.

## Yours
- Record 0011 item 4: the four shapes above; (f)'s old last sentence (Audit S2). The page: Audit S4's list, (g)'s form, the
  system-condition rule, (c)/(d) in every macro. `internal/encoding.md` is updated.
