# lint-owner-e report 1: re-read N2's B1 and S1 (2026-12-23, ~19:02Z)

## Outcome
Both closed. B1: a second copy of the unit's liveness permission on a clause line of its own is now refused. S1: the lint accepts `pred_place_cells` (c23 and c++20). [R]
**Already committed:** `017e865e56` (M4.7 Commit 7, 13:58 local, not by me) holds my files byte for byte (sha256 of the six files compared); `lint_viper.py` = 3df9243505de. [R]

## Changes (`lint-owner-e/fix.diff`)
- **B1, one rule for both kinds of instance:** the liveness rule of `lint_predicates` (record 0070 item 3) takes place instances into `insts` and `want`: once over the whole list, in the form of the predicate's nullability; the clause rule already demands it in the instance's own clause. The cell's `owns(*n)` atoms are left to `lint_place_lists` (new helper `place_owns_atoms`, used by both). The block-site and segment checks stay on plain instances only.
- **S1 (positive):** in `lint_getters`, the FIRST `requires` of a getter's `__wf` that is, as a set of conjuncts, `program_start`'s first `ensures` in a unit with `GB_` globals (the global facts; `lint_globals` pins both). The gap was older: any getter in a unit with a global.
- `lint_mutate.py`: class `place-live-line` (guarded/unguarded, before/after, in `requires` and `ensures`).
- `test_lint_viper.py`: 4 tests in `PlaceInstanceTests` (liveness line; the list without the instance; instance and cell atoms on a line of their own and other spellings; the global facts with wrong neighbours: other length, one conjunct more, one fewer, stated twice).
- `testdata/q76_place/getter_global.vpr(.map)`: from `frozen/c7` through the hook, of the cells test cut to `in_global`; source paths in the map made relative.

## Evidence [R]
- Auditor's demo: `wrong_guarded.vpr` and `wrong_unguarded.vpr` refused, `wrong_orig.vpr` clean. His 64 saved `x_live_*` mutants (`audit-n2/mut/{b,p2}`): 0 accepted, each refused with a liveness-permission text (`lint-owner-e/aud.py`).
- Same gap elsewhere (`lint-owner-e/probe.py`: 37 extra lines or conjuncts, incl. unit, instance, cell atoms, `acc(x, write)`, swapped guard, `offset_of`, spaced dot, parentheses):
  - Old lint, 264 mutants of `filter`, `nonnull`: 12 accepted, ALL the unit's own liveness (guarded, unguarded, extra parentheses, `. lv`). Instance and cell copies were already refused.
  - New lint, 1716 mutants of 10 units: 0 accepted. Positions "after the clause list" and "same clause, after" only; the "before" positions are covered by the tests, not by this probe. A first run over 29 units with all positions was too slow under load: I killed its process group.
- The new liveness-line test fails on the old lint in all 16 subcases, and `getter_global` is refused by it (`lint-owner-e/with_orig.py`).
- Suites: `test_lint_viper` in 6 shards 2,849 OK; `test_lint_mutate` 129 OK; `run_tests.py --check-headers` 12741 ok.
- Corpus (`lintcmp --base <tree>/scripts`, the new lint alone): 35,185 files (k1/vpr, k1/st, c7/vpr, 16 `place_instance_*` self-test files of `audit-n2/st`), 0 problem lines.

## Not run
Silicon, `run_tests.py` tests, `test_run_tests.py`, `test_viper_tokens`, `viper_mutate.py`. The corpus run has no token-level check (`lintcmp` calls `lint_vpr`, which does not include it); neither has the mutant probe.

## Seen, not changed
Audit N2 notes 1 to 3 (liveness row of a place not demanded; extra pure clause lines; a stray `write` liveness beside a lone `owns(*n)` with no instance) are as before. No process of mine is left.
