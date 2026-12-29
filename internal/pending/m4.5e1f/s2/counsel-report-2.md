Commits 4 and 5: PROCEED AFTER THE CHANGES (Audit P and Audit PL still open; their verdicts are not mine).
W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e1f; S = W/build/m4.5e1f/s2. Nothing below lets a wrong program through: all of it fails closed.

## Blocking for Commit 4
1. **Audit P's times contradict the time rule and four texts.** S/auditor-p/out/log.txt 41 to 56, wrong programs, one run each so far:
   - two heap array parts of one field (b4/t2_heap2): 94.6 s against 19.2 s (limit 38.8). No clause of the rule takes this shape out.
   - scalars at offset zero beside ONE cell (b5/q1z, on p1): 96.2 s against 13.3 s (limit 30).
   - one scalar range, four loops, three keeps (b4/t1_arms): 69.9 s against 13.1 s (limit 29.7).
   Plan section 5 asks for two more runs a side, then "a shape keeps the first slot". If two heap parts stay over: a clause (c) that counts two heap parts, or a logged deviation. A clause changes lower.cpp: decide BEFORE the second whole-tree proof. Texts to correct:
   - record 0081 (b), "a range of scalars at offset zero beside one cell is inside the time rule and stays out for the sake of one simple rule": false by q1z. Say: "over it in some programs (96 s against 13 s, Audit P)".
   - T-P: "one read cell (6.1 s against 15.8 s)" stands under "Inside"; t-p-time2's "two heap parts" is inside too (the record's T-P does not name it). Add Audit P's three rows.
   - question 1923 and m8.md: "the slowest wrong one after 57 s", "over the limit but for the plain one". Now 96 s; and a structure of two beside a cell took up to 236 s (c1). This strengthens (a), so the answer stands, but the owner reads this text.
2. **The maps of the changed files are not proved.** `S/orch/unkr.py` reads `*.vpr` only; S/p1reg-logs/vpr-differ.txt lists 8 `.vpr.map` and st-differ/st-gone 6 more. Plan section 8 makes "a Viper or map change T-U does not prove" a stop. `invcommon.py` (`restore_map`) already does it for unleast.py: use it in the second proof. Until then "each given back byte for byte" (As built; commit message) covers the Viper text only.
3. **The page leaves out clause (c)**, a built refusal with a pin (range_loop_least_heap_range_pin.c). Add to the loop bullets: "a loop in a function that reads a range and also holds, from `calloc` or `malloc`, a structure with an array member of the element type".

## Should fix before Commit 4
4. **Page, third bullet:** "a range of structures counts once for each member of that type". `atom_chunks` counts a SINGLE structure's members too (`site_cells`, `site_arrays`). Write: "where a structure, or a range of structures, counts once for each member of that type, an array member once; the function's own local variables do not count".
5. **Page, "can take minutes to answer":** one of two runs gave NO verdict in 300 s (t-p-time2, (d)). Write "can take minutes, or end without a verdict". "In such a function" follows the list and reads as "in the cases above"; write "After a callee kept a share, a call that lends ...".
6. **Page, missing limit (by reading):** a loop over a whole block from `malloc` (an `int` array) keeps the first slot (`!h.whole`, lower.cpp 35901), so a kept slot 1 is the same false `permission`. No bullet says it and no test pins it. One run of such a program, then a bullet and a pin.
7. **m8.md, new block, second bullet:** "A read range place over a whole heap block" is wrong: it is a heap array place (`HeapArr::whole`), not a range place. The block also omits clause (a), though const_table_pin.c sends the reader there.
8. **range_loop_least_const_table_pin.c** says "home M8" and "Part Q's" in one line. Its home is Part Q, session 3 (notes/m4.5e1f.md). Comment only, a new file. In cell_pin.c and heap_range_pin.c "comes late or not at all" is too strong for heap_range: 19.8 s against a limit of 18.7.
9. **Record 0060, lines 315 and 316:** "To be amended by record 0081 item 6 ... until then such a loop is a false `permission` (pinned, `range_loop_after_keep_pin.c`)" is false with Commit 4, and that file is deleted. Make it a dated "Amended". Item 6 says it amends the loop places of 0064 and 0065; neither has a pointer line for it (0064 item 15; 0065 item 19 stays, whole block).
10. **As built, "six older self-test cases, each given back byte for byte":** they were compared with `NOCOMMENT=1` (state log 04:41Z). Say "without their comment lines". "19,579 other files" is p1's number; restate it from the final proof.
11. **Commit message:** "where a wrong program would be answered late or never: a read-only block ..." is false for the read-only block: there a CORRECT program ended in an internal error (t-p-time2, a4). Give it its own sentence. "Question 1923" settled only the one-cell clause; the rest is table T-P's.
12. **encoding.md:** line 1535 still says a heap part's snapshots are "the first slot's permission amounts": add a pointer to the new bullet. The names list (1786) lacks `lm__`, `lw__`, `kr_`, `kb__`.

## Code against item 6 (refs/tmp/e1f-s2-p3)
Clauses (a) to (d), the `kr` formula, the row `none < kr`, the single rewrite and the heap form say what the record says. Three things the code does and the record does not say:
13. Loops inside a kept walk are left out (`!fn_.in_walk`, 35901 and 35923). Item 6 says only "in a function of item 2". Add it.
14. The array part of a structure reached through a load counts TWICE for (d), as a `requires` leaf and as a heap part (33058 to 33090; il-analyst-2's note). So an owned block of `struct {int a[4]; int n;}` has three chunks and keeps today's text. Say it in (d).
15. "A base, count or offset that is no local and no literal": a literal count of 0 or less is bound too. encoding.md has it right.

## Notes
16. No element atom (`reads(p[k])`) in a loop has a test or a `looplst_` case, plain elements included; item 6 lists the form as built, and invariant 2 asks for both kinds. Audit P has a probe (t/t_element.c). If the lint takes a plain `int` element, add that pair; else name the whole form under "Not covered by a test".
17. question 1923: rows' wrong programs took 18 to 20 s; 25 s is the right one. The plain range's limit is 19 s, not 18.
18. notes/m4.5e1f.md: T-P's times were in about an hour after the start (03:18Z to 04:21Z), not an hour and a half; "the final code is the prototype with the rule" omits the dropped divisor and the new heap form. notes/s15.md: an `owns` range's `const` leaf is held at the fixed half, not by "first slot's reasoning".
19. The exit 3 of a loop over a `const` array cannot be pinned (tests/README.md 311: exit 3 always fails). The note and the program file are the right record.

## Acceptance
- **Soundness first:** fails closed. **Settled: nothing is owed to the owner before the commit beyond the log.** The four `two_reads` cases keep their text, so no expectation changes, and section 5 lets a shape over the rule keep the first slot. Alternative, asking again: it blocks for nothing new. Condition: the close's status entry and handoff section 8 say plainly that 2 of 6 flips happened, that 1900 is narrowed, and that 1921 to 1923 were taken by the 15-minute rule.
- If item 1 adds a clause, log it beside 1923; it narrows 1900 further.
- Built forms: each has a positive and a false-check twin, but for item 16. Excluded forms: (a) to (d) pinned; the whole block is not (item 6).

## Missing from your list of what is owed
Before Commit 4: the map proof (2); section 5's repeats for Audit P's shapes; if the source changes, the self-test, the new tests and the smoke sweep again on that binary; `check_doc_examples.py --html build/doc` (plan section 7; I saw no log of it); `git rm` of the two old pins; staging by path: `.codex/` and `AGENTS.md` are untracked and not yours, and lint_viper.py, lint_mutate.py, their two tests and scripts/testdata/least belong to Commit 5.
After: section 7's `viper_mutate.py` lane on the new must-fail tests, or a logged deviation; the audit reports into internal/pending/m4.5e1f/s2/; handoff line 202 and plan.md's row at the close.

## Checked
The diffs of doc, internal, check.sh and src/vir; Commit R2; the state log; the reports and time tables you named; the plan, sections 2 to 8; `held_groups`, `range_places`, `range_row_amount`, the `HeapArr` places; self-test text of the base against p3 (six older cases differ, the rest are new `looplst_*`); heldgroup_loop_consume still takes the statement on p3; the six pins and the two old files.
Unverified: every run and time as reported; Audit P's times are its log's, under load, not yet its verdict. I ran nothing.
## Needs
Audit P's and PL's verdicts; two more runs a side of b4/t2_heap2, b4/t1_arms and b5/q1z; one run for item 6; the log of check_doc_examples.py.
