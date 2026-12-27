# test-mutator-d, M4.5e1f s1: report 1 (a3 briefing, items 1 and 2), 2026-12-27T01:57Z

W = the m4.5e1f worktree, D = S/d-wt. No existing `expect:` line, golden or script changed. No commit. No counsel call.

## Item 1: the pin of question 1917 (W/tests)
- `tests/memory/negative/range_least_two_ranges_pin.c` (new, `git -C W add -N`), `permission @ L31`, c23 and c++20,
  twin `tests/memory/range_least_scalars.c`. `Pins:` says fail closed, M8, Silicon's time on wrong programs of that shape.
  Form: `borrowed(p, n, q)` with `reads_range(p, n) && n > 1 && reads_range(q, n)`, two `keep_slot(&p[1])`, then `peek(p, n)`
  (a void callee that gives the range back, no value ensures). L31 written before the first run; the run shows L31.
- frozen/base only (scratch copy, identical file), one `cerastes verify` each, one error each, the lend's `permission`:
  c23 7.7 / 6.8 / 7.1 s; c++20 15.6 / 14.9 / 15.1 s (load 12 to 14). Under 20 s in both modes. c++20 takes twice the
  time of c23: the two emitted files differ in one line (the `requires` of `n > 1`). The margin in c++20 is about 4 s,
  so a much more loaded machine can exceed 20 s.
- Control on base: the same file with one `keep_slot` verifies (8.2 s), so only the two keeps make the lend fail.
- Not run: the pin with the least statement (the briefing says base only). Its correctness rests on the argument in the
  header and on test-mutator-c's need.c (same shape, verified with the statement on a1).
- Other forms on base, c23 (outputs in S/test-mutator-d/p): literal counts 2/2, 3/3, 2/1 with an unused `peek2` 16 to 19 s;
  literal 2/2 without it 12.3 s; the same without the callee's ensures 12.4 s; symbolic `n` 10.1 s (chosen);
  one keep and a two-atom callee 18 and 44 s.

## Item 2: audit D's S3, the shape row at an offset (D/tests; three new files, `git -C D add -N`)
- `memory/ptr_spec_range_offset_shape.c` (new positive and twin of both: `at(&p[2], 2, 0)`; `at(p, 0, n)`, an empty range
  exactly at the end; verified, native-ok).
- `memory/negative/ptr_spec_range_offset_shape_neg_k_wrong.c`: `at(&p[2], 2, -1)`, `5 < n`; `permission @ L27`.
- `memory/negative/ptr_spec_range_offset_shape_past_wrong.c`: `at(p, 0, n + 1)`, `0 < n < 1000`; `permission @ L27`.
- Callee over `struct P`: `requires/ensures owns_range(&p[k], n)`.
- Both `expect:` lines: I first wrote L28 (my miscount of the `<- here` line) and corrected it to L27 BEFORE any run.
- The positive's first run failed `native-ok` only (unused parameter `n` in `at_zero`, all four compilers/modes; no
  prover failure); added `(void)n;`, rerun 10 of 10 (log d-shape-pos.log).
- D/build/cerastes (cmp equal to frozen/d1), run_tests.py -j 3: both negatives PASS in both modes (d-shape.log).
- frozen/a1, each file both modes: positive verified; neg_k `:27: permission` "needs to own the range the pointer points
  to"; past `:27: permission` "needs to own `p[n + 1..n + 1 + 0)`". One error each. Same line on both binaries.
- Not run: a mutant with `0 <= k` or the length bound taken out of the call's row (the auditor showed on the same calls
  that the tool then ends in exit 3; viper_mutate is the plan's run after Commit 1).

## Checks
- `run_tests.py --check-headers`: W 14348 of 14348; D 14352 of 14352.
- All runs through memrun, at most 3 of mine at a time. Nothing of mine still running. One `cerastes verify` of
  frozen/base under `timeout 420` (pgid 1514208) was running at 01:56Z: not mine, left alone.
