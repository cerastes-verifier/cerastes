# test-mutator report 2 (Step 0, Task 1: R3 on the frozen build)

Ran, 16:38:43 to 16:39:10 UTC (`date -u`), capped table in force, lane `work` (6 jobs), nothing else running from this role:
`. build/m4.5e1e2f/box.env && scripts/box_lane.sh run work python3 scripts/rejections.py build/m4.5e1e2f/s0/rejected-base.txt -j 6 --bin-dir build/e1e2f-frozen`
(the first two attempts were refused or failed before running anything: box_lane.sh quotes the command word by word, so `-j 6;` and a `bash -c`-style line do not work; arguments must be separate words, and the output directory was made by a separate `run work mkdir -p`).

- Exit status: 0 (EXIT=0). Wall time: 25 s of rejections.py (24.2 s by `time`); box load average 6.07 (`uptime`, taken just after).
- Counts per directory:
  - tests/scalar/negative (rejected): 1030 runs, 1070 lines
  - tests/memory/negative (rejected): 1353 runs, 2688 lines
  - tests/vlibc/negative (rejected): 76 runs, 79 lines
  - tests/annotations/negative (rejected): 0 runs, 0 lines
  - tests/annotations (frontend-error): 261 runs, 277 lines
  - total: 2720 runs, 4114 lines
- MISMATCH lines: none (0). Only `note:` lines (macos-only tests not run here; two front-end warning tests with no expected error).
- Out-file: build/m4.5e1e2f/s0/rejected-base.txt in the worktree (copied from the lane by scp; 4114 lines, equal to the count the tool wrote). Full output: build/m4.5e1e2f/s0/r3-run.log.
- Lane `work`: `git status --short` empty (checked after the run). The lane held the base tree, so my six lint_two_types_* files were not in it and are not in this record.
- No other run made. Six lint_two_types_* files NOT run, waiting for "joined build ready". Question 423's re-pointing: not mine, per your message.
