il-analyst-Q4, S19 session 1: Audit A's notes 4 to 6 in Part B's worktree. S = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19/build/s19/s1

OUTCOME: the three changes are in S/b1-wt/src/vir/lower.cpp (uncommitted). No generated file changes. New frozen build S/frozen/b2; lane binary `b2` built (after `b1`).

LINES FOR AUDIT Q (S/b1-wt/src/vir/lower.cpp, sha256 48af018c...; my change alone: S/il-analyst-Q4.patch)
- Note 4, `unname_gapped_lends` 23161-23203. It first finds the earliest of the call's `amt__`/`mn__` assignments, then walks forward. From each assignment on, `read` also gets what the assigned text reads (the step's guard, the cap's output temporary). Added from the assignment on, not to the whole set: else a temporary assigned between two steps and read by the later one would count as a gap, though nothing changed.
- Note 5, the comment at `lend_state`, 22878-22879. No edit beside `fn_ = Fn {}`. That no lending call is lowered in `pure_function` or `wf_method` is Audit A's statement; I did not re-check it.
- Note 6, item 5's `continue` in the sum row, 25042-25052. `site_key` is as it was. A derived key is never a global (`key_is_global`, ~17700), so what changes is only a site with steps and no derived key: its term is now kept.
- Question 2229's block (Q3's, unchanged): 22475-22495, `binary`, `lazy_and`; the new code is 22477-22493.

PROOF
- Self-test (b2): 6260 lowering cases, 2022 rejection cases, 0 problems (S/q4-logs/st.log). `tools/cmpreg.py S/q3/st7 S/q4/st` (b1's files): 12520 vs 12520, differ 0.
- Regeneration (`REJ=0 tools/proof.sh q4 S/b1-wt b2 8`): 19893 written, missing 0. `tools/cmpreg.py S/a1/vpr S/q4/vpr`: 39786 vs 39786 files (maps too), differ 0, none only on one side. Direct comparison, no unname.py (S/q4-logs/cmp-a1.log).
- Extra: a1's snapshot holds no tests of Part A, so the regeneration does not cover them. I emitted the 31 new tests (both modes) and Audit A's 72 probes (c23) with b1 and b2, no Silicon: `diff -r S/q4/emit/b1 S/q4/emit/b2` is empty (134 .vpr, maps, messages; 132 hold `amt__`, 101 `mn__`).
- `scripts/format.sh --check` in b1-wt: 192 files conform.
- Lane: S/lane-b2.patch differs from S/lane-b1.patch only in these three changes (S/q4-logs/lanebuild.log).

FOR YOU
1. S/b1-wt/build/env.sh and the three links in S/b1-wt/build still name b1, on purpose: test-mutator-4 runs on b1. For b2 use S/frozen/b2/env.sh. b1-wt stays (its include/ is compiled into both).
2. S/part-b.patch is the state before these changes: take b1-wt's WORKING TREE for the snapshot (its index is older than the tree, as it was when I came).
3. No program or self-test tells the changes of notes 4 and 6 apart from b1, so mutants of those lines will survive.

NOT RUN: any verifier run, check.sh, run_tests.py, run_selftests.py, refusal texts. No counsel calls.
