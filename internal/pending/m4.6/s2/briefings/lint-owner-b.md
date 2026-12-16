# lint-owner (a test-mutator instance), M4.6 session 2: Part B's lint rules (record 0075 item 18)

Read first: `build/m4.6/s2/briefings/common.md` (rules for every agent) and `part-b-common.md` (Part B's scope, the
interface files, the order, your share: **1 verifier run; every lint with `CERASTES_JOBS=1`**); record 0075 items 5
to 7 and 18, and record 0067 (the lint) items 1 and 17; your session 1 predecessor's report
`internal/pending/m4.6/s1/lint-owner-report-1.md` (all of it: §5's plan B1 to B7 is your work list, §6 its open
points) and state `internal/pending/m4.6/s1/lint-owner-state.md`. **Your files:** `scripts/lint_viper.py`,
`scripts/viper_tokens/`, their tests (`scripts/test_lint_viper.py`, `scripts/test_lint_mutate.py`,
`scripts/test_viper_tokens.py`) and testdata, and the token corpus. Role name `lint-owner`: reports
`build/m4.6/s2/lint-owner-report-<k>.md`, state `build/m4.6/s2/lint-owner-state.md`.

**Work.** B1 to B7 (Part B's string rules only; Part C's and M's rules wait for their parts), each as **positive
identification** with its mutation battery (record 0067's style): the `str_fz_schar` and `str_fz_uchar` blocks as
fixed prelude blocks (each printed only when used), `exists` admitted only inside them, an application of one only
as the right-hand side of the ghost-binding line at a call with its `application.precondition` map id, the string
atom's rows on a pointer formal with its `sl_<p>` formal, the ghost formal itself, case (ii)'s plain `assert`. The
emitted text is the il-analyst's `build/m4.6/s2/part-b-vir.md` once it is written (it is the agreed interface): until
then work from record 0075 and your report 1, and adjust to the file when it appears; a difference you cannot
follow goes to the orchestrator. You may edit your files now (they are not Part A's).

**Proof** (when the orchestrator names Part B's frozen build and its regenerated Viper): `scripts/lint_viper.py` over
the regenerated tree and over a fresh VIR self-test directory, 0 refused (both lint commands, report 1 §1); the
lint's tests pass (`test_lint_viper.py`, `test_lint_mutate.py`, `test_viper_tokens.py` with the token corpus);
`scripts/format.sh --check` if it covers your files. Audit BL (60 minutes, in parallel with Audit B) will hand-write
Viper that passes your rules with an `exists`, a second `str_fz` or a ghost the encoder never writes: close those
doors. Report as `lint-owner-report-1.md` (design, before the proof) and `-2.md` (the proof); outcome first.
