# edg-backend-box report 2 (M4.7 s1, phase 2: the full check is started)

**Outcome: the full check is running** on clang4 at 60c53de005b67eb5f8f0fe442c2f45444416ad28, in `m4.7-s1-check`
(Init=true), started 22:16:04Z. At 22:46:52Z: build, tree checks, lint and edg configuration done; harness self-test
still running; no `FAIL`/`ERROR` line. The `tests` stage has **not** started yet. No result exists. [R]

## Start [R]
- Before (22:15Z): no `m4.6-s10*` container; load 28.9/18.9/14.0 (drone CI and `cir-*` starting up), 229 GB available,
  disk 426G avail, zombies none. So CERASTES_JOBS=64 (the container's env), inside the uncapped window.
- Bundle a66e596e..m4.7 (`$S/m4.7-s1-r.bundle`, on the box `~/cerastes-m4.7/`); lane detached at 60c53de0, `git status`
  clean, submodules EDG f6ef17b29e, Silicon 6b540aa45e (silver f02e701), vlibc 3e4d20f.
- `docker exec -d -e CERASTES_BUILD_JOBS=48 m4.7-s1-check bash -c "unset CERASTES_CHECK_BASE CERASTES_CHECK_PART; cd
  /work/cerastes && scripts/bootstrap.sh --build-only > build/m47s1-boot.log 2>&1 && CERASTES_LONG=1 scripts/check.sh >
  build/m47s1-check.log 2>&1; echo \$? > build/m47s1-check.exit"`. The container's env has neither CHECK variable.

## Watched [R]
- boot log ends "toolchain ready"; EDG tree and vlibc tree clean; format 139 files conform; check_paths 136963 paths ok;
  headers `10937 of 10937 headers ok, 0 orphan golden files, 1 skipped`; check_doc_examples 524 examples, 0 problems;
  mutate corpus lint `378 tests, 12919 mutants generated`; check_parts `10937 test files, 37 long`; edg configuration and
  options ok; vlibc headers ok.
- harness self-test so far: `Ran 1445 tests in 1158.219s OK (skipped=2)`, `Ran 79 ... OK (expected failures=1)`;
  `test_lint_viper.py` in progress.
- One difference from session 9 (1445 with 1 skipped): 2 skipped here. [I] The extra one is
  `test_the_real_site_has_no_chrome_pre_or_backticks` (scripts/test_run_tests.py:4209), which skips when `build/doc` is
  missing: this lane is fresh and `check.sh` builds the docs later (`build/doc` was absent at 22:38Z [R]). Not verified by
  a verbose run.
- Wall time: the self-test is slow (`test_run_tests.py` alone 19 min).

## Numbers at 22:46:52Z [R]
load 19.8/24.7/32.5; 223 GB available; disk 426G avail; zombies none.

## Processes
Only the detached check in the container. I left no waiter. A local `until ... test -f .../m47s1-check.exit` loop
(pid 2074461) exists that I did not start; I did not touch it.
