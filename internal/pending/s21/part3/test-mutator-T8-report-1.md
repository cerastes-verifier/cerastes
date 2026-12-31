# T8: done; every new or changed test passes on r4 (timeout edits: headers only)

1. Four `dangling_*`: `// c-only:` replaces the mode line (not `mode: c23`: the header rule), lines unchanged. C++ twins are `.cpp`: `dangling_owner_cpp` @L24 and, beyond the brief, `dangling_global_cpp` @L26 (else `null_owner` has no C++ error twin).
2. `held_twice`: L35, comments corrected.
3. Long limits: `_second` 600 -> 2400 (one c23 run: 482 s on the lane, >600 loaded; here 244 s a mode); `_nested`, `_nested_dfree`, `_second_leak`, `_second_false_alarm` 600 -> 1200 (lane 280-369 a mode).
4. New pairs (normal tier):

| program | base | r4 |
|---|---|---|
| `guard_alias` | verified (T7) | verified |
| `guard_alias_freed` | error | error @ clause |
| `two_owners_alias` | verified | verified |
| `two_owners_alias_freed` | **verified (wrong)** | error @ clause |

`(void)p;` became an `if` (C++ warning 550). `two_owners_alias` drops the analyst's `w->n` clause (373 s on the lane, Silicon killed twice; now about 42 s a mode here). Without the `v->n` clause too, base and r4 both refuse: "reads `(*pv)->peek`, which this loop does not hold".

5. Here: 10 `reject_*` and the doc example pass; `--check-headers` 16735 ok; `git add -N` done.

Not run: mutants, check.sh, contracts sweep. No counsel.
Files (107): /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s21/build/s21/s2/test-mutator-T8/list.txt
