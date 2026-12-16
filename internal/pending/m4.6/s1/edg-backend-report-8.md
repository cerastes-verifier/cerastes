# edg-backend report 8: the full check's result (all green, equal to session 6) and the box cleanup

## 1. Result of `CERASTES_LONG=1 scripts/check.sh` at `d27523d1` (lane `~/cerastes-e1e2/base`, container `m4.6-s1-check`, `CERASTES_JOBS=48`) [R, from `build/m46s1-check.log` (31116 lines)]
- **Exit code 0** (`build/m46s1-check.exit` = `0`). Last lines: "check.sh: all green" and "check.sh: long tier: ran (CERASTES_LONG=1)".
- Start 2026-12-16 00:23 UTC (bootstrap done 00:23:06; check.sh began right after); end 02:40:54 UTC (the log's and the exit file's last write, 03:40:54 box time); about 2 h 17 min. `date -u` when I read it: 02:41:50 UTC.
- No `FAIL`, `ERROR`, `FAILED` or `Traceback` line anywhere in the log (grep: only test names containing "long").

| Stage | Summary line | Session 6 | Difference |
|---|---|---|---|
| format | "format.sh: 126 files conform"; "check_paths.py: 133784 paths checked ... none refused" | not given | none known |
| headers | "9385 of 9385 headers ok, 0 orphan golden files, 1 skipped" | 9,385 | none |
| doc examples (source) | "check_doc_examples: OK: 29 pages, 547 source blocks, 548 example includes, 494 examples, 0 problems" | not given | n/a |
| mutate list | "376 tests, 12897 mutants generated, 860 reviewed equivalents, 1438 in the safe-direction bucket" | not given | n/a |
| edg configuration / options / vlibc headers | "edg configuration: ok"; "386 options match"; "4 compilations of vlibc's headers ... no diagnostics" | not given | n/a |
| harness self-tests (11 unittest runs) | Ran 1341 (OK, skipped=1), 79 (OK, expected failures=1), 2281 (OK), 118 (OK, skipped=1), 59, 13, 72, 299 (OK), 141 (OK, skipped=4), 45, 33 (OK): 4481 tests in all, none failed | not given as one number | the comparison list gives no figure for this stage: not compared |
| run_tests (with the long tier) | "26522 passed, 0 failed, 12 skipped, native-ok runs: clang 5182, GCC 5182" | 26,522 passed, 0 failed, 12 skipped | **none** |
| viper lint | "lint_viper: 10738 files clean (run 20261216T010005Z-9177d7aa)" | lint 10,738 | **none** |
| VIR self-test | "4441 lowering cases written ..., 1162 rejection cases checked, 0 problems"; "4441 passed, 0 failed, 0 skipped"; "lint_viper: 4441 files clean" | 4,441 | **none** |
| token table | 1 test, OK (22.3 s) | not given | n/a |
| walker oracle | "136 goldens, 1924 facts checked, 0 failed" (unverifiable-by-il_display categories listed) | not given | n/a |
| docs | antora build ran; "check_doc_examples --html: OK: 30 html files, 547 code blocks in a cerastes language, 0 problems" | not given | n/a |
| trees | "EDG tree: fork third_party/edg @ f6ef17b2 (gitlink, clean)", "vlibc tree @ 1636715f (gitlink, clean)" | | |
| skips | `tests/differential/verifast` (1 header skip), `matrix_row_truth_const_assert_c_macos.c` (macos only) | | |

Differences from session 6's counts: **none** (26,522 / 0 / 12; 9,385; 10,738; 4,441 all equal). [I] That the test counts did not move is expected: Commit R changed messages and comments only and no test file's number of tests. The one warning in the bootstrap/build part: "node v22.22.1 found; doc/.node-version asks for 26" (as on earlier box runs [I]).

## 2. Cleanup (box `matt@clang4.cpp.al`)
- Before: zombies 3 lines by `awk '$1 ~ /^Z/' | wc -l` (listed: `[diff]` with PPID 3066512), `df -h ~`: 874G, 435G used, 395G free (53%); `docker ps -a --filter name=m4.6`: `m4.6-s1-check Up 2 hours`; processes in the container: only `docker-init` and `sleep infinity` (the check had ended).
- Done: `docker rm -f m4.6-s1-check` (printed the name); `rm -f ~/cerastes-e1e2/m4.6-s1.bundle`; `git update-ref -d refs/tmp/m4.6-s1` in the lane (`git for-each-ref refs/tmp` is empty); local `build/m4.6/s1/m4.6-s1.bundle` removed (`ls *.bundle`: no such file). The lane HEAD is `d27523d1912b9d7c77fc1d0e7425b026553e708e`, `git status` clean; `build/m46s1-boot.log`, `m46s1-check.log` (2,017,999 bytes) and `m46s1-check.exit` stay in the lane's `build/`. `~/cerastes-e1e2/` holds only `base`. No process of ours is left (box: only my own ssh command line matched "m4.6-s1" once; locally no cerastes/silicon/z3 process).
- After: `docker ps -a --filter name=m4.6`: empty; `df -h ~`: 874G, 435G used, 395G free (53%); zombies 12 lines by the same awk, all `<defunct>` children of 3066512 (a python3 `edgy --config=edg_x86_64_cir --timeout=180 --jobs=48 @tests/.edgy/filters/cir-cpp-corpus.txt`, started about 1 min 40 s before I looked, someone else's run: `[eccp.sh]`, `[cpfe-cir]`, `[diff]`) or of its sibling; none is ours (the container is gone and all our processes ended before). I touched no other container, tree or file; the zombies are transient members of that live run.

`build/m4.6/s1/edg-backend-state.md` updated. Waiting.
