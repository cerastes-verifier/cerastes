# edg-backend-r (M4.7 session 1): Commit R's strings in encode.cpp, its proof, and the baseline's last step

Read first: `$S/briefings/common.md`. Role `edg-backend-r`: report `$S/edg-backend-r-report-<k>.md`, state
`$S/edg-backend-r-state.md`, scratch `$S/edg-backend-r/`. **Machine share: 3 verifier runs, but the baseline driver of the
agent before you uses them until `$S/base/steps.txt` says `ALL`** (its state file: `$S/edg-backend-state.md`; about
22:20Z); until then you run nothing but the build (`-j 8`). You own `src/backend/encode.cpp` for this task.

1. **The edit (F1, string-only).** In `src/backend/encode.cpp` exactly these message texts (lines at `b22e7529`):
   `:7638`, `:26165` "(a pointer to a function: M4.7)" -> "M8"; `:32261`, `:32440` "`void *` objects: M4.7, M8" ->
   "M8"; `:43609`, `:43659` "a pointer to a function: M4.7;" -> "M8;"; `:44312` "a function type with an array
   parameter: M4.7;" -> "M8;". Keep `:17036` and `:43782` (a later part of this row builds them). Nothing else: no code,
   no comment, no line added. The test comments are already done by the test-mutator (17 files).
2. Build in `$W` under the build lock; `scripts/format.sh --check`; freeze `$S/frozen/r/` as `$S/frozen/base/` was.
3. When the baseline is complete: check its results (`$S/base/`, the counts of
   `internal/pending/m4.6/s8/reports/edg-backend-base-report-1.md` moved by session 9's new tests: 0 self-test problems,
   0 files refused by the lint, 0 mismatches in the rejections), write `$S/base/DONE` with counts and times, and put the
   baseline's summary into your report 1.
4. **The proof of Commit R:** `scripts/rejections.py --base <the base's rejections.txt>` with the new binary: no
   difference in tag or line; the raw outputs through `internal/pending/m4.5f5/s4/tools/rejtexts.py` against
   `$S/base/rej-out`: after normalizing the two worktree paths, exactly the texts of the 7 sites change, each from M4.7
   to M8 as above: list every changed file with its old and new line. `python3 scripts/run_tests.py --check-headers`.
   No other run. A difference beyond that is a stop.
Report 1 when all of it is in; stop every process you started.
