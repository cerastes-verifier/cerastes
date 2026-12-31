# lint-owner report 2: 3L, rule D's lines

**Outcome: built on top of 2L; uncommitted.** Patch `build/s20/s1/lint-owner/3l.patch` (on `refs/tmp/s20-s1-l2`), snapshot `refs/tmp/s20-s1-l3`; `2l.patch` and l2 kept. No decision needed. The patch also holds the one-place refactor of 2L's trigger form (your warning).

## What the lint accepts [R: `scripts/lint_viper.py`, `read_trigger_row`, `below_ghost_problems`, the hooks in `lint_quantified_rows`]
- The row: 2L's values row (two trigger sets) with ONE binder and, after the bounds, `k < li` (from `0 <= k` to a literal) or `k < offset_of(B) + li` (from `offset_of(B) <= k`, the same B); over a leaf of an array of structures only; a guard only over a held range.
- Every line that names a `li_` is identified positively, per method: the name is `li_<index>__<n>`; one `var li: Int`; one `li := <index>` in the run of such assignments directly before `label lh_<n>`; `invariant li <= <index>` in that loop or a loop inside it;
  the bounded row only among that loop's own invariants, with `old[lh_<n>]` and with `invariant li <= <index>` of the same loop. Anything else naming a ghost is refused.
- NOT required: the `li <= i` lines of nested loops (a missing one is an invariant Silicon does not preserve: exit 3, never a proof [I]). Not tied: which leaf or index the row's ghost stands for beyond the name.

## Trigger form (your warning): one place
`added_row_trigger(triggers)` in `lint_viper.py` alone decides the form of 2L's and rule D's rows. For `{ SLOT.v_T }` alone it becomes: one set of one term matching `<slot>.v_<t>` -> (slot, term); a slot trigger -> None (the base's rows, as now); two or more -> refused. The base corpus has no `k` row with a lone read trigger [R, grep: 0], so nothing is taken over.
With it: `rdtrig_mutants` (its regex; `rdtrig-swapped` goes, `rdtrig-third-set` becomes "the slot's set added": 8 classes -> 7), the two helpers and mutant tables of `TwoTriggerValuesRowTests`/`RdtrigClassTests`, and BOTH testdata directories re-emitted with the new build. A row turned into `{ SLOT }` alone stays legal (the base's form).

## Tests
- `BelowGhostTests` (7 tests): four real texts (`scripts/testdata/below/`, new: nested loops, three ghosts, a guarded held range, two leaves under one ghost) and the refusals of the briefing: assigned twice, after the label, in the body, from another variable, declared twice or not, another loop's ghost, `k <= li`, `k < li + 1`, one trigger set, no `li <= i` in the loop, a ghost on any other line, a guard on a local array, a plain array row.
- `lint_mutate.py`: seven classes `below-*` (at the front of `CLASSES`, behind `rdtrig-*`); `BelowClassTests` (3 tests).

## Checks [R]
| check | result |
|---|---|
| `frozen/d3a`: the 36 runs (18 programs, both modes) rule D changes and 9 probe programs, emitted without Silicon | 45 clean, all with `li_` lines; the four testdata programs identical to `frozen/d3`'s output |
| `$S/d3`: the 33 files with `li_` (29 self-test, 4 corpus at that time) | clean |
| c2a changed or new files, 282 + 115, again after the refactor | clean |
| eight D weakenings (rhs, place, count, own `<=`, old label, own loop, other lines, leaf) against `BelowGhostTests` | each caught |
| `rdtrig-*` and `below-*` over the 36 files (`--max-per-class 20`) | no mutant clean |
| `test_lint_viper.py`: `BelowGhostTests` `TwoTriggerValuesRowTests` `ArrayQuantifierTests` after the refactor; 13 classes before it (191 tests) | OK |
| `test_lint_mutate.py`: `BelowClassTests` `RdtrigClassTests` `LoopClassTests` | OK |
| the full corpus of d3a, the whole lint suites, `run_selftests.py`, `check.sh` | not run (`$S/d3`'s regeneration was still running) |

Counsel calls: none. Processes: none of mine left.
