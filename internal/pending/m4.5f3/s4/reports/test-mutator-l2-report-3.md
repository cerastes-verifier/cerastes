# test-mutator-l2 report 3 (M4.5f3 session 4, Part L, Task B: the 144 files moved in and run)

Written 2026-12-14. **Outcome: all 144 Part L files pass: `773 passed, 0 failed, 0 skipped, native-ok runs: clang 255, GCC 255`, one `run_tests.py -j 5` run, wall time 3 min 20 s (real 3m19.78s; user 36m59s)** [R: `test-mutator-l2/run1.txt`, `run1.time`]. `python3 scripts/run_tests.py --check-headers`: `9153 of 9153 headers ok, 0 orphan golden files, 1 skipped` [R]. The binary was `build/cerastes`, sha256 `00796955b7a8...` = `frozen/l1` (checked before the run and after both runs).

- **Moved:** `sh mv_l.sh` ("moved 144 files"); `rm tests/annotations/negative/ghost_e_lemma.c tests/annotations/negative/ghost_e_lemma_call.c` (the owner's Q-s4-2; plain `rm`, no `git rm`). `git status` shows 144 new `lemma_*` files plus the two deleted ones (146 lemma-related entries).
- **Per file:** every one of the 144 files passes in every declared mode (773 runs counting each mode and each native-ok compiler); the per-file PASS lines are in `test-mutator-l2/run1.txt` (17 positives, 29 must-fail twins, 98 pins; the file list is `partl_files.txt`). No FAIL, no finding.
- **Corrections after the move: none.** No `expect:` line was edited after the move or after any harness run. The corrections made before the move (Task A2's, report 2, items (a) to (l), against `frozen/l1` probes) are pre-run corrections of files that were not yet in `tests/`; they are the only ones, and each is described in report 2 and in the UNSURE text of its file ("the extra expect lines were read from the probes, not predicted").
- **Must-verify that does not verify / must-fail that verifies:** none.
- **Machine:** one runner, `-j 5`; Silicon at most 5 at once; nothing of mine is running now (the `run_tests` entry `ps` shows afterwards is another agent's).

## README / harness mismatch (do not change now)
`tests/README.md` line 229 is the file that is wrong: it says a `-D` (discretionary) diagnostic "is ignored", but `scripts/run_tests.py` keeps it (`FeDiag.discretionary` is stored and never read; `compare_diags` counts every warning), so an unlisted `#177-D`, `#550-D`, `#951-D` ... is an "unexpected warning" and each must be a `frontend-warning` line. (The tests that passed prove the code's reading: ten Part L pins list such warnings.)
