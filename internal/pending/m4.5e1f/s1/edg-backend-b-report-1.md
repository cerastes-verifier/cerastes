# edg-backend (2nd) report 1, M4.5e1f session 1: Commit 1's assembled proof (2026-12-27, UTC)

S = build/m4.5e1f/s1. a2 = refs/tmp/e1f-s1-a2 (ec19690e2f). c1 = refs/tmp/e1f-s1-c1 (1a30ca16bf), S/c1-wt, S/frozen/c1:
THE COMMIT IS CUT FROM W; src, scripts, tests, include of W equal c1 (checked 02:36). After c1 only memory.adoc,
record 0081 and encoding.md changed (documents); the docs build ran on them.

## Table
| step | result | time | log |
|---|---|---|---|
| a2 snapshot, build, S/frozen/a2 | ok, rc 0 | 2 min, done 02:03:55 | edg-backend/a2-build.log |
| c1 snapshot, build, S/frozen/c1 | ok, rc 0, 30 warnings as the base | 61 s, 02:29:51 | c1-logs/build.log |
| floors, encoding.md (1917) | VIR_CASES_MIN 5546 (1717 rejections unchanged); sentence with the element atom | 02:30 | shellcheck ok |
| self-test a2 / c1 | 5545 / 5546 cases, 1717, 0 problems; c1 = a2 plus least_owned_range_two_cells_first_slot.{vpr,map} | 26 s / 22 s | a2-logs/st.log, c1-logs/st.log, st-diff.log |
| self-test lint: a2 all, c1 new file | 5545 clean; 1 clean | 161 s / 1 s | a2-logs/st-lint.log, c1-logs/st-lint-new.log |
| regeneration a2 (-j 4) | 17328 written, 0 missing | 1067 s, 02:22:51 | a2-logs/regen.log |
| T-U against base (a2) | 17222 in both: 17202 identical, 20 restored, 0 failed; V-A = a1's 20 files exactly; only base: the 4 removed pins' files; only new: 106 | 39 s | a2/unleast-base.log, a2/v-a.txt |
| new programs, T-K (a2) | 94 with a statement, unleast refuses 0; 12 without (none lends); V-A inside T-K's marked and expected | - | a2/va.log |
| a2 against a1, paths normalized | 17326 programs, 0 differ; only a2: range_least_two_ranges_pin.c (2) | 5 s | a2/cmp-a1.log |
| c1 emission of a2's inhale programs | 114 programs (228 files), 0 differ from a2 | 5 s | c1-logs/regen-inhale.log, cmp-inhale.log |
| corpus lint (a2 regeneration) | 17328 files clean | 688 s, 02:34:52 | a2-logs/corpus-lint.log |
| token table corpus test (a2 vpr without tests/long + st) | OK with a2's st; OK again with c1's st | 131 s / 134 s | a2-logs/token.log, c1-logs/token.log |
| rejection corpus (a2) against base | records byte-identical (6402 runs, 8954 lines); raw texts 6402 compared, 0 differ | 272 + 174 s | a2-logs/rej*.log, a2/cmprej.log |
| static stages (a2 = W) | green: format, check_paths, --check-headers 14348/14348, doc examples, vlibc list, mutate --validate, check_parts, edg config and options, vlibc headers, walker oracle, build_docs, html | 1 min | edg-backend/a2-static.log |
| c1: format, --check-headers (in c1-wt) | 169 conform; 14348/14348 ok | 7 s, 33 s | c1-logs/format.log, check-headers.log |
| docs on W, final documents | build_docs clean; check_doc_examples 0 problems; --html 32 files 0 problems | 02:31:19 to :21 | c1-logs/build-docs.log, doc-examples*.log |
| harness self-tests (a2 = W), no Silicon | 279 pool classes (2464 tests) + 7 alone (107): all green after two environment causes below; no JVM | 255 s + 88 s | edg-backend/a2-selftests-*.log, a2-selftests-{units,alone}/ |
| trial merge and 40-line check (a2, again c1) | same both; see merge note | 1 s | edg-backend/a2-trialmerge.log, c1-logs/trialmerge.log, near40.log |

## Red results and their causes
1. DiagCommandTests (1 test): my runner ran it with cwd = scripts/. OK with cwd = W.
2. test_vlibc_contracts, 3 classes (5 tests): by default they read the owner's live clone ~/Documents/cerastes/vlibc
   (HEAD 3d992b4, ahead of the pin 3e4d20f; `strncpy` in parentheses). All 190 tests OK with
   CERASTES_VLIBC_INCLUDE_DIR=third_party/vlibc/include/vlibc (edg-backend/a2-selftests-reruns.log).
   A plain scripts/check.sh on THIS workstation would be red there.
3. The alone run's rc 1 is my watcher's false positive: the one "JVM" is `cmake ... -DCERASTES_SILICON_JAR=...silicon.jar`.
4. Trial merge and 40-line rule: ruled by the orchestrator (not a stop).

## Merge note (s15 b0b4fba098, m5b f4300ee669)
- selftest.cpp include lines: ours selftest_cases108.inc beside s15's 106: keep both.
- selftest.cpp main(): define_least_cases() beside define_cstl_cases(), define_rosg1_cases(): keep both, order free.
- check.sh floors: the merger measures the sum.
- Documents: s15: internal/questions.md, status.md. m5b: internal/notes/README.md, notes/done.md, questions.md, status.md, plan.md.
- No conflict in lower.cpp, lint_viper.py, lint_mutate.py, emit.cpp.
- Logged deviation, 40-line rule (s15 commit 8c437f1b88, its "3c" block, after the plan; 0 pairs against 9604346b7e),
  lower.cpp at main's line numbers, ours / s15: 20497..20498 / 20475..20476 (gap 21); 20497..20498 / 20495..20496
  (gap 1); 20531..20532 / 20495..20496 (35); 20535..20536 / 20495..20496 (39); 20616..20617 / 20580 (36);
  20620..20621 / 20580 (40). Merge M looks at these first. lint_viper.py: 0 pairs.

## Not run
- The lint's three suites (lint-owner). Classes that start Silicon: test_run_tests EndToEndTests, ClassifyRealSiliconTests,
  UninitMarkerEmitsNothingTests, LibraryFixtureTests, SystemFixtureTests, CommandLineCommaPasteTests,
  EvaluatedOtherwiseLiveTests, RealDriverTests; test_viper_mutate SiliconTests. No prover run at all.
- On c1: whole regeneration, corpus lint, unleast, rejection corpus, static stages other than the above, self-tests
  (your ruling: a2 stands; c1's lower.cpp change only switches a statement off).

## Deviations
- Lints at CERASTES_JOBS=4 (your "-j 4"), not 1. memrun for regeneration and rejections.
- run_selftests.py has no filter: own runner edg-backend/selftests.py, one process per class. Its alone part ran
  BootstrapGitEnvironmentTests, which runs bootstrap.sh --build-only in W (as check.sh does), beside the lint-owner's runs.
- One token test run was cut by my own 170 s timeout and repeated whole.
