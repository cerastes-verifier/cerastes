# test-mutator-g report 1 (M4.7 s5): Part N2's tests are written

**Outcome.** 37 files under /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/part-n2-tests/tests/memory{,/negative}/ (`pred_addr_*.c`; 5 must-verify, 19 verification errors,
13 rejections) and /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/part-n2-tests/INDEX.md. All outcomes are predictions from record 0076 item 17. No Silicon ran; nothing under
$W/tests, src or internal was touched. [R]

**Checks on frozen n1f, no-Silicon hook, both modes** [R] (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/test-mutator-g/p6.txt): no front-end error or warning; each rejection
pin's (tag, line) is among what n1f reports; gcc and clang compile all 37 (positives with -Wall -Wextra -Werror);
`--check-headers` on an overlay: 12096 of 12096 ok (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s5/test-mutator-g/ov). [R]

**Needs you (one).** Part N1's pre-registered pin `part-n-tests/.../negative/pred_place_reject_addr_of_local.c`
(`keep(&head)`, rejected L41) is item 17's own form, so N2 lifts it. It is not in $W/tests. Recommendation: do not
land it as it is; land it with N1 only if N2 is a later commit, and drop it in N2's commit (the reason: the form is
item 17's). Predicted under N2: `error leak @ L42`. [I]

**Less sure** (INDEX.md): error counts at call lines with several rows; which line refuses a local with a
disqualifying use; `reject_loop` at the invariant; the unfolding pin holds without item 17 too.

**Not done:** the runs (2 Silicon runs, when you name the checkout), corrections, and the mutation lane for new row
kinds (expected none).

Processes: none left.
