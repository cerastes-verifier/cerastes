# test-mutator-8, report 1 (S19 session 2): points 1 and 2 done on b4; point 3 waits for your word

**Outcome: every Part B test that holds a `cerastes_forall` gives its expected lines on b4 in both modes (81 files); no must-fail twin verifies. No STOP.** `--check-headers`: 16716 of 16716, 0 orphan goldens. No commit, no counsel call, nothing of mine running.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = W/build/s19/s2.

## New (9 files under W/tests/memory/)
| file | expected (both modes unless said) |
|---|---|
| forall_pointer_loads_positions.c | verified, native-ok (11 to 13 s) |
| negative/forall_pointer_loads_positions_wrong.c (its twin, one value changed) | error precondition @ L32 (7 to 11 s) |
| negative/forall_reject_pointer_value_ensures_left_of_or.c | unsupported_annotation L47 55 65 72 79 87 95 |
| negative/forall_reject_pointer_value_not_left_of_or.c | L21 28 |
| negative/forall_reject_pointer_argument_invariant.c | L42 56 70 (invariant: right, arm, left), 82 91 100 (check), 111 (selection `q == NULL ? p : a`) |
| negative/forall_reject_pointer_argument_left_of_or.c | L24 31 41 |
| negative/forall_reject_pointer_argument_do_while.c | L30 40 |
| negative/forall_reject_pointer_bool_left_of_or.cpp (c++20) | L27 35 43 |
| negative/forall_reject_do_while_old_predicate.c | old_outside_ensures L17 |
Each refusal line gets the intended text (body use 11 lines, argument 13 lines, checked by the message's words; the last file the `check`'s old text).

## Source corrections before they passed (my own new files; no category changed; lines moved)
- `(&*q != NULL)` is refused first by an older rule in C++ ("taking an address in a contract"), `(q ?: a)[i]` by another in both ("an element of something other than a pointer parameter"): the first form removed, the second now `(q ?: a) != NULL`.
- `bool{q}` is an ill-formed narrowing (a front-end warning): removed.
- `p != NULL` is `bool` in C++ and `int` in C: the argument files declare the parameter `truth_t` per language.
- Unused-variable warnings.

## Runs (workstation, b4 through S/tm7/rtt.py, 2 jobs under memrun, load 10 to 56)
- S/tm8/run_all.log: 81 files of S/tm8/all.txt (every changed or new test or example with a quantifier): 223 passed, 6 failed, all six on the positive (unused variables of its new split form).
- S/tm8/run_pos.log: the positive after the fix, 10 passed, 0 failed (canaries included).
- S/tm8/msgs.txt: the refusal texts. Refusals take 0.1 to 0.3 s; the longest file is forall_call_member_argument_negative.c, 19 s.
- One earlier run was killed by my own 220 s limit (not measured, rerun). In it the first form of the positive (three quantified loop invariants with a count read from memory and a do-once in one method, three checks in another) took 141 s in C23 at load about 50; split into one position per method it takes 11 s. Not investigated; a performance note only.

## Open
- Point 3 (viper_mutate.py on the lane), after the audit. Candidates: the must-fail files of S/tm8/all.txt that are not `rejected`, the call_lend_* twins and do_while_pure_read_dangling.c (they are in tm7/files.txt and were not rerun here: they hold no quantifier).
