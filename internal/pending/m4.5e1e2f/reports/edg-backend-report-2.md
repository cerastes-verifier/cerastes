# edg-backend report 2: Task 2 (question 429): the re-pointed rejection texts of encode.cpp

Step A table: build/m4.5e1e2f/repoint-table.md (accepted by the orchestrator with three changes; its final counts are at the end of that file).
Step B: **refs/tmp/e1e2f-edg01 = 5b10ba899c**, parent 8ae0d0f2, ONLY src/backend/encode.cpp differs (`git diff --stat`: 1 file, 49 insertions, 49 deletions; 47 hunks).
Made with a temporary index (git read-tree base; hash-object of build/m4.5e1e2f/encode.edg01.cpp; update-index; write-tree; commit-tree). The worktree's own encode.cpp was not touched.
The edit: build/m4.5e1e2f/apply_repoint.py (never to be run again; its output is in the ref) swaps the token on exactly the lines the checked table names:
**48 lines to M8 and 1 line (15690) to M4.5e4**; each of the 49 base lines held the token exactly once and none is a comment.

## Proof 1 and 2 (build/m4.5e1e2f/prove_repoint.py, run on the ref alone; read the two blobs with `git show`)
- 49 changed lines; for each, the new line with the new token swapped back to `M4.5e2` equals the base line, and the token sat inside a string literal (an odd number of unescaped
  quotes before it; not a `//` line): "changed lines 49 all token-only in a literal: True".
- `M4.5e2` remains on exactly 49 lines of the ref: the 23 stays (178, 180, 182, 5758, 8136, 10009, 10032, 10043, 12610, 12936, 13535, 13605, 13738, 13950, 15292, 17005, 18782, 20821,
  20848, 20871, 21116, 21204, 29269), the 7 two-homes (2303, 8232, 8234, 13792, 13807, 14551, 14552), the 6 no-row (1569, 1728, 2433, 4987, 14023, 14567) and the 13 comments
  (4973, 8048, 10341, 12911, 13055, 14523, 14650, 14686, 15008, 15102, 16416, 16889, 18897): "remaining 49 expected 49 equal: True".
- The pinned clang-format (23.1.3) over the new encode.cpp is unchanged ("FORMAT-OK": the file is identical to its own formatted output).
- Built in lane edg: ship of refs/tmp/e1e2f-edg01 (HEAD 5b10ba899c, `git status --short` empty before and after), `scripts/box_lane.sh build edg` rc 0, 14 s; build/cerastes is 24 bytes smaller than the base's. No test run, as asked.
- Not run (they come later on the tree composed on top of Commit 1, conditions 3 to 5): vprdiff against the baseline retaken at Commit 1, `rejections.py --base` against R3's record, the VIR self-test comparison.

## Notes
- Lines 29302 and 29351 now read ": M8; decision 0064 ..."; 14845 reads "(M8 lifts it; ...)"; 15690 now says "M4.5e4, decision 0064 item 13, question 397".
- Adjacent lines of one statement got their own homes: 12868 and 12869 are both M8; 15690 is M4.5e4 and 15691 is M8 (question 397 against question 384), as the table says.
