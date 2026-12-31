# il-analyst "dossier 2": report (S10 s1)

## Done
`internal/pending/s10/dossier/`: `common.md` (11.0 KB), `A4.md` (8.1), `A5.md` (7.9), `A6.md` (6.8), extras `A4-more.md`, `A5-more.md`.
Each ends with `ready`. Nothing run through the verifier; no file outside these, S/ and nothing committed. No counsel call.

## For the orchestrator
1. **`/Users/mattborland/Documents/cerastes/formalizations` does not exist on this Mac** (nothing of that name under
   `~/Documents`). Plan §3.2 step 5(i) reads the CH2O tests from there (26 + 270); the corpus agent cannot.
2. The corpus mutation run's base `6a648313a2` predates the commits of records 0085-0088 (`git merge-base
   --is-ancestor 69e4885832 6a648313a2` and `efde8c268a` both exit 1): A5 has no mutation coverage from it.
3. `internal/pending/s10/tools/README.md` did not exist when I finished; `common.md` and no dossier can vouch for it.

## Not checked
- Nothing was run. "Not emitted when" conditions come from reading the gating lines of a sample of functions, not
  whole bodies.
- Function lines were taken from a signature index and spot-checked; records were read by item heading and selected
  items (0064, 0074, 0075, 0082 mostly by heading).
- Test counts are by file-name prefix; "0 tests combine X and Y" is a regex over code of files with an `expect:`
  header, the files not read. A lead, not a proof.
- From the survey, kept without re-checking: the audits' program counts other than J's, the formal lane's figures
  (781 programs, Lean models).

## Hints seen while reading (places, not verdicts)
- `lower.cpp:39546` against `39557`: the back-edge leak row and the predicate leak rows have different gates (`wbs`).
- `lower.cpp:41026` `loop_may_allocate` looks only at callees' `ensures` sites.
- The end leak row is skipped for a `noreturn` function (`lower.cpp:31927`).
- Lint false refusals that an evaluator would otherwise file: Audit J note 6 (ordering in a written atom's guard or
  beside a quantifier; snapshot over a `static const` array). In `common.md` §2 and `A5.md` §5.
- `cerastes_zeroed` and the sized `owns_block` are refused in a program's contracts (`include/cerastes.h:104-108`);
  do not build attacks on them.
