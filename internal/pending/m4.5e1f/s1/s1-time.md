# Audit A's S1: does another trigger remove the time? (test-mutator-c, 2026-12-27, 01:16Z to 01:37Z)

**Answer: no variant removes it.** V3 fixes one of the two wrong programs (g2) and not the other (t1). The cause is not a
loop on the statement's trigger.

Silicon alone on the emitted text (not the whole `cerastes verify`), 180 s limit, memrun, at most 3 runs of mine, load 6 to 37
(other sessions). The runs of one program ran back to back or side by side. Seconds, first / second run; "none" = no verdict.
V0 = as emitted (a1); V1 = `{ R.f }`; V2 = no written trigger; V3 = `{ R } { R.f }`. Only the trigger differs.

| program | what is right | base | V0 | V1 | V2 | V3 |
|---|---|---|---|---|---|---|
| t1_two_ranges (wrong) | `check` L8 | check 13.6 / 6.2 | none / none | none | none | check 130 / 112 |
| g2_unk (wrong) | `check` L8 | check 42.7 / 30.0 | check 93.6 / 86.2 | none | check 79.5 | check 11.8 / 14.0 |
| need_bad (new, wrong) | `check` L9 | false `permission` 60 / 68 | check 22 / 25 | check 33 | check 24 | check 60 / 62 |
| g2p_unk_ok | verified | 5.3 / 8.2 | 7.9 / 11.8 | 9.8 | 7.8 | 9.5 / 13.5 |
| t1p_two_ranges_ok | verified | 4.0 / 5.6 | 4.4 / 7.1 | 8.8 | 4.4 | 7.4 / 11.1 |
| need (new, correct: two keeps) | verified | false `permission` 58 / 72 | verified 12 / 16 | 9.2 | 11.4 | verified 13.5 / 18.6 |
| struct (T-S) | verified | permission 4.5 | 11.2 | not run | not run | verified 7.7 |
| rows (T-S) | verified | permission 4.3 | 5.2 | not run | not run | verified 5.3 |
| guarded (T-S) | verified | permission 4.2 | 4.6 | not run | not run | verified 4.7 |
| string_atom (T-S) | verified | permission 4.7 | 5.6 | not run | not run | verified 5.7 |

- V3, smoke probes: reported, as the only error, for both statements of t1, scalars, t1p, need and g2p. Not run for struct, rows,
  guarded, string_atom. Witness check (scalars): verified; it holds no quantifier trigger, so it is T-S's file. No edited text
  verified with an unreported probe.
- t1's V0 third run was stopped by me at 56 s (not a measurement).

## The cause (z3 log of t1 V0, first 45 s of the run; `test-mutator-c/s1/diag/`)
- Replayed: 784 checks in 42 s. The slow ones are the last ones, 779 to 784 (15.8 s, 5.2 s, 2.3 s, 1.9 s, 1.7 s, 1.1 s; the rest
  under 1.3 s). Five are Silicon's merge questions between two quantified chunks of one field (do `loc(Bp, inv_a(r))` and
  `loc(Bq, inv_b(r))` cover the same receivers; p with q, and q with q after the split), all `unknown`; one is the retry after
  "state consolidation" of the failed `check`.
- Quantifier profile: the statement's own quantifier has 569 instances; `loc_inv` 1791; the largest 2779. No runaway loop. The
  auditor's guess (the trigger feeding the inverse functions) is not supported; a trigger only moves z3's search (V1 worse,
  V3 better on g2).
- Outside the question, evidence only: with `--stateConsolidationMode 0` t1 answers in 5 s (V0) and 6 s (base), but both texts
  then report a SECOND, false error (at the `keep_slot` call, vpr line 245), so the mode changes verdicts and is no fix (and is the driver's: not touched).

## What the plan's answer (first slot where `requires` holds two or more read atoms of the field) would touch
Read from emitted text (`atoms.py`): every method with a statement in the a1 corpus (114 emitted files, both standards: the new tests and V-A's 12
programs among them) and in the self-test's 48 emitted programs with a statement.
- New tests: **none**. V-A: **none**. Self-test `least_*`: **none**.
- Only two older self-test cases: `rngd_two_reads_eat_entry` and `e2c3b3_loop_two_reads_eat_entry_fail` (`f_two_reads`, two atoms;
  loop cases). Both do NOT verify on the base: each expects `permission` at the loop entry (read from the case, not re-run).
  Their text would return to the base's.
- The F3 pair (`range_call_reads_two_atoms_local.c` and `range_call_reads_twice_after_keep.c`) holds a local array: no `requires`
  atom, not touched.
- No committed test covers the form the answer gives up: `need.c` (two read ranges held, two keeps, a lend). The base refuses it
  (`permission`), V0 verifies it. It can be the pin of T-S row 4.

## Recommendation
Do not change the trigger. Take the plan's answer (first slot for that shape, pinned with `need.c`), unless the owner prefers to
keep the statement and accept that some wrong programs of this shape end as "Silicon did not finish" (exit 3, fail closed).
Not measured: whether the first-slot rule is enough; the slow questions arise from any two chunks of one field whose blocks may be
equal, and I did not try such chunks that come from elsewhere than `requires`.
