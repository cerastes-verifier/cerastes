edg-backend-3, S19 session 1: proof of Commit 1 (snapshot a1 = 359f3d1f7a9e). S = .../worktrees/s19/build/s19/s1, T = $S/tools.

**The whole-tree proof stands. The capped run through Silicon is started and not finished.** I changed nothing in src/, tests/ or scripts/. No counsel call.

Proof (proof.sh a1 $S/a1-wt a1 8: all steps rc=0, ALL; refusal runs at 2 jobs):
- (a) regeneration with maps, unname.py against $S/base/vpr: 19,893 programs: identical 15,106, restored byte for byte 4,787, failed 0; none only in one tree. Log $S/a1/unname.log.
  Counts (c4-classify.py on base and a1): items 1: 4,075; 2: 354; 3: 1,513; 4: 48; 5: 98; unexplained 0: il-analyst-C3's, mark for mark. The files with item 3 or 4 are exactly c4-capped.txt (1,561 .vpr).
- (b) self-test files: identical 5,237, restored 979, failed 0, only new 14, only base 0 ($S/a1/unname-st.log); self-test 6,230 cases, 2,012 rejections, 0 problems.
- (c) refusals (cmprefusals.py base a1): 7,516 against 7,516 runs, record changed 0 (rejections.txt byte-identical), raw texts differ 0, mismatches with headers 0. Part A flips nothing.
- (d) between.py on a1/vpr and a1/st: 26,123 files, 19,652 names, 0 problems.
- The lane binary a1 is built from lane-a1.patch, whose +/- lines equal the snapshot's src/include/cmake/scripts diff against the lane's commit (src only).

Capped run: 793 programs (c4-capped-programs.txt), each file through run_tests.py on a1 with every mode of its header.
- Sample eb3-sample, 20 at random: 20 of 20 exit 0 (23 s a file on the loaded box).
- Full eb3-full (the other 773, the 14 long tests spread over the start), detached in the lane since 04:53Z: at 05:28Z 119 done, all exit 0, 0 not measured; 5 of 14 long done (the longest 260 s a file; 7.4 GB at most).
- Forecast at 2 jobs: done 08:15Z to 09:15Z. At 4 jobs from 05:30Z: about 07:00Z to 07:30Z.

Commands (lane_run.sh wait takes up to 4 min and may pass a Bash call's own 3 min):
    $T/lane_run.sh wait eb3-full      # progress; it is finished when it says "done:" (lane file s19-jobs/eb3-full/done)
    $T/lane_run.sh fetch eb3-full     # table and logs into $S/lane-runs/eb3-full
    $T/c4_jobs.sh eb3-full 4          # widen (now 2); running commands are not stopped; 0 holds new starts
  The row's slots are shared (flock), so with everyone at -j 4 or less the row never exceeds 4 jobs. My runner (T/lane_runner_c4.py) takes slots from the top; more than 4 only 21:00-05:00Z.
  A file's tools may run for up to 7,500 s and 12 GB, then "not measured". Each command removes its own .vpr.

Owed after it ends (not run):
    $T/lane_run.sh fetch eb3-full && python3 $T/c4_report.py eb3-full      # counts, failures, 20 slowest; writes $S/c4-base-files.txt
    python3 $T/c4_cmds.py $S/c4-base-files.txt base > $S/c4-base.cmds && $T/c4_start.sh eb3-base $S/c4-base.cmds 2
    $T/lane_run.sh wait eb3-base && python3 $T/c4_report.py eb3-full eb3-base   # step 3: the 20 slowest beside the base; over twice and over 60 s
  Any line other than "exit 0" is a stop or a "not measured": the base run covers those files too.
