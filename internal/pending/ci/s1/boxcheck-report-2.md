# boxcheck report 2: the one combined full check of the CI side session and S15, on clang4

## Before the start (recorded 2026-12-25T22:55:36Z)
- Commit checked out in the lane ~/cerastes-ci/base (git rev-parse HEAD): 994d35924bf54655c45267594774710ff5db8b06 (branch join-ci-s15), tree clean; EDG c8a18a5c47, silicon 6b540aa45e (silver f02e701063), vlibc 3e4d20f8fe.
- Boot id: a1d25e47-b727-4e08-a4fd-f8f139dd22b0
- Load (uptime, box 23:55:21 local = 22:55:21Z): 17.42, 25.12, 25.29 (172 cores); 240 of 251 GB available.
- Start time (UTC): see "Started" below. Jobs: 48 (inside 21:00-05:00 UTC, load under 100). Container ci-check: --init, memory limit 120g (128849018880 bytes); memory.events before: low 0 high 0 max 0 oom 0 oom_kill 0 oom_group_kill 0 sock_throttled 0 
- Command: CERASTES_CI_PROFILE=ubuntu-26.04 CERASTES_JOBS=48 CERASTES_LONG=1 CERASTES_CHECK_KEEP_GOING=1 scripts/check.sh (CERASTES_TIME_SCALE, CERASTES_CHECK_PART, CERASTES_CHECK_BASE unset); log build/ci-full.log, status build/ci-full.exit.
- No other cerastes check: s15-check holds only its sleep infinity.

## Pre-checks (all four held; logs in build/ of the lane, copies in build/ci/s1/boxcheck/)
- (a) part static: exit 0, "check.sh: part static green (not the full check)", 22:36:34Z to 22:49:36Z, 48 jobs.
- (b) run_selftests: OK: 15 suites, 6123 tests in 627 units; every suite 0 failures, 0 errors (skips: test_run_tests 1, test_viper_tokens 1, test_vlibc_contracts 5; 1 expected failure in test_walker_oracle).
- (c) VIR self-test: 5497 lowering cases, 1717 rejection cases, 0 problems.
- (d) regeneration again after the static stage (which removes tests/long from its directory): "python3 scripts/regen_vpr.py --out build/vpr-regen -j 48" (build/env.sh sourced): files expected 17226, written 17226, missing 0 (103 s), exit 0; then "python3 scripts/lint_viper.py -j 48 build/vpr-regen": "lint_viper: 17226 files clean", exit 0, 22:52:05Z to 22:54:36Z. 17226 .vpr files in the directory (94 under tests/long).

## Started
2026-12-25T22:55:39Z (build/ci-full.start); first stage line "==== edg tree  [22:55:39]". The environment of the check.sh process: CERASTES_CI_PROFILE=ubuntu-26.04, CERASTES_JOBS=48, CERASTES_LONG=1, CERASTES_CHECK_KEEP_GOING=1.
