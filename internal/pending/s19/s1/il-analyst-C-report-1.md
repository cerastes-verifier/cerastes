# il-analyst-C, report 1: table T-A (S19 session 1)

**Outcome: T-A does not say no. No wrong twin verified, and the five items work on every entry's program. But record 0086 needs three changes of text before filing (R1 to R3), and the plan's list of changed Viper undercounts (R4).**
Base `S/frozen/base/cerastes` (6a648313a2), C23 only, `--cerastes_verify_selftest=silicon_timeout --keep-vpr`; edits by `S/t-a/edit.py`, locals by `S/t-a/run.sh <name>` (times `t-a/times.txt`), lane batches `il-C-ta1..3` (`S/lane-runs/`). Every hand-edited `.vpr` is a measurement, not a proof. Nothing under `src/` touched; no counsel call.

## Changes the rule text needs
- **R1, item 4: an unguarded cap by an output temporary fails a right program.** `p/loop_reassign.c` (`g = get(); if (c) g = get(); give(g);`): capped by the last temporary (`capA`), and by the case split as the plan writes it, `g == t__k ? min(perm, o__k) : ..` (`capB`): both fail `none < amt__1` (the temporary is unconstrained on the path without the call). With each temporary guarded, `(none < o) ? o : write`: verified (`capC`). A ghost share local assigned beside each pointer assignment also verifies (`capS`). I would take `capC`: an expression inside `call_atoms`, no branch. The guard covers a temporary havocked at a loop head too (by reading).
- **R2, items 3 and 4: the cap is the LAST step on the liveness amount `m`, after `less_kept_statics` (and `own_live_perm`).** `m` can be `perm - <share of a static>`. `min(perm, c) - share` can be <= 0: `st_consume_param.bad` and `st_consume_ctor_dtor.bad` (copies of `tests/memory/static_local_ext_consume_{param,ctor_dtor}.c`, both verified at base) fail `none < ...`; `min(perm - share, c)` verifies (`.good`). `own_live_perm` not measured (same shape, by reading).
- **R3, item 2: "two leaves or more" is wrong for what is meant.** A one-cell lend already has three leaves (value, flag, liveness). Say "two cells or more (leaf cells or array parts)", which matches "a lend of one cell keeps its text".
- **R4, "existing Viper that changes": item 3 moves every lend rooted at a caller's parameter,** not only a range beside a local's address (`ok_m4g`, `ok_m4d` pass no local's address).

## Table
Seconds are wall time under load 20 to 90: compare only roughly. "perm" = category `permission` at the call or write (by `t-a/cat.py`).

| row | program | edit | outcome |
|---|---|---|---|
| 1 C5 | ref_10, heap10, combined | none | not measured (memory, 10 GB, at 102 to 121 s) |
| 1 | the same | amounts named | verified, 15, 17, 15 s |
| 1 twins | c5_wrong (reads-only caller), c5_wrong2 (use after free) | none / named | fail, perm, both ways, 4 to 5 s |
| 2 C10 | 4 members, `reads` / `owns` caller | none | verified 28 / 27 s, 776 KB |
| 2 | 6 members | none | not measured (time 600 s / memory), 16 MB |
| 2 | 8 members | none | not run; 325 MB emitted |
| 2 | 4, 6, 8, both callers | minima bound | verified, 6 to 10 s, 19, 25, 31 KB |
| 2 twins | caller lacks the last member, 4, 6, 8 | bound | fail, perm, 6 to 10 s |
| 3 E19 | m4e, m4f, m9 | none | fail: callee precondition, `lvloc(block_of(t__0)).lv` |
| 3 | m4e, m4f, m9 | `min(perm, amt_j)` | verified, 12, 17, 10 s |
| 3 twins | callee keeps rp, caller writes (`e19_wrong_keep`, `_keep2`); borrowed range passed as owned (`e19_wrong_borrow`, `_m9`) | capped | all four fail, perm, 6 to 14 s |
| 4 E20/E3/F14 | ie11, two_made_two_destroyed, consumed_beside_global | none | fail (`amt < write` / callee precondition / return row of `n`) |
| 4 | the same | `min(perm, out temp)` of p, g, h, r, t (nothing on global `n`) | verified, 4 to 5 s |
| 4 twins | freed twice (`e3_wrong_twice`, `e20_wrong_take2`, `f14_wrong_put2`); write after give (`e20_wrong_use`); borrowed given away (`e20_wrong_borrow`) | capped | all five fail, perm |
| 5 C3 | c3_right (8 handed-out statics, bodiless `ext`), 1 call | none / named / terms dropped / both | verified, 9 to 10 s each |
| 5 | 2 calls | none; dropped; named | verified 70 s 4.2 GB; 70 s 3.2 GB; 12 s 1.6 GB |
| 5 | 4 calls | none; dropped; named | not measured (time); not measured (memory); verified 53 s 1.7 GB |
| 5 twin | `c3b`: two globals, caller holds `g0` only (and its right form) | named + dropped | twin fails, perm "needs to own `g1`"; right verifies |
| keep | result_live_given_same, m4g, m4d | capped | verified (given_same capped by its output temp too) |

C3: **item 5 alone does not cure C3; item 1 does the work.** Dropping the terms is harmless (the term is identically `none`: `unique` block functions, `lvloc(b) == loc(b, -2)`). `c3_wrong` (gives a static's address to `take`) fails in every variant, but by record 0076 item 14, so it says nothing about the sum rows; hence `c3b`. Two later runs (`il-C-ta3` 3 and 4) were still waiting for a slot; nothing here rests on them.

## (a) What the caps touch, and can they break a right program
- Shapes: every lend whose place roots at an unassigned parameter or a once-initialised local of one (`formal_param_of_place`, lower.cpp 17072) where the caller's `requires` holds that block's liveness at some `amt_j`. Estimate from the base's Viper (`t-a/corpus.py S/base/vpr`, a text heuristic): 19,893 files, 4,203 with such amounts; parameter-rooted about 2,140 lends in about 1,090 files; result-rooted 26 lends in 24 files; reassigned pointer 38 files. Item 2: 120 files (136 calls). Item 5: 115 files.
- A cap only lowers the amount; `amt_j > none` is a precondition of the method; the rows ask only `none < a < write` and sums `<= perm`, and the callee takes any positive fraction. The two ways found to break a right program are R1 and R2.
- Atom beside a group, two atoms over one block, a fold in between, a pointer reassigned after its call: by reading, the cap stays positive (guarded), so the amount is positive whenever `perm` is. **Not measured.** Which atom `j`: any one of that block is sound; where its guard is false the cap may miss and the call fails as today.
- Where exit 3 remains (fail closed, as today): **a copy of a result pointer** (`e20_copy`: `c = g; give(c)`; capping `c` by `g`'s temporary verifies, so follow the single-initialiser chain for results too); by reading also a place held only through a predicate (no `amt_j`), and a share already partly given away.

## (b) A call inside a loop
The output temporary is a method local; Viper havocs only what the body assigns. A pointer got before the loop keeps its temporary (`loop_given` fails at base, verifies capped). A pointer reassigned in the body already fails at base on the invariant's entry amount (`loop_reassign_in`), so the caps neither mend nor worsen it. Lend in the same iteration as its call: by reading only.

## Not run
C++20; the lint; the position map of edited files (categories found by row text); the corpus under the edits; `two_made` etc. with the guard of R1 (only `loop_reassign` has it).
