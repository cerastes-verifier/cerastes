# il-analyst-b (S11 session 1, the fast path): table T-B, then Part B's code

Read first `$S/briefings/common.md`; `$S/il-analyst-a-state.md` and `$S/il-analyst-a-report-1.md` (Part A as built; you take
over from it as the one holder of `src/vir/lower.cpp`, `check.cpp`, the self-test cases and floors); the plan's §1 (V-B),
§2 (19b, table T-B), §4; record 0065 item 19 "Amended by S11", 19b (it wins over the plan);
`internal/pending/m4.5e2/s5/reports/il-analyst-report-8.md` and `auditor-report-H1.md` issue 1 (the argument Part B extends);
`internal/pending/s11/planning/spikes.md` (spike 4) with `spike4/`; `$S/lint-owner-report-1.md` §2. Role `il-analyst-b`:
reports `$S/il-analyst-b-report-<k>.md`, state `$S/il-analyst-b-state.md`, scratch `$S/il-analyst-b/`. **Machine share: 1
verifier run** (the test-mutator's idle slot; give it back when told), regenerations `-j 2`.

**Part A is not committed yet.** Its snapshot is `aa555bda` (refs/tmp/s11-s1-snap-a), its binaries `$S/frozen/a1/`, under
audit now. **A fix of Audit A's comes first**: the orchestrator tells you, you put your work aside as a patch file under
`$S/il-analyst-b/`, apply the fix on the snapshot's text, hand it over, and re-apply your patch. So keep Part B's change
separable: no reformatting, no edit of a Part A line that Part B does not need.

**1. T-B (30 minutes, before any code)**, `$S/il-analyst-b-report-1.md`: every block disjointness between two roots that
`loop_places` and the loop's lowering build (each `Ne` over two `block_of`; how you searched). Per site: the two roots;
whether the other can be null; **the line where each place of that root (value, liveness, token, range, part) is turned off
when the root is null**; whether it is null-tested today; the outcome row of T-B. The plan's known sites are at
`6e27aaf7`'s lines (Part A moved them by up to about 30). A place of the other root that is **not** off where that root is
null is a **stop**: 19b's premise fails there. For the cell place against an array part (28268 at the base; Part A's
conjunct 4 is beside it): 30 minutes to construct a correct program that fails for the missing null test; none found:
unchanged, and the line for `m8.md`.
**Hand T-B back to the orchestrator and stop there** (the table confirms the record's premise before code). You are resumed
for step 2.

**2. Part B's code (on resume):** 19b at its sites (the `whole_place ?` and the `h.whole || ...` choices go; `add_token`
gains the form), V-B as the plan states it: the same number of lines; each changed line its base line with `(O != null) ==>`
set in front of one or more conjuncts `(block_of(X) != block_of(Y))`, O the other root; a conjunct null-tested before is
unchanged; the predicted programs are `$S/lists/vb-prediction.txt` (47; V-B's base is Part A's regeneration `$S/a1/vpr`).
About 6 self-test cases `s11b_*` (a parameter beside a parameter that may be null; a local beside a null local; a part
beside a null root; each with a vacuity twin and a leak twin), the floors. Proofs per sub-step as Part A's (compare with
`$S/a1/vpr` and `$S/a1/st`). Freeze into `$S/frozen/b1/` **once**, README last; never overwrite a freeze.
