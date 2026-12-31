# test-mutator-M2 report 1 (2026-12-31 08:06 UTC)

## Verdict
A and B are both running. No result is in yet and NO survivor has been read, so nothing can be said about a wrong program verified.
DECISION FOR YOU, now: our mutation run's phase 2 will not end in 40 min but about 09:45 UTC (when you expect the full check). The last test,
own_walk_tree_search_two_down.c, has ~390 of 829 mutants left at ~4 a minute (16 runs per test). Until it ends, mutate.py has 8 jobs and gets
almost nowhere. Recommendation: stop it now (phase 2 covers nothing and is in no table); finished tests are kept, the 1-3 unfinished ones are lost
and run again on `docker start`. One command; watch.sh then sets mutate's jobs to 48 within 30 s:
    ssh matt@clang4.cpp.al docker stop -t 30 cerastes-m4.8-mut
Not done by me: the briefing says to stop it when phase 2 reads 66873/66873.

## A: mutate.py, doc examples (335 tests) + mask positives
Runs now at 8 jobs: 1,031 of ~25,600; 215 killed, 90 stillborn, 92 survived (unread); no original failed to verify.
Estimate: about 1.5 h at 48 jobs (1.2-2 h, from 8-12 s a run), 7-10 h at 8. Before the full check: docker stop -t 30 cerastes-m4.8-mutate; after: docker start (resumes).
Read: ssh matt@clang4.cpp.al cat cerastes-lanes/m4.8-mutate/progress.txt     (ends "DONE (...)"; then .../m4.8-mutate/report.txt)
Report of a stopped, unfinished run (on clang4, M=$HOME/cerastes-lanes/m4.8-mutate):
    docker run --rm --init -v $M/snap:/work/cerastes:ro -v $M:/work/mutate cerastes-e1d:26.04 sh -c 'cd /work/mutate && python3 mutate_run.py --report > report.txt'

## B: the rows' new must-fail tests (Viper mutants), here, detached, memrun 24G, 6 runs
S/tmM/p2chain.sh: S19 (20 tests, 575) -> 7 tests of 7a2b4151c1 (103 mutants, under your 300) -> S21's three long (124).
At 08:05: 12 of S19's tests done; no memory kill or time-out line in the log. S19 ends ~08:15, the seven ~08:25, the long three ~11:30 (estimate).
End: `tail -3 S/tmM/p2.log` shows "== end". Read: cat S/tmM/p2/out/owed.md S/tmM/p2j/out/owed.md (p2/out/owed.md has S19+S21, p2j the seven).
Stop: S/tools/stopours.sh --match "s3/tmM/p2chain.sh" (-n first); results already written are kept.

## Left running (mine), and owed
- clang4: container cerastes-m4.8-mutate; watch.sh (a host shell, nohup; ends by itself after the switch or 6 h, or `touch .../m4.8-mutate/watch-stop`).
- here: the p2chain.
- Owed after the mut run stops: its phase 2 results to S/tmM/phase2/ :
  mkdir -p S/tmM/phase2 && scp -q matt@clang4.cpp.al:'cerastes-lanes/m4.8-mut/out/*.strong.jsonl' S/tmM/phase2/
- Owed at the end: A's report.txt and B's owed.md into W/internal/pending/m4.8/s3/mutate/ (README, runners and lists are there, untracked).
- Cleanup: container cerastes-m4.8-mutate and ~/cerastes-lanes/m4.8-mutate (6.9 GB; out/ is root-owned: chown from a container first).

## Differences from the briefing
- The container mounts my own copy of the built check lane (m4.8-mutate/snap), not the lane itself, so the full check's rebuild cannot touch the run.
- A and B are the code before Commit T (9cd08cf44e landed while I worked): A built at 651d033aa9, B on S/frozen/side-join1 (442d031b66).
  The seven tests of 7a2b4151c1 run from W's tree with that binary.
- check lane ~/cerastes-lanes/m4.8-check: now at 651d033aa9, rebuilt there, clean, container idle.
- tools: S/tmM/part2.py got P2_OUT (a second results folder). counsel: no call. No src/ or tests/ change.
