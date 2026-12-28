# test-mutator-c report 1 (S15 session 4, briefing 3 step 1: Commit 6; 06:45Z 2026-12-28)

Outcome: the three page examples are in the worktree and pass on frozen/c6b in both modes (18 passed, 0 failed, native-ok included) [R `test-mutator-c/logs/ex-run.log`]; no wrong program verified; no existing `expect:` line touched. Counsel calls: none. No process left.

## Files (under doc/modules/ROOT/examples/annotations/) [R]
- `string_result.c` (verified, native-ok; `find`, `length`, caller `value_length(const char *line)` passing `p` on under `p != NULL`).
- `string_result_error.c` (same caller without the null test; twin of `string_result.c`; two errors at L44 `return length(p);`):
  - `string_result_error.c:44: error: out-of-bounds: passes `p` as a string, but it points outside the string `line` this function was given (past its terminator or before its start)`
  - `string_result_error.c:44: error: permission: calls `length`, which needs to read the range the pointer points to, without the permission to read it`
- `string_result_loop.c` (verified, native-ok; `count_colons`, `const char *p = find(s + i, ':');` in the body, `i = (size_t)(p - s) + 1`). About 10 s per mode, as the other two.
- `tests/README.md`: the `memory/` row names `str_result_*`.

## What the loop example needs, for the page [R: probes on c6b, `test-mutator-c/logs/loop_*`]
- `requires cerastes_strlen(s) <= PTRDIFF_MAX` (`<stdint.h>`). Without it: `:39: error: overflow: the difference `p - s` may not fit in `long``.
- The test `p == NULL || *p == 0`: `find`'s contract does not say that `*r == c`, so with `p == NULL` alone the loop invariant is not preserved (`invariant-preserved`). Alternative not taken (it would change `find` in this file only): `r < s + cerastes_strlen(s)` in `find`; with it the invariant error is gone [R]; with the bound too it was not run [I: verifies].

## Contracts that run (`run_contracts.py --sweep --level N`, 12 Part S positives with a `main` and the 2 examples; -O0 and -O2) [R `logs/contracts-l*.log`]
- Level 1: 13 same, 1 no-base (`bodyless`, link error without the opt-in, as expected of a function with no body), 0 stopped or different.
- Level 2 on the programs as written: 13 refused by GCC ("a value parameter used in a postcondition must be const"), 1 no-base: level 2 checks nothing there.
- Level 2 on scratch copies with the value parameters made `const` (`test-mutator-c/l2/`): 13 same, 1 no-base, 0 stopped or different.

## Also
- `run_tests.py --check-headers` on the worktree: 15625 of 15625 ok [R `logs/headers.log`].
- Not run: the `str_result_*` tests on c6b (report b-2 ran them on frozen/s1).
