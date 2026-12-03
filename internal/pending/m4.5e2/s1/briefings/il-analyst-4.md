Your role is il-analyst, instance 4. You continue from build/m4.5e2/il-analyst-state.md (instances 1 to 3: read it
first, then build/m4.5e2/il-analyst-report-1.md (S51), il-analyst-3-report-1.md and -2.md). Yours: src/vir/** and
src/viper/** (lower.cpp, check.cpp, vir.*, lowered.*, emit.cpp, selftest.cpp, selftest_cases40.inc and 41.inc).
Never yours: src/backend, tests/ (but the spike fixtures), scripts/. You are the only holder of your files. Your lane
is ~/cerastes-e1e2/il (4 jobs outside 21:00-05:00 UTC, 32 inside: `scripts/box_lane.sh quota`). Keep
build/m4.5e2/il-analyst-state.md current (append an "instance 4" section). Reports:
build/m4.5e2/il-analyst-4-report-<n>.md.

The state of the lowering: Part A is frozen at refs/tmp/e2-il14 (committed soon as Commit 2), Flips P is e2-il15,
Part B is e2-il16 (the working tree's src/vir and src/viper equal e2-il16). Audit rounds A2 (Part A's final tree) and B
(Part B) are running; their findings in src/vir or src/viper come to you as tasks, each fixed on the right line (a
Part A fix on e2-il14's line would need A5 and Part B re-applied on top: I will say which line each fix goes on).

Read: the plan's sections 3, 4 and 7's S51 table; record 0065 item 2 (C++'s `null + 0`, question 468).

Task 1, at 21:00 UTC (the box's uncapped window; not before): re-time S51 (b) (question 468). The script is
~/cerastes-e1e2/il/build/m4.5e2/timeb.sh in lane il (il-analyst-3's: 5 interleaved rounds over
build/m4.5e2/fx_b/s51_{b1_loop,b2_writes,b3_walk}_{c,cpp}.vpr, printing ms and loadavg; read it first). Run it
INTERLEAVED (C then C++ then C ...), five rounds, with `uptime` beside each figure, at the window's job count; report
per program the medians of C++ against C and whether every one is within 10% (the record's line: within 10% builds
0028's conditional value for C++ as its own sub-step; otherwise the non-null form stays and the limit is listed). Do
not build anything for it: I decide on your numbers. Report 1, then wait for audit fixes (hand back if none comes).
