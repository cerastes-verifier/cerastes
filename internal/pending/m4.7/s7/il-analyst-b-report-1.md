# il-analyst-b report 1 (M4.7 s7, Part B1: VIR, check, lowering)

`S` = `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s7`. Claims are [R] unless marked [I].

**Outcome: B1 is built in `$S/b-dev` and patched out to `$S/part-b1-vir.patch` (8 files). The self-test is green, the corpus Viper is unchanged, and no twin verified.** No decision is needed from you.

## Built
- `src/vir/vir.{h,cpp}`: `place_argument_locals` and `predicate_loop_by_ref`, the one helper read by the reader (edg-backend-b), `check.cpp` and the lowering.
- `src/vir/check.cpp`: an invariant's instance and getter over an item-17 local; a getter over one refused as a loop measure; R1's cell test replaced by the helper (its text kept for any other cell).
- `src/vir/lower.cpp`: a cell the loop does not name stays in the frame; a named one is carried as in any loop, the unit and rows over the bare cell read; new rows before the instances' rows, at entry and back edge: framing (`perm(c.v) > none`), then separation (both `permission`).
- `src/viper/selftest_cases95.inc` (new, numbered 95 to stay clear of other agents) + 2 lines in `selftest.cpp`: 17 lowering cases `ref_*`, 7 rejections `refrej_*`.
- `tests/viper-smoke/loop_cell_separation{,_fail}.vpr`: the hand-made state. With the separation line deleted, Silicon reports `invariant-entry:insufficient.permission`, so the row is what keeps it from `internal`.

## Choices inside item 23 (check them)
- A list instance of `owning` fields over a local is refused (fail closed; item 13 is about user predicates).
- The `goto` refusal needs a framed cell whose scope is open at the loop; "named" counts any cell declared outside the loop.
- A `return` in the loop that disposes of the list names the local, so it needs the instance.

## Proof
- Self-test: 5217 lowering cases, 1604 rejections, 0 problems; the 10400 base files are byte-identical, only the 34 `ref_*` files are new (`cmpvpr.py`).
- `ref_*` with Silicon: 17 of 17. Smoke pair: 2 of 2. Lint (lint-owner's current one) on the 17 and on the real encoder's `build.vpr`: clean. The hand-made `.vpr` does not lint (`inhale`, `assume`), like the pair-row ones; `check.sh` does not lint that directory [I].
- Regeneration with the final binaries (B1 encoder included): 15534 of 15534 written; against `$S/base/vpr` only `.regen.lock` and `MANIFEST` differ (`$S/il-analyst-b/regen`).
- test-mutator's 62 B1 drafts, real `cerastes verify` (edg-backend-b had run them without Silicon only): the positives verify, every twin and pin is refused. Two `expect:` predictions differ, both modes (logs `$S/il-analyst-b/drafts-b1{,-cxx}/`):
  - `pred_addr_loop_refold_kept_cell.c`: ONE `permission` at L81 (the framing row), not two.
  - `pred_addr_loop_reject_do_while.c`: `unsupported_statement`, L73 in C23 and L71 in C++20 (edg-backend-b's finding).

## Against S63's rows (`$S/il-analyst-b/build.vpr`, `f_fill__5`)
- Same rows in the same places, except: the framing row is new (record; the advisor's finding 4), and at the back edge it stands before separation.
- A getter in the invariant is written over the guarded chain `kv > none ? c.v : null`, as any user read of a cell; only the unit, its rows and the leak exemption use the bare read. It verifies.

## For others
- lint-owner: `$S/part-b-rows.md`.
- test-mutator: the two lines above.
- `$S/interface-notes.md`: edg-backend-b wrote no objection.

## Next
B2 on your word (state: `$S/il-analyst-b-state.md`). Processes: none left.
