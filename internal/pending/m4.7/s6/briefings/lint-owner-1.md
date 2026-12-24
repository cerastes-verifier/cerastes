# lint-owner, briefing 1: Part K, Step K2: the pool in lint_viper.py (role name `lint-owner`)

Read `$S/briefings/common.md` first; then `$S/rec/0016-item16.md` ("The Viper lint"; filed as item 16 of `$W/internal/decisions/0016-ci.md`), the plan's §2 "Record 0016, item 16" and §3 "Part K" (K2, Audit K), `$W/internal/notes/side-sessions.md` (last section: the parallel lint), `scripts/lint_viper.py` (its `main`, the per-file rules, the directory-wide checks, the token batch) and `scripts/test_lint_viper.py`'s tests of `main`.

**Your files:** `scripts/lint_viper.py`, `scripts/test_lint_viper.py`, `scripts/lint_mutate.py`, `scripts/test_lint_mutate.py`. The harness-owner holds every other script, `check.sh` included; it calls the lint as `check.sh` does today (no argument needed: the pool's size comes from `CERASTES_JOBS`, else `run_tests.py`'s `default_jobs()`).
**Share:** 8 processes for the pool while you prove it (no Silicon runs in the lint; the token batch is a JVM: count it). `nice -n 10`.

**What to build.** The per-file rules run in a pool of processes (`--jobs`, else `CERASTES_JOBS`, else `default_jobs()`); problems are printed in input order, byte for byte as the serial run prints them; the directory-wide checks (the manifest, stale files, the empty set, the run id) and the token batch stay in the parent, once. **A file whose result does not arrive (a worker that raised, died, was killed; a truncated answer) is an error, exit 2, named; never "clean".** The clean line counts results received, not files handed out. With `--jobs 1` the code path is the serial one of today.
Read first for state between files: module-level caches, sets that one file fills and another reads, an order that matters. List each in your report with file and line: what it holds, whether a result can depend on it.

**Proof** (all on the same tree): the output of the serial run and of an 8-worker run, byte-identical, exit codes included, over (1) a regenerated corpus (`$S/base/vpr`, once `$S/base/steps.txt` ends with `ALL`: I make it after the merge), (2) the VIR self-test's files (`$S/base/st`), (3) `scripts/testdata`, (4) a corpus of refusing files: at least 200 of `lint_mutate.py`'s mutants, kept in your directory; and the per-file results of a serial run in reversed file order equal the forward run's.
**Tests** in `test_lint_viper.py`: a refusing file among clean ones, in each position; a worker that raises, that is killed by a signal, that returns nothing; the order of the output; the count of the clean line; `CERASTES_JOBS` unset, 1, 4, `0`, `x`.

Later in the session (another briefing): Part L's rows (record 0076 item 22).

Report `$S/lint-owner-report-1.md`: with the wall times of the serial and the pooled run on the corpus and the load they were taken under.
