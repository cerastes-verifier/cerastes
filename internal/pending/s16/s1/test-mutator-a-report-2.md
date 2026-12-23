# test-mutator-a, report 2 (S16 s1, lane A): timing probe, and the set re-pre-registered for the narrower rule

**Outcome.** (1) The three-call cost is in large part the clause's own, and the cover multiplies it. (2) 18 files drafted
for the narrower rule, pre-registered before their runs; on the frozen base every prediction came out, both modes.
Nothing run with the rule itself. No file under `tests/`; no process of mine left. [R]

## 1. Timing, contract without a cover (`owning char **`, c23, `frozen/base`, one run each) [R]
| calls on real cells | wall | il-analyst-a, covered (`int **`), clause as written |
|---|---|---|
| 3 (`probes/time_nocover_3.c`, verified) | **40 s** | 101 s (load 3) |
| 2 (`probes/time_nocover_2.c`, verified) | **6 s** | 15 s |

`uptime` load averages (1, 5, 15 min): 1.46 4.44 11.87 before; 2.04 4.22 11.49 after three; 2.33 4.22 11.40 after two;
`pgrep -c java` 0 at the start. [I] So about 2.5x of the covered time is the cover's, and three uncovered calls are
already two thirds of §4's 60 s. The two measurements are not from the same session or load.

## 2. The set (`test-mutator-a/tests/memory/`; table in `prereg.md`, "After T-A"; phase-1 text kept) [R]
Positives (7): `_free` (NULL and a real cell), `_calls` (2 real cells, 3 NULL), `_leaf`, `_body_param` (il b2),
`_fresh_block` (il b3 shape), `_static_written` (st1), `_carried` (`owning struct box *`; `make` and `same`).
Negatives (11): `_leak`, `_char_leak`, `_arg_leak` (**il p2**, kills the plan's first form), `_calls_leak`,
`_leaf_leak`, `_wf_two_fields`, `_param_unheld`, `_foreign`, `_static_written_interior` (st2), `_carried_freed`,
`_carried_leak`. (Names are `owning_param_nobody_*` / `owning_cover_body_*`.)

- On the base, wrong programs that verify: `_leak`, `_param_unheld`, `_foreign`, `_static_written_interior`,
  `_carried_freed`. The last is new: an **`owning` parameter's own cover** (answer 781's main case): `free(o->q);
  return o;` under `requires owns(*o)` verifies.
- On the base, correct programs reported: `_free`, `_calls`, `_leaf` (invalid-free), `_body_param`, `_fresh_block`,
  `_static_written` (leak). All expected to verify after the rule.
- Phase 1's `_arg` (frees only where `p != &cell`) is wrong code under the narrower rule; it is now `_arg_leak`.

## 3. What to check
- (c) of your message: the carried `leak` of a `static` cover is already `owning_field_cover_fresh_leak.c`; I did not
  duplicate it. `_carried_leak` is the same rule for a parameter cover, and `_carried_freed` (`permission`) is the only
  test here that sees rows left under `false` for a carried cover.
- `same()` in `_carried` was added after re-reading my own note: without it, a rule that misses a parameter's carrier
  passes the pair. Pre-registered before its run.
- Parked, restorable (`parked/phase1/`): `_double_free`, `_false_check` (both in the plan's list; dropped for the ~16
  budget, say if you want them back), `_leaf_half`, `_foreign_param`, `_body_null`, the owning-field `static` pair.
- Surprise probes: `test-mutator-a/parked-probes/` (3 files, `README` one line each). The `static`-beside-parameter one
  re-run without my uninitialized field: same internal check, 8 s (the 120 s of report 1 was my bug's).
- Not run: lint, `--check-headers`; the positives pass gcc, g++, clang, clang++ `-Werror -fsyntax-only`.
- Verify runs this round: 2 timing, 28 + 2 drafts, 1 probe; one at a time under `lane-a.slot`.
