[Read build/m4.5e1e2e/briefings/common.txt first, then build/m4.5e1e2e/briefings/briefing-il-analyst-1.md
(your role, your files, THE METHOD of proved sub-steps with conditions (a) to (e)), then
briefing-il-analyst-3.md (the slices 2, 3 and 4 as they were set, what was ruled, the audit's findings that
concern the lowering). This file says where you start.]

You are il-analyst-4: you continue from build/m4.5e1e2e/il-analyst-state.md (READ IT FIRST, all of it; its
last section "instance 3, at il81" has the snapshot table il64 to il81, the exact next steps and the facts
you must not rediscover) and from the reports build/m4.5e1e2e/il-analyst-report-1.md to -4.md. Your starting
tree for src/vir and src/viper is the snapshot refs/tmp/e1e2e-il81 (slice 1 complete; slice 2's first part:
a row parameter whose row is a matrix, in code and in contracts, with ranges over matrices, the contract
read `a[e][e2][e3]`, calls, returns and the tie of question 367; 3,529 lowering and 581 rejection cases;
every base output byte-identical). Before your first edit check that the worktree's src/vir and src/viper
equal that ref's (selftest_cases38.inc is untracked: compare it with `git show
refs/tmp/e1e2e-il81:src/viper/selftest_cases38.inc | diff -`) and that lane `il` is at il81, clean and idle.
Your snapshot numbers start at il90.

YOUR SUB-STEPS, in this order (the state file's NEXT (1), (2), (3)); each a proved snapshot:
  2g  LOOPS in a function that holds a range over matrices: the loop's range place for a matrix leaf (three
      bound variables), entry rows, conjuncts and the back edge; `a[e][e2][e3]` read in the loop's invariant
      and measure (`inv_row_elem`'s Param branch with two indexes below the element); a fill loop and a sum
      over the rows of a parameter, with a wrong-claim twin per row kind; then lift check.cpp's refusal of a
      loop in such a function.
  2h  TWO PLACES IN ONE CONTRACT with a matrix range among them: two ranges over matrices; a matrix range
      beside a cell atom, beside a range of scalars, beside a structure atom; the pairing rows per pair of
      leaf paths by slots (record 0064 item 7: one parent_of(block_of(.)) per member step, the slot row for
      two ranges, never a bare block comparison; a pairing row Silicon cannot decide is a false `permission`
      or an exit 3, never a proof, because the call's own precondition stands behind it: say in your report
      what stands behind each row you write); the alias traps as failing cases (a cell beside its matrix;
      one matrix twice; two overlapping ranges of matrices; each also through a forwarding function); a
      matrix range beside a scalar range in ONE call expression (your predecessor taught the branch and has
      no case); then lift check.cpp's refusal in `atoms()`.
  2i  A RANGE OVER STRUCTURES WITH A MATRIX MEMBER: `struct W *p` with `owns_range(p, n)` and
      `reads_range(p, n)`, `p[e].m[e2][e3]` in code and in contracts, calls and returns, the tie under
      `reads_range`, loops with `p[e].x` in the invariant as two dimensions have it. The rejections that must
      STILL fire, each with a depth-3 rejection case: question 377 (a loop-invariant read of `p[e].m[j][l]`
      under a range), a marker over such a range (question 383), the `cerastes_old` forms rejected at two
      dimensions (questions 346, 381). `element_arrays_direct_scalars` gates other positions too (members,
      globals): open ONLY the range and `p[e]` positions, as your predecessors opened locals only.
  Then report (slice 2 complete) and hand back; slices 3 and 4 follow from that report.
Stop and hand back earlier, at a proved snapshot with the state file up to date, at about 450k tokens of
context, or the moment you judge that a fresh instance would do the next sub-step better than you.

Costs: build cases on the smallest shapes that show the rule and report any case over 60 s by name. The lint
has no rule for your new text yet; it is the test-mutator's and is measured from your snapshots by
edg-backend: put one real emitted file per new row kind into build/m4.5e1e2e/il-real-text/ and name them in
your report.
