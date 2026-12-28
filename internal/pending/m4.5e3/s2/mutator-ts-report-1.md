# T-S for F1a, session 2 (mutator-ts; base fbbfcbde7d; pinned Silicon and Z3, sil.sh through S/tools/memrun, at most 2 at a time)

No wrong-contract twin verified. No stop. The three `*_evidence` and `*_slot*_wrong` rows below hold a fault planted on purpose.
Generator `S/mutator-ts/gen_ts2.py` (with `helpers.py`, session 1's gen_ts.py without its fixtures); fixtures, outputs and
times `S/mutator-ts/fx/`, probes `S/mutator-ts/vac/`, full table `S/mutator-ts/table.txt`, tabulator `table.py`.
Prelude from the base binary's Viper of `range_struct_contract.c` (`base/`). Hand-built, not emitted, not linted.

| fixtures | expected and seen | s | failing row |
|---|---|---|---|
| p64_wf / _fail (3 binders x 2 leaves x 2 states, 64 sets) | verified / errors 1 | 4.6 / 8.5 | DIV |
| p64_keep_wf / _fail (the same with fact (d) per leaf) | verified / errors 1 | 4.4 / 9.3 | DIV |
| p64_slots12_wf / _fail (64 sets, scalar reads at 12 slots) | verified / errors 1 | 6.5 / 11.3 | DIV |
| p16_wf / _fail (1 binder x 8 leaves x 2 states) | verified / errors 1 | 3.5 / 5.2 | DIV |
| p32_wf / _fail (2 binders, 4 x 2 leaves x 2 states) | verified / errors 1 | 3.8 / 5.8 | DIV |
| path_wf_both / _vonly / _uonly | verified x3 | 1.9 to 2.0 | |
| path_wf_both_fail / _vonly_fail (earlier clause removed) | errors 1 x2 | 2.0 | the .v framing row |
| path_m_both / _vonly / _uonly (heap path, framing row in a method) | verified x3 | 2.1 to 2.3 | |
| path_m_both_fail / _vonly_fail | errors 1 x2 | 2.3 to 2.4 | the .v framing row |
| path_call_both / _vonly / _uonly (the caller's PRE row) | verified x3 | 2.5 to 2.6 | |
| path_call_both_fail / _vonly_fail (a used element with v = -1) | errors 1 x2 | 3.9 to 4.0 | PRE |
| path_wf_later_both / _vonly (later row, used(k) only, without the earlier clause in its prior) | errors 1 x2 | 2.0 | LATER |
| path_wf_later_prior_both / _vonly (later row in the lowering's shape) | verified x2 | 1.9 to 2.0 | |
| ghost2_own / ghost2_other_fail (two ghosts) | verified / errors 1 | 1.9 / 2.0 | DIV |
| ghost1_shared_evidence (one ghost for x and y, same contract as ghost2_other_fail) | verified | 1.9 | |
| slot0_right / slot1_right_fail | verified / errors 1 | 1.9 / 2.0 | DIV |
| slot1_wrong_evidence (p[1].x tied at p[0].x's slot, same contract as slot1_right_fail) | verified | 1.9 | |

Vacuity: every verifying fixture has a probe copy with `assert false` before each method's end (20 fixtures, 23 probes);
each probe is reported at its own line and nothing else.

Predictions: written in the fixtures' first lines before the run. One was wrong: `path_wf_later_both` was predicted
verified and failed. My error: the proven row is `prior ==> forall`, so a later row without the earlier clause cannot use it.
I changed that fixture's header to errors 1 (its note says so) and added the two `later_prior` fixtures, predicted before
their run.

## Answers
1. The largest product in `f__wf` with every leaf read in both states is quick: 64 sets verify in 4.6 s and the twin fails in
8.5 s (11.3 s with 12 slots of ground terms; 16 and 32 sets under 6 s), with a verdict every time. So by the plan's rule the
limit of 8 does not need to count states: it stays as item 3 writes it.
2. The `.v` framing row is proved with item 3's sets and fails without the fact that frames it, and the verdict is the same
with only `.v`'s set or only `.used`'s, because the verifier proves an asserted quantifier on a fresh constant whatever its
trigger; so `.used`'s set is harmless and not needed for a verdict (it is what the lint's item 11 (2) asks for). No fixture
showed a difference in a later row either: the proven row is usable only under its own prior, which re-derives it.

## Limits
- Framing rows exist, in F1a, in `f__wf` only: a method's contract and a call read through the `?:` chain. The `path_m_*`
  framing row is the shape a loop or a `check` writes (sessions 3), not one F1a emits.
- The `path_*` `.v` site is made narrow by hand (n - 1 elements) so that the path matters; the lowering's range atom frames
  all leaves of an element alike.
- The p64 ghosts have only scalar ties as ground terms (3 slots, or 12). A larger program was not tried.
- Counsel calls: none.
