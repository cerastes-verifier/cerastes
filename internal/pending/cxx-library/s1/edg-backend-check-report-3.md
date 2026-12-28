# edg-backend-check, report 3 (final): all nine parts GREEN on 89aeba18432ad78338cc4c15fa88478c95ae7745, each with exit 0

| part | machine, jobs | start (UTC) | end | passed | failed | lost | skipped | VIR passed |
|---|---|---|---|---|---|---|---|---|
| static | clang4, 24 | 12:10:36 | 12:33:37 | self-tests 6646, contracts 103 | 0 | 0 | 8 self-tests | - |
| long | clang4, 24 | 12:33:37 | 13:33:26 | 156 | 0 | 0 | 0 | - |
| tests-1-of-7 | workstation, 10 | 12:08:32 | 12:59:23 | 6415 | 0 | 0 | 0 | 813 |
| tests-2-of-7 | workstation, 10 | 12:59:23 | 13:57:26 | 6554 | 0 | 0 | 1 | 885 |
| tests-3-of-7 | clang4, 24 | 15:16:48 | 15:40:34 | 6386 | 0 | 0 | 3 | 843 |
| tests-4-of-7 | clang4, 24 | 14:52:17 | 15:16:48 | 5927 | 0 | 0 | 3 | 818 |
| tests-5-of-7 | clang4, 24 | 14:21:45 | 14:52:17 | 6543 | 0 | 0 | 2 | 863 |
| tests-6-of-7 | clang4, 24 | 13:57:44 | 14:21:45 | 6626 | 0 | 0 | 3 | 825 |
| tests-7-of-7 | clang4, 24 | 13:33:26 | 13:57:44 | 6266 | 0 | 0 | 0 | 900 |

Last line of each part: "check.sh: part <name> green (not the full check)", with the part's own name.
Sums: harness 44873 passed, 0 failed, 12 skipped (all "runs on macos only"); VIR 5947 of 5947 cases, 1906 rejections; test files 15671 of 15671.
No test reached a time limit; no run was lost. FAIL lines in the nine logs: 0. Wall time 12:08Z to 15:40Z.
static: run_selftests OK, 16 suites, 6646 tests in 684 units, 1 expected failure; shim fingerprint 6365 runs, 0 differences not allowed, 0 stale;
docs, HTML check, token table, walker oracle green. Every part warns: vlibc 8034236e NOT YET PUSHED (push vlibc's main before cerastes main).

## Discarded: tests-3 on the workstation (failures of a full /tmp, not of the tree)
89 FAIL lines when reported, 97 at the stop (55 files). Proof:
- the log: "cerastes verify failed (exit status 3, a tool failure; ...): cerastes: error: the preprocessor failed on the program as cerastes reads it"
- the shell at 14:25:43Z: "pwd: write error: Disk quota exceeded"; /tmp (tmpfs 30 GB, usrquota) 24 GB used at 14:25:55Z, 17 GB of it
  in another session's /tmp/claude-1000/s/890341636146
- all 97 failed runs are PASS lines of clang4's tests-3 on the same commit.
73 of the 97 say "a tool failure"; the other 24 say only "missing error" or "no error: line" (no unexpected diagnostic in the log).
The log itself has no "quota" line. Kept: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check/logs/evidence-tests-3/tests-3-of-7.log

## Other runs not counted (logs in /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check/logs/discarded/)
static at 2857ea54c9 (red: verifying.adoc:236), the by-hand stages (red: docs HTML check), tests-1 at 2857ea54c9 and at fbefbc584f.

## Machines at 15:41Z
clang4: boot ID unchanged, oom_kill 0, zombies 0, container cxxlib-check sleeping, lane ~/cerastes-cxxlib (8.8 GB), tree clean.
Workstation: no unit or process of the check; /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check/check-wt (7.0 GB) clean. Zombies there are not ours (speech-dispatcher, an m4.5e3 run).
The slice cerastes-cxxlib.slice is still at 34 GB (runtime), and /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/tools/memrun now sets 34 GB (both changed on your word).
My faults on the way, none touching a result: the first clang4 queue got only one part (ssh split the list), filled before static ended.
Cleanup, at your word only: /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check/box.sh clean, then /home/matt/Documents/cerastes/cerastes/.claude/worktrees/cxx-library/build/cxx-library/s1/edg-backend-check/local.sh clean. Logs are fetched. Counsel calls: none. No repository file edited.
