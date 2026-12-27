# mutator-78 report 3 (2026-12-27): the two variants without `n`; the test is now `non`

## The series (same seeds.py, C++20 log, seeds 0..447, 60 s, 3 at a time through memrun)
| form | seeds | not ended in 60 s | wall > 3 s | CPU > 3 s | longest ended (wall / CPU) | load |
|---|---|---|---|---|---|---|
| `4 <= n` (before fceea164a0) | 224 | 9 | 60 | 25 | 55.0 / 51.7 s | 13..66 |
| `n == 4` (fceea164a0) | 448 | 2 | 6 | 3 | 3.8 / 3.6 s | 13..66 |
| `non`: no `n`, byte in a local | 448 | **0** | 23 | 2 | **12.3 / 10.5 s** | 54..76 |
| `nnon`: no `n`, `m[2]` in the check | 448 | 0 | 29 | 2 | 55.7 / 47.8 s | 54..76 |

All 896 runs of the two new series: exit 0, no `(error`, 4 of 4 claim queries `unknown`. Load: other sessions (S15, S18) beside
us, heavier for these two than for the first two, which counts against them, not for them. No watchdog kill was added (88).

- **Chosen: `non`**, both forms being clean: `nnon` has one run at 48 s of CPU, close to the cap; `non`'s longest is 12 s.
- What the counts do not show: 0 of 448 against `n == 4`'s 2 of 448 is not a significant difference (about 1 in 4 by chance).
  The evidence for `non` over `n == 4` is weak; its evidence over the first form is strong.
- `seeds.py` change for this: the claim query of `nnon` spans several lines, so it now matches a whole `assert` form. Checked: the
  claim marks of the three earlier logs are at the same places as with report 2's version (`seeds-report2.py`).

## The test
`void f(char *m)`, `requires`/`ensures` `cerastes_owns_range(m, 4)`, the `(void)n;` line left blank; 22 lines, `expect: error
check @ L16` unchanged, modes, timeout and `twin:` unchanged (the twin keeps `int n` and `4 <= n`; I did not edit it). Header
line 6 has the four counts and says that none of 448 does not exclude a run that does not end. Question 668's shape holds:
`strcpy` from a literal, the held group, into an `owns_range` parameter.
- The emitted C++20 program is identical to the one whose log was replayed (`diff` empty).
- Probes (C++20, `mutator-78/a/probes3/`): p1 one error, the precondition of `f_strcpy__2` (`lvloc`), tagged `call.precondition
  internal ... 15 9` in the map; p2 verifies; p3 one error, the claim. The same three results as before.
- clang4, e3-check, `run_tests.py -j 1` on the file, both modes per run: **10 of 10 pass**, 25 to 37 s. Runs 1 to 5 with others'
  load 13 to 38; runs 6 to 10 beside our `run_tests.py -j 16 tests/memory` (15 or 16 Silicon running, load 72 to 78).
  Logs `mutator-78/box/logs/loop3.log`, `r3-*.log`.
- Here: `run_tests.py -j 1 --long` on the test and its twin 12 passed, 0 failed; `--check-headers` 14915 of 14915.

## To commit
One file: `tests/long/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c` (5 lines changed against fceea164a0, which
also covers report 2's correction of line 6). Message draft: `mutator-78/commit-2.msg`. Not committed.

## Left behind
On clang4 nothing: `build/mutator-78` removed, the lane's `git status` clean, the container runs only `sleep`. Here no process of mine.
