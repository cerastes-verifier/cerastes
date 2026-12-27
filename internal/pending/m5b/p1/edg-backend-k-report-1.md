# edg-backend-k, report 1: the gate of questions 1610 and 1611 is built; the sweep changes no test

`W` = worktree m5b, `S = W/build/m5b/p1`, `K = S/edg-backend-k`. [R] run or read here, [I] inferred.

## Outcome: READY. No existing test and no test of today changes its outcome; nothing for you to decide
- Gate in `src/driver/two_readings.cpp` (`evaluation_mode_findings`, `TwoReadings::check_evaluation_modes`), called in `verify_main.cpp` behind the pragma operator gate, before `refused_pragmas`. Both rules as the briefing states them.
- Sweep of everything, J's closed list and the gates together, against `S/proof-c1/c3a-*` [R]: 34,552 `.vpr`/map files (all but `MANIFEST`'s run id and the lock), 6,555 raw rejection outputs, `rejections.txt`, 195 other rejected runs: **identical** (paths normalized); 13,124 walker listings: 9 differ only in where a path wraps. 17,276 of 17,276 regenerated. No Silicon. The `.lock`/`MANIFEST` lines are the only file differences.
- `proof-c1.sh` itself ends "PROOF FAILED" with its default expectations on three entries of `fn_type_contract_owns_incomplete.c` (Commit 2's change); the same compare with `proof-c2.expected`: UNEXPECTED 0 (`K/compare-c2.log`). Readings sweep not run (no probe build).
- Refused [R]: x9 (closed list), x9_find, max, order_max (statement expression), nomode (closed list), u05 (lambda), b5, d3, v8, w2, w3 (closed list), J's 16 `u4/` find variants.
- System macros [R] (`K/mac/*.res`, C and C++, c3a binary against new): assert, errno, offsetof, va_*, htons/htonl, isdigit, tolower, memcpy, memset, strlen, NULL, EOF, printf, INT_MAX, malloc, stdint, roundup, MIN, FD_SET, CPU_SET, `__swab16`, PRId64, float macros, isnan: **no outcome differs**. Fortify on cannot be reached: `-D__OPTIMIZE__` is refused (reserved identifier). roundup and `__swab16` hold `__builtin_constant_p` and were refused already. macOS headers: not available here, not checked.
- `--selftest` 1358 pass (44 new: both gates on token texts); `format.sh --check` 174 conform; no warning. Silicon: 2 runs (assert.cpp, null.c: verified). counsel: 0. Not run: `run_tests.py`, the lint.

## Exact texts
`error #cerastes-unsupported_expression: a query of whether the code is evaluated at compile time (`<name>`): compilers may answer it differently (record 0020) is not supported by "cerastes verify" (decision 0012)`
`error #cerastes-unsupported_expression: a statement expression is not supported by "cerastes verify" (decision 0012)`
One report a line, then `N error(s) detected in the compilation of "<file>".`

## Newly refused (verified by c3a) [R], all as the rule says
`static_assert(__builtin_constant_p(1))` (C and C++), `static_assert(std::is_constant_evaluated())`, `(void)sizeof(({ int i = 0; i; }))` in C++. Also, from the rule's text [I]: a program's own identifier that holds `constant_evaluated`, and a C variable named `consteval` (no keyword in C).

## Notes
- A statement expression without a `;` is accepted (as the briefing says): a value needs the `;` in EDG, g++ 16 and clang 21 [R: `K/q/`], so such a group yields nothing.
- Where the query is a call under `sizeof`, or a `consteval` function, older rules report first (`side_effect_not_evaluated`, "a consteval function").
- Invariant 2: I added no test files. Candidates are in `K/t/` (list in `S/edg-backend-k-state.md`).
- The doc sentence you added to `verifying.adoc` reads "In C too: `std::is_constant_evaluated`, `if consteval`, ...": the first two are C++ only, and the statement expression (C++) is not named. Yours.

Patch (all unstaged `src`, J's too): `K/commit3c-src.diff`, applies to the index [R].
