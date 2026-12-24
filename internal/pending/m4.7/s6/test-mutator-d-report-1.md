# test-mutator-d, report 1: Part L's drafts mended and run (frozen `l1`)

`$S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6`. [R] = read or run this session, [I] = inferred.

## Outcome
- **All 39 draft files pass, both modes** (14 positives native-ok with clang and gcc, 25 must-fail or rejected) [R]. Drafts in `$S/test-mutator/L/tests/`; `$S/test-mutator/L/DELETE.txt` (3 files) unchanged. Nothing installed in `$W/tests`.
- How they were run: each file alone through `run_tests.py -j 2` (its two modes) in `$S/l1t-wt`. Run 2 = the whole set, 39 files: 33 passed; the 6 that failed were new drafts of mine. Run 3 = the 7 separation files after their redesign: 7 passed. The other 32 files did not change between the two runs. Logs `$S/test-mutator-d/logs/run{2,3}.log` [R].
- Slowest file: 53 s (`pred_pair_places_retie.c`), then 52 s (`pred_pair_swap.c`), both with other load on the machine. None over 60 s; nothing narrowed [R].
- `run_tests.py --check-headers` in `l1t-wt`: 13028 of 13028 ok [R].

## Mended (the first run's 14 failing files)
1. `append` (places, params) and their four twins: `0 <= count && count <= 1000` for each list instead of the bound with a subtraction over a count.
2. `push_all` and its twin: `*a` grows at each step, so the bound is on the sum: `0 <= count(*a) && 0 <= count(m) && count(m) <= 1000 && count(*a) <= 2000 - count(m)`.
3. `two_predicates` and its four twins: `zip` also `ensures` that both counts are kept.
4. `pred_place_two_instances.c`: `main` disposes what the two cells hold (`nodes_dispose` added).
5. `pred_pair_two_predicates_extra_unit.c`: the second `nodes(NULL)` moved from `keep` to `empty_beside` (null result), so the bound row fails alone.

## Predictions changed (question 160)
- `pred_pair_two_predicates_extra_unit.c`: `leak @ L105` -> `@ L129` (item 5 above; the fold moved). No other expected line of an earlier draft changed.
- My own new drafts after their first run:
  - `places_apart` twins: two `permission` expected, one reported. **A separation row assumes what it asserted**: with a value known to be the holding node the path ends, and the held row is never reached. The node now enters the list under `if (flag != 0)` and one unit of `nodes(NULL)` is short on the other path: two errors (L84/102/119 -> L86/105/124).
  - `places_retie`: `(void)m;` on a pointer parameter with no contract is itself `lifetime`. `m` now exists only in the twins; lines `_first` L67 + L68, `_second` L79/80 -> L77/78. `_first` has four `permission` rows (the first instance's held row too), not three.

## Added (7 twins, 3 positives): rows that no draft reached alone
| files | pins |
|---|---|
| `pred_pair_leak_bound` + `_first`, `_second` (leak) | the counted leak bound of each instance alone (only one pointer null). In `append_places_extra_unit` the other bound row would still fail if one were dropped [I] |
| `pred_pair_places_apart` + `_second_holds_first`, `_first_holds_second`, `_parameter_holds_place` (permission x2) | the separation row of a place against the other instance, at a call, both directions, and against a plain instance |
| `pred_pair_places_retie` + `_first`, `_second` (lifetime, permission x4 / x3) | the same rows at a return |

They are written after Part L's code and say so in their headers ("not pre-registered").

## For the mutation lane (on resume)
- **The separation row never fails alone** (record item 16 says so for one instance; the same for the cross rows): a mutant that drops it is killed only through the error count (two `expect:` lines at one line). To be shown by the lane [I].
- **Conjunct 1 of the counted row** (`(a != b) || (a == null)`) will survive, and I see no program for it: every nullable user predicate must hold its block atom (`n == NULL` and `n == NULL || n != NULL` are refused as predicates, probe `$S/test-mutator-d/probe/nores*.c` [R]), so two units of a non-null pointer cannot be held and conjunct 2 fails wherever conjunct 1 does [I]. The row is redundant there and states the reason in the lowering.
- The weak pair row of two predicates: killed by none (record item 22).

No process of mine is running. State: `$S/test-mutator-d-state.md`.
