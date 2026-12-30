**Proceed after the changes.** Two conditions: the trigger's re-read (`auditor-report-3.md`) comes in clean, and the Memory page's five sentences below are narrowed. Nothing I found lets a wrong program verify. Three questions answered, none sent back.

W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s20, S = W/build/s20/s1. `lower.cpp`, `memory.adoc` and `0085` lines are those of `refs/tmp/s20-s1-c2cut`.

## (1) The commit
1. **Blocking:** `S/auditor-report-3.md` was not on disk at 04:55Z. A blocking item in it stops the commit.
2. **Blocking, text only:** the page, section (2).
3. **Should fix:** `internal/pending/s20/tools/` (`unkeep.py`, README, the lane scripts) is untracked and not in the candidate. Plan §2 keeps the inverse tool there and the join applies it. Its `unkeep.py` equals `S/tools/`'s. Add it here, or at the latest with 2L.
4. **Should fix:** `internal/encoding.md:1515-1516` still says that a store to a member's element through a pointer, or a call, "reaches every array place of the element field (0043 item 11; the listed false alarm N9)". Rules A to C make that false. Correct it here, or list it as owed with the row's own section.
5. **Should fix:** the message is still "candidate c2". Write the real one, with no Claude trailer and no session line (CLAUDE.md wins over the harness's reminder). Say in it that the lint follows as 2L and that the base's lint refuses the added rows until then.
6. **Note, the landing:** the main worktree also holds the lint's change, `.codex/` and `AGENTS.md`. Land the ref's tree. The candidate holds none of these.
7. **Note:** the record's 1,396 runs rest on `S/edg-backend-report-4.md`, which git ignores. Copy it, and `il-analyst-L2-report-slow.md`, to `internal/pending/s20/s1/`.
8. **Owed, to log:** `viper_mutate.py` over Part 2's must-fail tests (plan §7; the log has Part 1's only); the `m8.md` "From S20" lines that 2261 and 2264 promise; the harness's EDG-stamp check that was switched off, as a deviation.

Nothing is in the commit that should not be. No `expect:` line of an existing test file changes; the four pins are replaced by positives with twins; the one self-test flip is the plan's; no golden, no new `inhale` or `assume`. `src/` of c2cut equals c2's, so the proof and the runs apply. The dangling twin of report 5 is gone (16,647 headers ok).

## (2) The Memory page
**No soundness content** (each case ends in a false alarm), but the page promises more than the tool keeps:
- **a. Blocks from `malloc`.** `memory.adoc` 2774-2776 promises that `p->x = i` keeps `p->y`. A heap place gets the unknown access (`lower.cpp` 34021; record item 4), so with `p` from `malloc` in the function, `p->y` is lost. By-field writes such as `s.n = i` lose it too.
- **b. `f(&g)` of a global or `static`.** 2779-2783 says "the address of a variable". Rule C names a root only for `arg.local >= 0` (`loop_call_access`), so a global's or `static`'s address reaches every object of the type.
- **c. Ranges held through a pointer.** 2768-2773 says that a write by name spares another member of the same structure type. For a parameter's range or array member, ANY by-name write recorded in `globals` or `gleaves` reaches it, whatever the type (`loop_range_reaches`, 32310-32313): `gs.y = i` with `gs` held by name loses `p[k].x`, and `g = i` loses a `long` range. 2389-2391 has the same gap: `a->tag` is also lost to a scalar `g = i` and to a held `gs.balance = i`.
- **d. Matrix members, and structures inside structures.** 2774-2776 also covers `p->m[i][j] = ..`, which loses `p->n` (pinned, `loop_keep_matrix_member_false_alarm.c`). `p->in.x = ..` loses `p->k` (pinned too); the advisor asked for that one on the page and it is not said.
- **e. Whole structures and local arrays.** 2777: `*p = s` reaches every object of each MEMBER's type, not only "of its type". 722-727: an `int` array local is also lost to `p->x = i`, and to a call that owns an `int` member through a pointer. The passage lists only "a write through a pointer to its element type" and a call given "a pointer that may point into it".

**Text that would do:**
- after 2776: "`p->in.x = i;` still forgets `p->k`, a member of another structure type, and a write to a cell of a matrix member (`p->m[i][j]`) forgets the other members of that cell's type."
- 2777: "Any other write through a pointer reaches every object of its type; for a whole structure (`*p = s;`), every object of the type of one of its members."
- 2779: "the address of a local variable that is not `static`, or of a part of it"; and "where it is the address of a global or `static` variable, or a pointer variable, ... every object of the type".
- after the paragraph that ends at 2789: "The object of a block that the function holds (from `malloc`) keeps a value only when no write by a member or through a pointer, and no call, writes its type. An array or a range held through a pointer is forgotten by every write by name to a global variable."
- 724-726: "no write of its element type through a pointer, to a member or not, and no call that may write that type, unless the call is given the address of another local variable".
- 2390-2391: "or to any global variable" for "or to an element of a global array".

The passages at 770 and 1267 are right as short forms, since both point to <<loops>>. **The Loops section as a deviation: agreed.** Invariant 8 asks for it and no sister row names it; list it with its lines for the join.

## (3) The record's statement of what differs: not complete
**Fails closed.** It names 2260 to 2263. Missing, all narrower than, or beside, the text of plan §4:
1. Item 5's last sentence: a `fold`, an `unfold`, a `give_back` or a call with an instance makes every target unknown. The approved text has no such clause.
2. Item 3 B: a matrix's row step is not compared.
3. Items 2 and 4: stores recorded by object keep their old reach. The approved text says `*q` is reached by EVERY store of its field; the record says "that is recorded by field". That gap is 2264's exit 3, so name 2264 there.
4. 2265: the approved text fixes no trigger, so this is no deviation from it. But Status says the advisor read the text and settled each point; add "the trigger (2265) was decided after that read, by the orchestrator on measurements".

**2265's heading in `questions.md`** says "with counsel". My first report put `trig_two` first and warned that the read alone may lose facts. On report 4 (no changed verdict, no file past the limit) I now agree with (b): the row speaks only of the value read, so a proof that needs it has that read. The re-read decides. Say it was settled on the measurements.

**Two stale lines in the record:** "Audit V" (As built) read the two-set text at c2a, so add the re-read's result; T-R's "question 2262's programs are run again on the build that lands" is done (`loop_keep_static_locals`, `loop_keep_held_global_local`, with twins).
**A note:** 0043, 0044, 0063 and 0064 have no line that points to 0085; 0047:408 shows the form. By the close.

## Checked
In the sources: the whole `lower.cpp` diff and the code around it, the page's diff and its Loops section, the record, the questions, plan §2, §4, §7 and §8, the state log, the advisor's report, Audit V, edg-backend reports 4 and 5, test-mutator report 4, the format, headers, contracts and documentation logs, the changed `expect:` lines.
By reading only, not run: a to c and e of section (2); d is pinned by tests.
Taken unverified: the run outcomes and the lane's tables; that the base's lint refuses the added rows (il-analyst-L2's count, through Audit V).

## Needs
`S/auditor-report-3.md`. No run is needed for the page if its text is narrowed as above.
