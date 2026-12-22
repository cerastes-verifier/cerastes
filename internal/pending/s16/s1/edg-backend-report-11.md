# edg-backend report 11 (S16 session 1; agent edg-backend-4): the assembled proof for Commit 3 (lanes A, B, C)

Outcome: all five steps pass; the lint over the joined tree is not run (waiting for lint-owner-4). No Silicon run.
S = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s16/build/s16/s1, D = S/edg-backend-4/abc1. Binary
S/frozen/abc1 (SHA256SUMS OK), tree S/lane-c (a51f466b plus scripts/check.sh). All [R].

1. Regeneration: 12996 of 12996. S/edg-backend-4/assemble3.py over .vpr and .map (25992): 25888 equal report 10's
   assembled output, 104 (lane C's 26 new tests) equal c2's edg-backend-4/c/new-vpr; 0 differ, 0 missing. The two
   loop_abort test bodies were corrected at 20:13Z, before c2's regeneration (report 9); all 26 test hashes unchanged.
2. Self-test 4890 lowering + 1418 rejection cases, 0 problems; 9780 files: 9734 report 10's, 46 (23 s16c cases) c2's.
3. rejections.py --base: 6873 lines, identical; rejtexts.py: 4731 runs, 0 differ after the two worktree paths.
4. lane-c/scripts/check.sh VIR_CASES_MIN 4867 -> 4890 (that line, shellcheck ok, uncommitted); headers 11087 of 11087;
   format.sh --check 144 files conform; build_docs.sh 0; check_doc_examples.py --html 31 files, 578 blocks, 0 problems.
5. `git diff s16-a -- src` in lane-c has the same +/- lines (664) as `git diff ad19cb0e 3dedd2fc -- src`, lane C's
   audited snapshot. Note: refs/tmp/s16-s1-c1 now names Commit 1's snapshot (8b869166), not lane C's; use 3dedd2fc.

Box (21:55Z): load 300 286 201; m4.7-s3-check up 3 h (m4.6-s11-check gone); 6 containers; free -g: 251 total, 204
available. edg.slot held for the regeneration only. No process of mine is running.
