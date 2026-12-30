# edg-backend-6, report 1 (S19 session 2): proof of Commit 2 on frozen b3, table T-C, encoding page

## Outcome
**The proof of Commit 2 passes.** T-C is written (/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/table-t-c.md) and Part B's half of S19 stands at the end of internal/encoding.md (12 lines added, uncommitted).
Frozen /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/frozen/b3 (hashes as in SHA256SUMS), run from the detached worktree /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/b3-wt (tracked files equal refs/tmp/s19-s2-b3), no Silicon, 8 jobs, into /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/eb6.

**1. Regeneration.** 20,085 programs, 0 missing. Bytes compared directly, maps included (cmp.log): 39,754 files equal s1/a2, 176 equal s1/c1new, **20 differ = the five programs**
(heldgroup_lend_two_cells_lit{,_wrong}, fnptr_str_static_init{,_wrong}, fnptr_str_global_vacuity); 8 gone (the two tests renamed by 2236); 220 new, of 55 programs that a460cb493d does not have.
The difference: the calls' amounts are now named (amt__), in steps (mn__) and capped with amt_j, where a2 or the base wrote them out (five-diff.txt).
tools/unname.py gives all 10 .vpr and their maps back to s1/base byte for byte (10 restored, 0 failed). Against s1/a2 it restores the 4 heldgroup ones only: a2 had already named amounts elsewhere in the fnptr_str files.

**2. Self-test.** 6,276 lowering cases, 2,038 rejection cases, 0 problems (a2: 6,239 and 2,012). Files against s1/a2/st: 74 new (37 cases: fqp_*, lend_literal_two_places{,_twice}), 0 gone, 0 changed.
Rejection cases gone: fql_rej_check_under_or, fql_rej_check_in_cond_arm, fql_rej_invariant_under_or, fql_rej_in_do_once, fqa_rej_do_once_invariant (2222, 2227); 31 added.

**3. Refusals** (cmprefusals.log, texts.log). Tags and lines: 7,504 runs in both, **0 changed**; only a2: 12 runs = the plan's six flips; only b3: 48 runs = 24 new tests.
Raw texts: 91 runs differ: 11 only in line numbers of include/cerastes.h (3 lines longer); **80 runs (40 tests) have a reworded message, 16 pairs** (all in texts.log, OLD and NEW in full):
- "M4.8" to "M8" only: decreases of a function and of a loop, nested quantifier (3 tests);
- the position message gains "a negated quantifier has no form: claim the negation for one element ..." and M8 (30 tests);
- another message than before: forall_not_reject_left_operand.c, forall_not_reject_neg_left_chain.c (was the left-of-`||` text, now the position text); forall_not_reject_check_or.c, forall_not_reject_invariant_or.c (was "not a top-level `&&` conjunct", now the position text);
  forall_not_reject_left_has_forall.c (left of `||`, new wording); forall_member_reject_forms.c's do-once case (was "in the invariant of a `do ... while (0)`", now the member-array argument text, same line, another column);
- "... but in no invariant of a `do ... while (0)`" added to the member-array argument texts (forall_member_reject.c, _forms.c) and "not in the invariant of a `do ... while (0)`" to the memory-argument text (forall_argument_reads_reject_forms.c).
Outside the record (rejections.py reads the negative/ directories): tests/run_contracts/forall_decides.cpp has the new left-of-`||` text too (il-analyst-Q5's rejcmp.log), same tag and line.

**Changed after the freeze (test-mutator-7):** tests/memory/negative/{forall_reject_pointer_reads_opened.c, forall_or_right_check_dangling.c, call_lend_range_local_literal_kept.c} in W differ from b3-wt's. src/ and include/ are equal.
The record's "mismatches with the headers: 2" is the old pointer_reads_opened (two set_but_not_used warnings, L45 and L57); W's version, run on b3 in both modes: exit 2, the four errors at L47, 59, 71, 84, no warning. The other two were not run by me.

## Table T-C (run eb5-tc, 46 of 46 done; binaries a2 = Commit 1's code)
- C4 better: i01_owning_both_correct verifies now (285 s, 297 s of 300); four_outputs_no_verdict unchanged.
- C11 same. C13 same.
- C12 mixed: call_struct2_cell_R faster; **two C++20 verdicts of the base are gone** (call_struct3_keep_Wa: base exit 1 in 36 s, now none in 300 s; call_struct2_cell_Wa: base exit 1 at 300 s, now none); call_struct3_keep_Wa C23 gained one (32 s). Both are must-fail programs; no cause looked for.
- C14 same verdicts; j06t about twice as fast.

## Commands
- bash /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tools/proof.sh eb6 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/b3-wt b3 8 (rc 0 at every step, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/eb6/steps.txt; rejection runs 2 jobs through memrun)
- python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/eb6/cmp.py; python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/eb6/texts.py; python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tools/cmprefusals.py a2 eb6 (I changed its path normalization so that a record may be named apart from its frozen binary and checkout)
- python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tools/unname.py /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/eb6/five/new /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/eb6/five/base; python3 /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s2/tools/unname.py --test (ok)

## Open
Nothing of my briefing. Not run: check.sh, run_tests.py. No counsel calls. $S/eb6 (1.4 GB) is kept for the commit.
