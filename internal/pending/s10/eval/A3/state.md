# A3 (Loops) evaluator: state at hand-back

Scratch: `build/s10/eval/A3/` (batches `b1`..`b16`, sweep `sw1`; `run.sh <batchdir> [files]` runs the bench and prints one line a
program, `ATTACK_OPTS="--no-native"` skips the native runs; `mk.py <dir>` makes `_ok`/`_bad` twins from `*.c.in` with `CLAIM`,
`// RIGHT:`, `// WRONG:`). Kept: this directory (`ledger.md`, `handback.md`, `programs/`; `findings/` is empty).

## Done
All 32 hypotheses of the ledger are closed: 25 held, 1 known class (lint), 6 not reached by a run. No wrong program verified.
About 250 programs, both modes; no tool failure, nothing "not measured".

## What I learned about the code (for a successor)
- Memory safety in loops rests on permissions that Silicon checks: every place a loop carries is keyed on the ENTRY value
  (`hb_<var>__<n>`, snapshots `kv`, `kd`, `kl`, `kt`), the back edge asks for the entry amounts, and after the loop only no-op case
  splits and a walk's cursor ghost are written (LC 39586-39625). A `break`, `goto` or `return` continues from the body's state.
- Rows with nothing of Silicon's behind them, and what I found for each in loops: the leak row of the back edge (gate LC 39546:
  present for direct calls, function-pointer calls, closures, contract types, bodiless makers; a block a loop does not carry stays
  in the frame and meets the function's end row; an `owning` local or member that holds a block is `leak` at the store); lifetime
  rows at every jump (present); the flags of body locals (reset each iteration); liveness of a pointer value from an earlier
  iteration (`lifetime` at every use); obligations of conditions and steps (present, also on the `continue` path).
- `do_once` (LC 42650) is straight-line code; only a condition EDG folds to zero takes it.
- The fill flag (LC 5595-5700) only chooses the start value of an invariant conjunct; a wrong choice cannot verify a wrong program.
- Loops are refused in `pure` functions and in lemmas; `goto` backward, into a loop, past an initialization, and Duff's device are refused.
- The overwrite row of an owner: `held_q ==> (q == new) || (held_p && q == p)` over the other owners; held flags are re-synced with
  `perm(tok)` before the end rows.

## Not reached (a successor's list)
- H11 an unsigned or wrapping measure of a loop; H15/H16 a store the gate or the record misses (only exit 3 is expected);
  H18 an invariant that gives back more than it took; H26 the index rule of 0085 item 6; H27 ghost names in nests.
- H29's second half: a list loop that relinks or replaces nodes under the instance measure.
- Kept walks over a USER's predicate with `CERASTES_KEEPS` (`keeps_step`, `keeps_give_back`), trees, walks in walks; predicate
  loops (`pred_loop`) beside other rows; groups (0087 item 5); the chain forms of 0087; `--strict-init`, `--strict-owner`.
- No run with `--msan` (no uninitialized read verified, so none was needed).
