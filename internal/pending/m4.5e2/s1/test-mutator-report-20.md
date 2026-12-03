# test-mutator report 20 (instance 4): the preflight, 2026-12-02/03

Result: every step exited 0. Nothing failed, nothing was fixed, no file in the worktree was changed by me.

Lane work (~/cerastes-e1e2/work), shipped refs/tmp/e2-c4 at 23:47 UTC (inside the 21:00-05:00 window, 32 jobs), built with
`scripts/box_lane.sh run work scripts/bootstrap.sh --build-only` (6 s, up to date). Lane `git rev-parse HEAD` =
f9774f1bc3ffe84befa04acac3136a4751d9ca74; `git status --short` empty before the run and after it.
Script: build/m4.5e2/preflight/preflight.sh (lane copy build/m4.5e2-preflight.sh; never run again). It ran once, 23:48 to
00:07 UTC: total 1133 s in the script, 18 min 56 s wall through box_lane. Log: build/m4.5e2/preflight/preflight.log; the full
output of each step: build/m4.5e2/preflight/m4.5e2-preflight-full-<step>.txt; console: console.txt.

| step | exit | time | one line |
|---|---|---|---|
| a1 bash -n scripts/*.sh | 0 | 0 s | silent |
| a2 shellcheck scripts/*.sh | 0 | 2 s | silent |
| a3 format.sh --check | 0 | 6 s | 98 files conform |
| a4 py_compile scripts/*.py | 0 | 1 s | silent |
| a5 run_tests.py --check-headers | 0 | 10 s | 6972 of 6972 headers ok, 0 orphan golden files, 1 skipped (tests/differential/verifast) |
| a6 check_doc_examples.py | 0 | 1 s | 26 pages, 427 source blocks, 428 example includes, 397 examples, 0 problems |
| a7 vlibc_contracts.py check (check.sh's line) | 0 | 0 s | silent |
| a8 mutate.py --validate | 0 | 5 s | 374 tests, 12864 mutants generated, 860 reviewed equivalents, 1433 safe-direction bucket |
| b1 check_edg_config.sh | 0 | 1 s | edg configuration: ok |
| b2 check_edg_options.sh | 0 | 6 s | 386 options match cmd_line.c |
| b3 check_vlibc_headers.sh | 0 | 0 s | 4 compilations, no diagnostics |
| c1 test_run_tests.py (CERASTES_REQUIRE_E2E=1) | 0 | 778 s | Ran 1288 tests, OK (skipped=1) |
| c2 test_walker_oracle.py | 0 | 21 s | Ran 79 tests, OK (expected failures=1) |
| c3 test_lint_viper.py | 0 | 147 s | Ran 1490 tests, OK |
| c4 test_lint_mutate.py | 0 | 0 s | Ran 33 tests, OK |
| c5 test_lintcmp.py | 0 | 1 s | Ran 12 tests, OK |
| c6 test_mutate.py | 0 | 14 s | Ran 299 tests, OK |
| c7 test_vlibc_contracts.py | 0 | 0 s | Ran 141 tests, OK (skipped=4) |
| c8 test_object_identity.py | 0 | 7 s | Ran 45 tests, OK |
| d1 VIR self-test generation | 0 | 13 s | 3725 lowering cases written, 640 rejection cases checked, 0 problems; 3725 >= VIR_CASES_MIN 3725 |
| d2 lint_viper.py build/vir-selftest/*.vpr | 0 | 100 s | 3725 files clean |
| e walker_oracle.py | 0 | 10 s | 136 goldens, 1924 facts checked, 0 failed |
| f1 build_docs.sh | 0 | 9 s | built (node v22.22.1, antora 3.2.3 present in the lane); no warnings |
| f2 check_doc_examples.py --html build/doc | 0 | 1 s | 27 html files, 427 code blocks in a cerastes language, 0 problems |
| g1 edg_tree.py describe --verify-build | 0 | 0 s | fork third_party/edg @ f0ed5525 (gitlink, clean) |
| g2 vlibc_tree.py describe | 0 | 0 s | third_party/vlibc @ 6e41fbee (gitlink, clean) |

Not run, as the briefing says: the "tests" step (full run_tests.py) and the VIR self-test's harness run over the 3,725 cases
(`--expect-passed`).
Notes: the lane built the docs itself, so the Mac-run docs are no longer the only evidence. In the Mac worktree
`git status --short` shows internal/decisions/0065-... and internal/handoff.md modified: those are the orchestrator's, not mine.
I read check.sh, the plan's preflight row and my state file; I ran everything above through box_lane.sh in lane work only.
No shell or waiter left running by me.
