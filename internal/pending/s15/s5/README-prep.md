# S15 session 5 joint full check: prepared, nothing started (edg-backend-c, 2026-12-28 19:30Z). $D=$S/check
Scripts: box.sh, local.sh, runner.sh, pop.sh, wait.sh, report.sh, stamp.py, table.py (commit is an argument; shellcheck clean). ONE queue, in the clang4 lane: static, long (box), tests parts to whichever lane is free. [R]
Timed with stand-in 76ce1aea34: `box.sh prep` 198 s; `boot 24 160g` 3 min 50 s (19:21:53-19:25:43Z, exit 0); `smoke` 14 s, 10 passed. Library table in env.sh (libc++, libstdc++, -15, -16). [R]
Local: only `local.sh plan` (copies ~545 MB); its prep and build times are NOT MEASURED. runner/pop dry-run with a stub check.sh passed (stops at red, 24-job cap, long only for `long`). [R]
STANDING NOW: lane ~/cerastes-s15 (7.4 GB), container s15-check UP and idle (sleep only, --init, 160g), local ref refs/tmp/s15-s5-check, copies of the runner scripts in ~/cerastes-s15. No check part started, no local checkout. [R]
Run, in this order (C = the joined commit; all from $D):
1 `box.sh update C`  2 `box.sh boot 24 160g` (empties build/; wait for exit 0 in `box.sh status`)  3 `local.sh prep C`; `local.sh boot` (wait in `local.sh status`)
4 `box.sh queue 24 static long tests-7-of-7 tests-6-of-7 tests-5-of-7 tests-4-of-7 tests-3-of-7 tests-2-of-7 tests-1-of-7`  5 `local.sh queue 12 34`  6 `wait.sh`
7 after 21:00Z, load and memory allowing: `box.sh jobs 32` (next parts; runner keeps long at 24, and everything at 24 from 05:00 to 21:00Z)  8 `box.sh fetch`; `python3 table.py <logs>`; `box.sh clean`; `local.sh clean`
`libcxx`: not queued; the stand-in's check.sh does not call it (box.sh refuses it unless the commit's does). [R]
WARNING: while local parts run, NO `tools/memrun` in this session (it resets cerastes-s15.slice to 24 GB under the check), and no other verifier runs of ours (the check takes 10 to 14 of the 20). [R]
EDG 9613577df0 is on cerastes-verifier/cerastes (the local clone's tracking ref). vlibc 8034236 is not on origin/main: box.sh sends a bundle; local.sh fetches ~/Documents/cerastes/vlibc. [R]
clang4 load (1 min, of 172 threads): 19:14Z 58, 19:16Z 37, 19:21Z 103, 19:24Z 110 (incl. our boot), 19:28Z 62, 19:29Z 50; 234-202 GB available; other work: cxxlib-s2 (~47 CPUs) and 27 drone CI containers. [R]
The look "in an hour" (about 20:15Z) is NOT DONE: `box.sh look` gives it in seconds. [R]
