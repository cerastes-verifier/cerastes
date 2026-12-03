# il-analyst-4, report 1: S51 (b) re-timing (question 468)
"ran" = ran on lane il (box.env's capped quota: 4 jobs; one single-file run at a time); times are the box's wall clock via `date +%s%N` around `python3 scripts/run_tests.py <file.vpr>` (JVM start, Silicon, Z3 included).
Window: ran 21:00:47 to 21:04:49 UTC (the Mac's `date -u`; the box `date -u` agrees). Quota table in force: `capped` (I did not run `quota window`: it rewrites the shared box.env of every lane, and a single-file run uses one runner whichever table is in force). First attempt at 21:00 failed at once (my `run il 'bash ...'` passed the command as one word: "No such file or directory", 0 programs run); the run below is the second, started about 21:01.
Script: build/m4.5e2/il4/timeb4.sh (copy in lane il build/m4.5e2/timeb4.sh): 5 rounds; per round, per program (b1_loop, b2_writes, b3_walk), the C file then the C++ file; `uptime` and /proc/loadavg after each. Raw output: build/m4.5e2/il4/timeb4.out. Every run: rc=0 (all six programs verify).

## Figures (ms; box load average (1 min) at each figure in brackets)
| program | C rounds 1..5 | C++ rounds 1..5 |
|---|---|---|
| b1_loop | 7707 (29.8), 9859 (36.7), 9455 (26.5), 10445 (26.5), 8912 (34.5) | 10403 (33.6), 10710 (35.5), 10652 (25.0), 10948 (27.4), 8630 (35.0) |
| b2_writes | 7447 (38.7), 8183 (34.9), 8490 (24.0), 8062 (28.2), 6852 (35.3) | 8420 (44.2), 8761 (32.1), 8948 (25.4), 8675 (30.0), 6479 (35.7) |
| b3_walk | 7417 (45.2), 7315 (29.9), 7705 (25.2), 7161 (31.3), 6642 (36.0) | 8022 (41.0), 7149 (28.7), 7890 (25.5), 5872 (31.9), 6397 (35.9) |

## Medians, C++ against C
| program | median C | median C++ | ratio | pairwise ratios (C++/C, rounds 1..5) |
|---|---|---|---|---|
| b1_loop | 9455 | 10652 | **1.127** | 1.35, 1.09, 1.13, 1.05, 0.97 |
| b2_writes | 8062 | 8675 | 1.076 | 1.13, 1.07, 1.05, 1.08, 0.95 |
| b3_walk | 7315 | 7149 | 0.977 | 1.08, 0.98, 1.02, 0.82, 0.96 |

## Verdict by the record's line (within 10% on every program builds the conditional value for C++ as a sub-step)
**Not met: b1_loop's median is 12.7% above C** (b2_writes 7.6%, b3_walk -2.3% are within). Read literally, the record's line sends this to its other branch: the non-null form stays in both modes and the limit is listed (question 458). Caveats, so that you can weigh it: (1) the load was 24 to 45 for the whole run, not an idle box (the load rose from 10 to 30 within the first minute of the window; other lanes and tenants were running, and mine is one JVM of about 4 cores); (2) round-to-round spread inside one language is up to 28% (b1_loop C: 7707 to 10445), larger than the effect; (3) the later rounds (4 and 5) show the difference shrinking to 5% and then -3% on b1_loop, rounds 1 to 3 show 35%, 9%, 13%; the two last C++ figures are the two fastest of the whole b1_loop column, while the load was highest then; (4) the wall time includes about 4 to 5 s of fixed start-up not related to the program. The data does not show the conditional value to be free, and it does not show a cost above the noise on two of three programs. It is your decision, as you said; I built nothing.
