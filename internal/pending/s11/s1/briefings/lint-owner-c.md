# The lint, round 2 (S11 session 1): Audit LA's blocking item, then Part B's admission

(For the holder of the lint: lint-owner-b, or a fresh instance from `$S/lint-owner-b-state.md`.) Read
`$S/auditor-report-LA.md` (B1, S1 to S3) with its probes `$S/audit-la/`, and `$S/auditor-report-B.md` finding 1. Files and
rules as in `$S/briefings/lint-owner-b.md`; reports `$S/lint-owner-b-report-<k>.md` onwards.

**Step 1 (blocks Commit 1): B1.** `lint_cell_place_chains` judges **each occurrence of a chain**, not the method's set of
texts. What it must establish, for every chain occurrence (the `invariant` line, the prior of a later clause's line, an entry
or back-edge `assert`, inside a quantifier body or not) that reads `q.v_T` and ends in the dummy, in a method where a framing
of a read of that `q` and field names a token ghost:
- its cell-place arms are **exactly** the token-ghost disjuncts of the framing for the same `q` and field, each once: none
  missing, none twice, none of another pointer (a neighbour's arm in place of its own is refused: the auditor's
  `two_swap.vpr`); each arm's condition is the framing disjunct's text;
- the same for each flag-chain occurrence against the framing's pointers (with `kd_`);
- the framing it is compared with is that of **the same loop and the same read**, not any of the method's; say how you
  bind the two, and refuse what cannot be bound (positive identification), without refusing any correct line of the corpus.
Chains with no token ghost in their framing stay as judged today. If a chain's arms cannot be bound without refusing correct
text, stop and report the line.
Tests: the auditor's B1 mutants on the fixture (arm removed on line 97 only, on 98 only, on both), the swap, an arm twice,
the flag chain's twins, two loops with the same clause (one loop's arm removed); each with the rule off to see it fail.
Battery: classes `value-arm-removed`, `flag-arm-removed`, `value-arm-swapped`, `flag-arm-swapped`, one occurrence at a time,
over the 6 programs of the bounded run and the auditor's `two.c`: every one refused, or run through Silicon (1 run at a
time) and listed.
Proofs: the base lint as oracle over `$S/base/{vpr,st}`, `$S/a1/{vpr,st}` **and `$S/b1/{vpr,st}`** (rule-only runs as
`lint-owner/rule_only.py` where that is the whole difference): no correct file refused; `test_lint_viper.py`,
`test_lint_mutate.py`, `test_viper_tokens.py`, `format.sh --check`. Print progress in any run over 10 minutes.
**When step 1 is proved, copy its text for the cut**: `$S/c1/lint_viper.py`, `$S/c1/test_lint_viper.py`, and list the
fixtures that belong to it. Correct S3 in report 2 or 3.

**Step 2 (Commit 2): the leak row's admission** (`carried_term_family`, about line 5439): the `kt` family's alias guards admit
exactly `((O != null) ==> (block_of(P) != block_of(O)))`: P the term's own pointer first, one O in both positions, O not P.
**And bind the term**: the term's whole guard is the guard of the token invariant of its own `kt_` ghost and pointer in the same
loop (the auditor's `$S/audit-b/exempt_check.py`: 94 of 94 and 190 of 190 terms today), so that the exemption is never wider
than what the invariant carries. If that binding refuses any line of the corpora, leave it out, say which, and keep the
admission alone. Tests: two different identifiers; O = P; `== null`; the test without the block conjunct; `||`; a guard one
conjunct short of its invariant's; another loop's guard.
Then T-L on Part B's text (`$S/b1`, the 52 programs of `$S/lists/vb-prediction-2.txt`, the new tests, the 15 + 12 self-test
cases): the battery's classes `no-null-test`, `wrong-root`, `own-root` at the token places, the pairwise guards, the value place
against a part and the leak row. Every leak-row mutant is refused by the binding or run through Silicon, none sampled; of the
rest one per (class, line kind) against a must-fail twin of Part B. 0 refused on the unmutated text with the new lint.
Hand back after step 1 (report 3), and go on with step 2 only when told, or at once if the hand-back would end your run: then
write report 3 first and continue.
