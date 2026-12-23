# lint-owner-b report 3 (S11 session 1): step 1, Audit LA's B1, 2026-12-22 02:30Z

## Outcome

- **B1 is closed and proved** [R]. `lint_cell_place_chains` now judges each chain occurrence. All of the auditor's mutants are
  refused (`$S/audit-la/{fixture,real,two}`); his unmutated texts are clean.
- **No corpus line is refused** [R]. The text for the cut is copied: `$S/c1/lint_viper.py`, `$S/c1/test_lint_viper.py`.
- Step 2 (the leak row's admission and T-L on Part B): **not started.** A fresh instance should take it from
  `$S/lint-owner-b-state.md`; I am near the context limit [I].

## The rule, per occurrence

A chain is the nest `(C1) ? q.f_T : ((C2) ? q.f_T : (... : dummy))` with some C over a place's amount (`_chain_occurrences`).
- **Binding** (`_loop_of_line`): the loop of an `invariant` line; else the next loop that starts inside the innermost loop body
  holding the line (entry rows); else that body's loop (back-edge rows). The framings of a chain are the cell-place framing
  disjuncts on lines bound to the same loop with the same `q`.
- Its cell-place arms (condition names `!tk_`, or a `kv_`/`kd_` amount of a tag with a token ghost) are exactly those
  disjuncts, each once, whole text equal (a flag chain's `kd_` read as `kv_`). Missing, twice, or not framed by this loop:
  refused. A chain with a cell-place arm and no loop: refused.
- Chains with no cell-place disjunct in their loop and no cell-place arm are as before. The older method-level clauses stay.

**Limit** [I]: a chain whose ONLY arm over a place were the cell arm would vanish with it and not be seen as a chain. Every
chain of a field with a cell place also has that pointer's range-place arm, so no emitted text has that shape.

## Proofs [R] (`lint-owner-b/proofs2/`)

- The rule is the only change since round 1 (whose proofs stand), so rule-only runs are the whole difference
  (`rule_only.py`): `base/{vpr,st}`, `a1/{vpr,st}`, `b1/{vpr,st}`: **0 problems** (a1/vpr and b1/vpr: 146 files with a `tk_`
  name, 648 chain occurrences, 648 with a cell-place arm).
- The finder misses no cell arm (`coverage.py`): 678 cell arms by text in a1/vpr and in b1/vpr, 41 in each `st`, all inside
  judged chains; no chain occurrence outside a loop.
- `test_lint_viper.py` **2579 OK**; `test_lint_mutate.py` 103 OK; `test_viper_tokens.py` 121 OK (1 skipped); `format.sh --check`
  141 conform.
- Tests: `CellPlaceChainOccurrenceTests` (8). Failures with the new part off 15, with one loop for every line 4, with the first
  arm only 5.
- Fixtures that belong to the cut (`scripts/testdata/s11/`): `cell_chain` (round 1), `cell_chain_two` (the auditor's two.vpr),
  `cell_chain_loops` (new, emitted by frozen/a1), `range_maybe_null`, `guarded_two`, `guarded_leaf`, `guarded_index`; each
  `.vpr` and `.vpr.map`.

## Battery: the arm classes (`lint-owner-b/arms/`)

`$S/tools/lint_battery.py` has `value-arm-removed`, `flag-arm-removed`, `value-arm-swapped`, `flag-arm-swapped` (`--arms`), one
occurrence each; a swap takes the neighbouring cell arm, else the next arm of the chain. Over the 6 programs of the bounded run
and `two.vpr` (13 files, all 0 problems unmutated):

| class | lines | refused | clean |
|---|---|---|---|
| value-arm-removed | invariant 102, assert 44 | 146 | 0 |
| value-arm-swapped | invariant 102, assert 44 | 146 | 0 |
| flag-arm-removed | invariant 32 | 32 | 0 |
| flag-arm-swapped | invariant 32 | 32 | 0 |

**356 of 356 refused, every one by the new rule** (its message is among each mutant's). Nothing left for Silicon.

## Addendum to report 2: the no-token runs

The `invariant`-line drop-tk, flip-tk, out-of-guard mutants on the two twins that hold no block token (callee_wrong, L28 check;
invariant_about_zero, L20 invariant-entry), c++20, 24 mutants: **none verifies** [R] (`lint-owner-b/runs2/*.slog`). 22 report
exactly the unmutated errors. 2 differ: callee_wrong flip-tk at vpr 84 loses its `check` and reports one `internal @ L21`
instead; invariant_about_zero flip-tk at vpr 83 adds one `internal @ L19` to its `invariant-entry`. Table T-L: no rule.

## Process notes

- Other `s11` agents ran Silicon during the no-token runs; `run_one.sh` waited and skipped. Skipped runs were repeated; the last
  one ran beside one other `s11` run (`run_one_shared.sh`: two of the session's three).
- Twice I set a timeout too short for a lint run under load and restarted it; no result came from a cut run.
- `scripts/check.sh` in `git status` is not mine. No process of mine is running.
