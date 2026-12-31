edg-backend-4, S19 session 1: points 1 and 3 on snapshot a2. S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1. I changed nothing in src/, tests/ or scripts/. No counsel call.

**Both points pass. Point 2 (whole-tree proof) not started; I wait for your message.**

Point 1, self-test of a2 through Silicon
- Self-test: 6239 cases, 2012 rejections, 0 problems (S/eb4/st, S/eb4/st.log).
- 480 files have a cap of item 3 or 4 (S/eb4/capped.txt, by c4-classify.py's cap_steps). I ran 494: those, plus the 8 s16c files that differ from a1 and the 23 files new against the base (S/eb4/run.txt).
- Lane job eb4-st-a2 (run_tests.py per shard with --expect-passed, 20 shards, shared slots): 20 of 20 exit 0; 494 PASS, 0 FAIL, 0 SKIP, none "not measured". s16c_alias_if_keep and s16c_pred_after_holder_keep, which failed on a1, pass.
- The rest needs no run: unname.py S/eb4/st against S/base/st: 6216 in both: identical 5,237, restored 979, failed 0; only new 23 (all run), only base 0. Item 5 (4 files) adds a term guarded by equality of two different globals' liveness locations, so no value changes. c4-classify.py prints 536 BAD on the self-test: the first difference in each is the "// expect: ... @ L<n>" header line number, which unname.py maps back.

Point 3, the 31 tests of Part A
- 62 .vpr and 62 .map from /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/tests/memory: a1 = a2 = c5 byte for byte (S/eb4/p3/{a1,a2,c5}; only MANIFEST's run id differs). The base differs in all 62, so the comparison is not vacuous.
- For point 2: a2-wt holds none of these 31 untracked files, so the whole-tree proof will not cover them; this point does.

Seen in passing (edg-backend-3's capped run, not my task, not rerun on a2)
- tests/memory/negative/static_local_ext_block_borrowed_content.c [c23]: on a1 (lane eb3-full, out/735.log) no verdict within 300 s; on the base (eb3-base) 68.5 s. c++20: 36.4 s and 29.3 s. Recorded as "not measured (--timeout)", not an outcome; it wants a run of a2 and base alone before Commit 1 is called free of a slowdown. eb3-base was still running (no done file) when I looked.

Tools
- lane_run.sh run's upload was cut by my own 110 s timeout; no runner had started; I uploaded the same files compressed into the same run directory and started runner.py with lane_run.sh's line.
- lane_runner.py (not lane_runner_c4.py) measures only its own session: under run_tests.py its peak_MB (29) and per-run memory limit do not see Silicon. The container limit still holds.
