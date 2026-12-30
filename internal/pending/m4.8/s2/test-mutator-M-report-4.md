# test-mutator-M instance 4: item 0 (with M1 to M3) and Part 2 up to the method

## Verdict
Item 0 and M1 to M3 are done and green; nothing is committed or staged. The method is at `lane-m/method.md`. **It needs one ruling before the whole reading:** by 2212's letter and the tool's
whole-row group about 3,000 groups would stay unexplained; I recommend counting a kill "elsewhere" by the emission site of the lowering (method section 4 (b)).
(Paths below are under `W/build/m4.8/s2/` unless they start with `scripts/` or `tests/`.)

## Item 0 and M1 to M3
- The leak: reproduced with each of the two classes before `VerifyPathsTests` (3 failures); mended; both orders green.
- `lane-m/leaks.py` over all 205 classes (1,735 tests, none failed) found four globals of `rt` left changed. Mended: `VPR_DIR` (`StdlibFrontEndTests`, `LibraryGoldenTests`); `_VPR_LOCKS`
  (9 classes, all `VerifierMixin`: one `addCleanup(rt.release_vpr_locks)`); `_ignored_inherited` (`RealNativeTests`, `NativeEnvironmentAuthorityTests`). Left: `_registry_cache` (20 classes), a memo
  keyed by path and mtime that changes no behaviour. Re-run over the changed classes: only the memo (`lane-m/leaks-after.log`). Patch: `lane-m/vprdir.patch` (all of `test_run_tests.py`'s diff), in the tree.
- M1: `mutate.timed_out` takes the driver's line only; the test turned round and renamed; docstring corrected.
- M2: `tests/README.md`: `drop-marker`, `swap-marker`, `undecided` and its rule.
- M3, on the final text (`lane-m/final-text.md5`, checked after the run): `test_mutate.py` 408 OK; `test_run_tests.py` whole in one process 1,735 ran, OK (1 skipped), 1,529 s; `--check-headers` green.
- `mutate.py` copied to clang4 `~/cerastes-lanes/m4.8-mutate/tree/scripts/` (md5 equal); every `mu.` name `mutate_run.py` uses exists and `timed_out` keeps its signature. Not re-run there.

## A change you did not ask for (my files; review it with the commit)
The run's frozen tool names some bound mutants `guard-widened` (218 mutants, all stronger rows). The committed `--owed` did not know the name and counted their kills as covering.
`scripts/viper_mutate.py` `effective_class` now reads it as a stronger row; a test in `scripts/test_viper_mutate.py` (144 OK). Without it the report said 3,913 open groups; with it 3,823 + 249.

## Part 2
- Numbers: method section 1 (`lane-m/survivors.md`, `classify.txt`); phase 1 at 58,829 of 95,825 when fetched.
- Named entries of "Read with the run": method section 5 (`named.txt`). Three (439 (b), the lost read chain, the unbound `offset_of` terms) are not reached by any mutant class.
- Groups killed only by the two tests S19 flips: 0. Groups held only by tests S19 to S21 change: 0. Both on phase 1 so far: run `classify.py` again at its end.
- `tests/long`: 287 groups in `lane-m/long-targets.tsv`; 215 may yet be killed by phase 1, so re-run `long_groups.py` first. A runner with the 1800 s limit is NOT written.
- Hand-shown examples run: `lane-m/shown/pairs.out` (shadowed, backstop), `shown/redundant.out` (redundant). "C cannot reach" is by reading.

## Not run or not done
- The peel over the whole corpus, the site patch, any twin, `survivors.md` in `internal/pending/m4.8/mutation/`.
- The pilot is 40 groups of the two dropping classes, small Viper files only, up to 3 tests a group: the 15 % is rough.
- The nine F18 groups of test-mutator-V are not in the corpus run's Viper (counsel's F-Q3): not entered anywhere by me.
- Counsel's note on `undecided` (run the listed mask mutants again on a quiet machine before reading them): for whoever reads the mutate.py run.
- The harness suites (which verify on their own) ran beside my peel pilot; I did not measure how many verifier runs of ours stood at once against the limit of 2.

Processes of mine: none left. counsel calls: none. State: `test-mutator-M-4-state.md`.
