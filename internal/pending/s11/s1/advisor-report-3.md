# Advisor report 3 (S11 session 1): the checkpoint before the close

**Proceed after the changes** (findings 1 to 5, and the check green at `b9c66632`). 5 questions settled, none the
owner's (763 stays his, in handoff §8). Nothing found that lets a wrong program verify.
W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11, S = W/build/s11/s1, T = W/tests/memory/negative,
U = W/internal/pending/s11/unit-switch.md, R = W/internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md.

## Findings

1. **Blocking (text). U's "where" column is wrong.** "A = an error after the loop" is false for 8 of its 9 rows: the
   lost `lifetime` row is inside the loop's body, on the line that reads the owner right after `free(X->data)`
   (lost line / `while` line: `owning_field_loop_owner_replaced_alias_false_alarm.c` 32/28, `..._in_expr_no_invariant.c`
   37/33, `..._no_invariant.c` 32/28, `owning_global_call_dangling_closure.c` 42/38, `owning_global_loop_replace_
   call_type` 39/35, `_expr` 39/35, `_name` 33/29, `_ptrptr` 34/30). Only `owning_field_loop_owner_renewed_consumed.c`
   43 is after its loop (37 to 40). So 14 of the 15 programs differ at a row inside a loop, not 6, and the eight are
   one shape: the read of the owner after a failed `free` of its `int *` member (an `int` block, array-allocated once
   the function is appended: probably item 17's per-type `free` rows, in a loop). Correct U, its legend, R's sentence.
2. **Blocking (text, or two runs). R's "As built" states "follow-on errors" as fact; U marks it [I], "not reduced".**
   Write "inferred", or reproduce it for the eight: `owning_global_loop_replace_name_false_alarm.c` without the
   function and without its lines 30 to 32; if L33's `lifetime` goes, it follows from the `free`'s failed rows. Two
   runs here, inside Part U's triage ("reduced by the test-mutator"). What can be written as fact: every lost error
   is at a row where the C program has no defect (12 programs are correct C by their Pins; in the two with a defect,
   `call_dangling_closure` 42 and `renewed_consumed` 43 are not the defect: read), and the other 389 must-fail
   programs keep their exact lists. "The claim stands for verdicts" becomes "no verdict of the 680 changed, on Commit
   1's lowering" (the base comparison ran in c23 only).
3. **Blocking (the plan's close list).** `internal/notes/m4.8.md` owes Part U's line (plan §1 "Not built", §3, question
   755): the 15, the shape of finding 1, that twelve pins' error lists depend on an unrelated allocation, "not
   reduced", pointers to U and to `m8.md`'s bullet. The `m8.md` bullet may stay.
4. **Blocking. `S/close/status-s1.md`, Deviations, lacks:** Part U's expectation ("every program keeps its `expect:`
   lines") failed for 15 and none was reduced; its function returns early after each `malloc`; Commit R2 had no
   advisor read (report 2, finding 8); Commit 2m (`75d5b691`, 05:43Z) landed after the check began, which does not
   cover its four tests; the lane: 33 mutants not run, G24 to G29 reasoned without a run, "the row cannot fail"
   accepted without the advisor; four new tests reshaped around older lint limits. Also: residual 3 "for the shapes
   tried, one not run"; the sweep "on Commit 1, before Commit 2"; T-C's row 3 (`heap_array_loop_share_given_
   false_alarm.c`) named for the owner (plan, T-C: "the owner told at the close").
5. **Blocking.** `plan.md:198` `@@TIP@@` and the handoff's `@@CHECKLINE@@` name the checked commit `b9c66632`, then
   "Commit 2m (four tests, run alone) after it"; never the branch tip.
6. **Should fix, R "As built", 19b.** "each exemption term ... the lint now requires that": Audit B read the token
   term (`S/auditor-report-B.md:34`); the lint binds the `kt_` terms only, the `offset_of == 0` terms are unbound
   (Audit LB F1; `m4.8.md:386`). Write "the token term" and "of the token places' terms".
7. **Should fix.** `m8.md`: the removed bullet's last clause ("`heap_arr_range_hit` for a whole place has no case of
   its own", audit H1 note 10) is in no S11 report, plan or record: carry it in the new residual-3 bullet.
   `m4.8.md:360` (the crash): add that T-C's shape is to be tried once it is fixed.
8. **Should fix, `internal/questions.md`.** "each says whether it is fail closed" is not true of 759, 761, 764 to
   767, 770: "no soundness content unless it says so". "By the orchestrator" lacks the four reshaped tests, Audit
   LB's F1 sent to `m4.8.md` by analogy with 769, "the row cannot fail", the early returns. Add this call's rulings.
9. **Should fix, `internal/notes/done.md:81`.** "done", then the old limit in the present tense and the path F1
   moved. Say what was built (the planning's shortened scope sentence), as the rows above it do.
10. **Should fix.** The 33 mutants of `two_nulls_dropped.c`: first without Silicon, their row shapes against the 29
   triaged groups (`S/test-mutator-c/groups.py`); run only a shape that is new. Else "Not done", home M4.8's mutation
   run (`plan.md:224`).
11. **Notes.** (a) Handoff line 11: "exactly these programs" means the older ones; the new tests and F1's move come
   too. (b) Part U ran on Commit 1 by the plan; 19b in a switched unit is unswept. Optional, a listed deviation: the
   680 again on `b9c66632`'s binary after the check, in the limited container (about 45 minutes). (c)
   `scripts/test_run_tests.py` once on the tip if a pin counts files. (d) The lint's two other suites: the check
   runs them on Commit 2's text; nothing more owed.

## Questions

1. **No soundness content shown; the mechanism is inferred. Settled: not fixed in S11; "As built" corrects the claim;
   the acceptance is met** (0 must-fail programs verified). *Why:* none is a T-A site (14 the same on `6e27aaf7`; the
   lost errors are false ones; the new one is the case 19a's last sentences name, fail closed, R:1066-1068); no stop
   rule of §8 applies (no `expect:` line of the tree changes; Part U is not a §2 table). *Alternative:* a fix means
   new design outside T-A. *Agrees:* in substance yes; the wording no (findings 1 to 3: 14 not 6, "follow-on"
   inferred, `m4.8.md` as well as `m8.md`).
2. **No soundness content. Settled: yes, the row closes with session 1** once the check is green and findings 1 to 5
   are in. *Why:* §8's acceptance, item by item; T-C's row 1 asks for "the argument and the shapes", which R and
   `tc-report.md` give with the shape not run; 763 is new, fail closed, pinned, on the page and in §8.
   *Alternative:* a second session for nothing the plan lists. *Agrees:* yes.
3. **Fails closed. Settled (wording): fair, not complete.** Missing: (i) a structure *parameter* under `o == NULL ||
   owns(*o)` fails the same way, probably for this cause (`S/auditor-report-A.md:111`, inferred), and there "declare
   `p` after `x`" is not available; (ii) the consequences of (b) (question 499) and (c) (the page's idiom keeps
   failing until M8), and (a)'s size; (iii) "9 where an outcome could change"; the hand edit's vacuity twin was not
   run (`S/il-analyst-b-report-1.md:90`). Cut for room: handoff 9-10 "(its header lines ... beside it)", 65-66
   "M4.6 session 10 and M4.7 merge ...", and in the question "(95 with heap calls)". *Agrees:* yes, with these.
4. **No soundness content; other people's work. Settled: more is owed, before the close.** (i) Now, read-only on
   the box: what the kernel killed at about 03:30Z (`journalctl -k` or `dmesg -T` for "Out of memory"/"Killed
   process"; `docker events --since ... --until ... --filter event=oom --filter event=die`). "Not known" can be
   known. Touch nothing of others'. (ii) Tell the owner now, in text, on its own: the cause (48 jobs of the function
   before its early returns, no limit), what was killed, the remedy; with a push if another user's process died.
   Only he can tell the box's users, and M4.6 session 10 and M4.7 run under the same rule with no limit
   (`internal/handoff.md:152`, "as many jobs as memory allows"). (iii) That §4 bullet gains the clause (`docker run
   --init --memory <n>g` for every batch), inside an existing line: `process.md` is not read at a session's start.
   *Alternative:* at the close only: three hours in which it can recur. *Agrees:* partly.
5. Findings 4 to 11.

## Checked
Read: plan §1, §3, §5 to §8, T-C; the state log's tail; U; the working-tree diffs of R, handoff, questions, `m8.md`,
`process.md`, `done.md`, `plan.md`; `m4.8.md` "From S11"; the status draft; `tc-report.md`; `test-mutator-c-report-
1.md`; the eleven test programs of findings 1 and 2. Confirmed: `cb9497fd` (swept) differs from `053f1695` in the
lint only; `ae534ff6..b9c66632` adds 64 test files, moves F1, changes no `expect:` line of an older file; no
attribution line in the five commits; the lists hold 38, 52, 30, 15; handoff 250 lines, `plan.md` 42.6 KB.
Unverified, from the brief and reports: the sweep's counts and maps, the audits' runs, the lane's results.

## Needs
The check's result; the box's kernel log (question 4); finding 2's two runs, if taken; finding 10's grouping.
