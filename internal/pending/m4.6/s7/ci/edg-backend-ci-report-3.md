# edg-backend-ci report 3 (M4.6 session 7): Audit CI's three should-fix items fixed

Outcome: S1, S2, S3 fixed in my files; nothing committed. The diff of the fix alone, against the audit worktree's copies
(`build/m4.6/s7/audit-ci-wt`): `$S/edg-backend-ci/fix-s1-s3.diff` (156 lines, 4 files: check.sh, ci_profile.py,
test_check_parts.py, decision 0016). **No patch for `scripts/test_run_tests.py` is needed:** the S1 change adds one line the
guard already allows (`if [[ -n "$pr_base" ]]; then`, in `CHECK_SH_PR_BASE_USES`) and one `printf` that names neither variable;
WiringCheckTests, CiGuardTests, CiProfileTests, CiSelectionTests, ProfileExclusionTests, LongTierWiringTests: 92 OK [R] (the
earlier matrix-pin patch is already in the file).

- **S1** (`scripts/check.sh`, the part's last line): with the base set, a part ends
  `check.sh: part <part> green in the PR tier (not the full check)`; without it, `check.sh: part <part> green (not the full
  check)` as before. Header comment updated. `test_check_parts.py`: the PR-tier part test now pins the new line, that the old
  words are absent, that the unsplit tier's `check.sh: green in the PR tier` is absent; the nightly part test pins that
  the full check's parts say nothing of the tier.
- **S2** (`PrTierPartsTests.test_the_union_of_the_parts_is_the_unsplit_selection`): no slicing of the unsplit selection any
  more. For every N in {1, 2, 3, 4, 5, 8} united with the table's (`pr_macos`, `pr_linux`, `macos`, `linux`, read from
  `ci_toolchains.toml`: so raising a count tests the new count), every part's selection is computed by `PrTier.selects`
  over that part's own `select_tests` files, over five change sets (nothing, one test, a helper header, 97 spread tests, a long
  test); the union equals the selection over all tests, the sum of the parts' sizes equals it (no test in two parts), no
  long test. To keep it fast (the whole class ran about 40 s for one N) `Path.resolve` and `helpers_included` are cached in the
  class (same answers). The decision's claim is now exactly that: "for N = 1, 2, 3, 5, 8 and for the counts of the `[parts]`
  table (4 and 8), each part's selection taken over its own files". (What the test cannot show is run_tests.main's use of
  the selection; the probe `selection_probe2.py` of report 2 did: unsplit == the four parts' own `run_tests_of` runs.)
- **S3** (`ci_profile.py parts PLATFORM --event E`): `select()` is called on the event first, so an unknown event exits 1 with
  `no selection for the event` and prints nothing (`pul_request`, `merge_group`, `pull_request_target`, `foo`, empty: tested
  against `matrix` too, which refuses all of them).

## Proofs rerun [R]
- `python3 -B scripts/test_check_parts.py`: **50 tests OK** (76 s).
- Stub-sandbox comparison of check.sh, old (`check.sh.orig`, HEAD's) against new, 8 environments (default, base, long tier,
  static and tests-1-of-3 with and without the base, long): same exit and same commands in all; the output is identical in 6, and
  differs in exactly the two PR-tier part runs, by the one new last line (`... green in the PR tier ...` against `... green ...`).
  The default `check.sh` list is pinned by `test_the_default_run_is_the_whole_check` (passes).
- `ci_profile.py matrix --event ...`: schedule, workflow_dispatch and dispatch `--select all` byte-identical to before the whole
  work (`matrix-before-*.txt`); push and pull_request identical to report 2 (`matrix-after-*.txt`: five entries per platform, 11 jobs).
- shellcheck of check.sh ok. No process of mine is running.
