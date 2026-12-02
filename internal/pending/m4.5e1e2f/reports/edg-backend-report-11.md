# edg-backend report 11: Task 11, my share of the preflight on j3q (lane work at b8c7c82cf, not reshipped; the Mac worktree for the docs)

Lane work: HEAD b8c7c82cf, `git status --short` empty before and after; run 23:56 UTC, box load 3.2 / 8.7 / 11.9 (the test-mutator's runs in the same lane were not touched). Commands from scripts/check.sh as read on j3q. Script: build/m4.5e1e2f/pf.sh (logs in the lane's build/e1e2f-pf/).

## In lane work (one script, 44 s)
| # | Command | Result | Time |
|---|---|---|---|
| (check.sh's lint step) | `bash -n scripts/*.sh` | rc 0 | 0 s |
| (same) | `shellcheck scripts/*.sh` | rc 0, clean | 1 s |
| 1 | `scripts/format.sh --check` | rc 0: "format.sh: 96 files conform" | 6 s |
| 2 | `python3 -m py_compile scripts/*.py` | rc 0 | 1 s |
| 3 | `bash scripts/box_lane.sh --self-test` | **rc 1 in the container as is: "a real snap (no paths / paths) failed"**; see below; with a git identity set (GIT_AUTHOR_*/GIT_COMMITTER_* env) it prints "box_lane.sh --self-test: ok" | 4 s |
| 4 | `build/cerastes-vir-selftest build/e1e2f-pf/vir` with check.sh's own sed and comparison | stated 3644 cases (586 rejection, 0 problems), VIR_CASES_MIN=3644: "VIR-COUNT-OK" | 12 s |
| 5a | `scripts/check_edg_config.sh` | rc 0: "edg configuration: ok" | 0 s |
| 5b | `scripts/check_edg_options.sh` | rc 0: "edg options: 386 options match .../cmd_line.c" | 6 s |
| 5c | `scripts/check_vlibc_headers.sh` | rc 0: "4 compilations of vlibc's headers as non-system files: no diagnostics" | 0 s |
| 5d | `python3 scripts/walker_oracle.py` | rc 0: "136 goldens, 1924 facts checked, 0 failed" | 9 s |

**Item 3's failure is the container's, not the script's:** the lane containers have no git identity (`git commit-tree` in the self-test's real-snap case: "unable to auto-detect email address (got 'runner@<container>.(none)')"). The base's box_lane.sh (git show 8ae0d0f2) fails the same way in the same container, and with GIT_AUTHOR_NAME/EMAIL and GIT_COMMITTER_NAME/EMAIL set the current script passes. On the Mac (identity configured) it passes: `bash scripts/box_lane.sh --self-test` = ok (run at 21:58 and after every edit of the script). box_lane's self-test is not in check.sh, so the check on the box does not hit this.

## On the Mac, worktree (doc/ equals j3q's)
| # | Command | Result | Time |
|---|---|---|---|
| 6 | `scripts/build_docs.sh` | rc 0; the log is only "==> antora doc/local-playbook.yml"; 0 lines containing "warn"; the rendered dev/soundness.html holds the struct-types bullet and dev/testing.html names lint_mutate | 2.0 s |
| 7a | `python3 scripts/check_doc_examples.py` | "OK: 26 pages, 422 source blocks, 423 example includes, 392 examples, 0 problems" | 0.6 s |
| 7b | `python3 scripts/check_doc_examples.py --html build/doc` | "OK: 27 html files, 422 code blocks in a cerastes language, 0 problems" | 0.6 s |

Not run (not mine): the lint items, run_tests.py items, check.sh. The format check's 96 files are the Mac-and-box pinned clang-format 23.1.3.
