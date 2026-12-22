# Audit A (S11 session 1): Part A, the cell place of a pointer local of an array-allocated type (90 minutes)

You are the soundness-auditor, a fresh instance. Read first `$S/briefings/common.md` (S =
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/s11/build/s11/s1`). You read the snapshot commit
aa555bda538c8048a6840d64a95882c0d6931f4e in the audit worktree `$S/audit-a-wt` (its `build/env.sh` points at the frozen binaries `$S/frozen/a1/`). You
write no file in the repository: probes and your report go to `$S/audit-a/`; the report is `$S/auditor-report-A.md`.
**Machine share: 1 verifier run** (batches with `xargs -P 1`), and only after `free -g` shows 6 GB available.

**The question that decides:** can a wrong program now verify? Second: can a correct program that verified now fail?
(The differential covers that on the corpus: `$S/a1/classify-vpr.txt` and `classify-st.txt`: exactly the 38 programs of `$S/lists/va-list.txt` and the 30 cases of `va-selftest.txt` differ, every line accounted for, no kind-5 line; the rejections identical; `$S/test-mutator-report-3.md`: 74 of 74 runs of the new tests as expected; the time rule on the 38 programs through Silicon is running now.)

**Read:** the diff (`git show aa555bda538c8048a6840d64a95882c0d6931f4e -- src`); record 0065 item 19 with "Amended by S11"
(`internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md`); record 0047 item 10; record 0060 item 11; record 0054
item 3; record 0064 item 15; the T-A table `$S/il-analyst-report-1.md` and the build report `$S/il-analyst-a-report-1.md`;
`internal/pending/m4.5e2/s5/auditor-report-H1.md` and `auditor-report-H1r.md` (the round that made the place you extend);
`internal/pending/s11/planning/cold-read.md` and `spike2/`.

**Attack each of these with a program and a false check after the loop** (both modes where it matters: at least four in
C++):
1. a slot held by the cell place **and** a place of each other kind: its own range place, another root's range place, a
   range parameter, a local array, an array part of another structure, an owner (local, global, member), a parameter's
   cell, a holder, a written site;
2. a pointer the loop steps (`hb_`), and one that is assigned to another block in the loop;
3. a token gained or given away inside the loop (a callee that returns a block, one that keeps it);
4. an invariant read or a `cerastes_old` framed by a place that is off;
5. values or flags kept across a write that reaches the cell (a write through an alias, a callee, a whole-block fill);
6. T-A's table against the tree: a reader of a value place it missed; `flag_follows`'s early return if it changed;
7. T-C's argument or fix (`$S/tc-report.md`);
8. `$S/tools/classify_va.py`: a kind it accepts that is too wide (a line of another place, a dropped conjunct, a base line
   changed) and the two results above;
9. vacuity: is any loop body made unreachable (the `assert false` twins of the self-test cases; your own on two shapes).

Known and not to be reported again: a pointer local into a string literal used in a loop of a heap program is exit 3, and a
global structure's array member as a `requires` atom beside a malloc'd pointer in a loop crashes, both on the base; the
false alarm `heap_array_loop_share_given_false_alarm.c` (pinned). The self-test pin `h1c_free_in_the_loop` 3U to 4U
(`selftest_cases47.inc`): check that it is what `$S/il-analyst-a-report-1.md` says. The lint's diff is Audit LA's, not
yours. The advisor's report on the rule text: `$S/advisor-report-1.md`.

**Report** (`$S/auditor-report-A.md`): the verdict (passed / passed with should-fix / blocking), each finding with a
program, its expected and actual result, whether it is unsound or fails closed, and a severity (blocking: a wrong
program verifies, or an exit 3 on a common correct program; should-fix; note). Mark each claim [R] or [I]. List what you
did not check. Hand back the report's path, the verdict and the blocking list. Never call the advisor.
