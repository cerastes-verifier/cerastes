# test-mutator (a fresh instance), M4.6 session 2: Part A's runs on frozen a2 and Part A's lint proof

Read first: `build/m4.6/s2/briefings/common.md`; your predecessor's state file `build/m4.6/s2/test-mutator-state.md` and
report `build/m4.6/s2/test-mutator-report-2.md` (what is written, the generators `build/m4.6/s2/test-mutator/gen_all.py`
and `gen_extra.py`, its `env.sh` and `rt.py`); the edg-backend's report `build/m4.6/s2/edg-backend-report-4.md` (Audit
A's fix: which forms are accepted and refused, the tags and lines of the refusals). Role name `test-mutator-a2`:
report `build/m4.6/s2/test-mutator-a2-report-1.md`, state `build/m4.6/s2/test-mutator-a2-state.md`. **Your files:**
`tests/memory/char_*`, `tests/memory/negative/char_*` (Part B's `str_*` files are another instance's: do not touch
them). **Share: 5 verifier runs; you hold the session's one `run_tests.py` runner.**

1. Fill the 22 new files' guessed tags from report 4 (the `char_reject_macro_*`, `char_reject_paren_init`, the C++
   forms: report 4 accepts `char t[4]("ab")`, `t[8]{"xy"}`, `t[]{"zz"}`), as pre-run corrections (they are not run yet).
2. Point your `env.sh` at **`build/m4.6/s2/frozen/a2/bin/`** (the fixed build; sha256 of `cerastes` 7600658d…) and run
   **all** Part A files (`tests/memory/char_*`, `tests/memory/negative/char_*`, about 96), each once, `-j 5`, timed.
   Corrections after the run only per question 160, each with its reason in the header and listed.
3. `python3 scripts/run_tests.py --check-headers` (Part B's `str_*` pins fail on the unknown tag `cerastes-string`:
   expected; report the count, and that none is a `char_*` file).
4. **Part A's lint proof, with the lint at the base** (the working tree's `scripts/lint_viper.py` holds Part B's
   uncommitted rules, so use the audit worktree's copy, which is the base's:
   `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s2/audit-a/scripts/`):
   `CERASTES_JOBS=1 python3 <audit-a>/scripts/lint_viper.py build/m4.6/s2/a2/vpr` and over
   `build/m4.6/s2/a2/selftest/*.vpr` (the edg-backend's a2 outputs; if `a2/selftest` is missing, say so), then the
   token-corpus test as `internal/pending/m4.6/s1/lint-owner-report-1.md` §1 gives it (with `<audit-a>/scripts/`).
   Expected: 0 problems. Run each from the main worktree; say exactly what you ran.
5. `viper_mutate.py` on the new must-fail verification twins among the 22 (not the `rejected` pins) in a private
   `--vpr-dir` under `build/m4.6/s2/test-mutator-a2/`, within your share; report killed and survivors.
Report outcome first; each file's result; every correction with its reason; the lint and mutation results.
