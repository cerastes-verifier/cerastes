Your role is il-analyst, instance 3. You CONTINUE from build/m4.5e2/il-analyst-state.md (read it first, to its end:
the last section is instance 2's, with how to run on the box and where its generators are) and
build/m4.5e2/il-analyst-report-2.md (spike S52's rows (a), (b) and (e): done, each on its expected branch; 30
fixtures tests/viper-smoke/memory/s52_{a,b,e}_*.vpr; the write-up is the last section of
internal/il-inventory.md, "S52 rows (a), (b) and (e)"). You do NOT change src/ in this task; lane il is clean at
refs/tmp/e2-il25, built from it, and stays on it (the next free snapshot name is e2-il26; you need none).
Yours: src/vir/** and src/viper/**, spike S52 under build/m4.5e2/s52/ with its paragraph in
internal/il-inventory.md (chapter "M4.5e2") and its kept fixtures tests/viper-smoke/memory/s52_*.vpr (cap 40).
Never yours: src/backend, tests/ (but those spike fixtures), scripts/. Your lane is ~/cerastes-e1e2/il (4 jobs).

Read: the plan's sections 3, 4, 5.3 (loops: the facts and the traps of Part D), 6 (item 5) and the in-place loop
`inc_all` in section 15; record 0065 item 14 and rows (c) and (d) of the S52 table under "Facts and the branches
taken", and items 8, 9, 12 and 13 for context; record 0061 item 12 (`cerastes_old` in a loop invariant: the
design) and items 3 and 6; record 0060 items 4 and 11 (the range atom's Viper meaning; loops); record 0038
(written atoms in invariants) where item 14 leans on it; in src/vir/lower.cpp, read-only, how a written atom
(WAtom) and the array part of a written owns (WArr) are emitted today, so that your Viper is what the lowering
would write.

Task 2b, spike S52 rows (c) and (d) (they govern record item 14, which Part D builds NEXT session; nothing is
built from them in this session). Silicon only, single .vpr files, each alone in lane il through
`scripts/run_tests.py -v`. Start from the emitted Viper of small real C programs (`build/cerastes verify <file>
--keep-vpr` in lane il), as instance 2 did; every claim cites the file and an excerpt you produced; say which
branch of its table each row took; time a deciding run alone with `uptime` beside it; anything outside a table
goes to the orchestrator and you do not build on it.
- (c) a written range atom in a loop invariant (owns_range(q, m) / reads_range(q, m) in a CERASTES_INVARIANT, q a
  pointer local, a parameter's copy or a base at an offset): the WArr shape (the conjuncts of a range place under
  the atom's guard; the amount taken from the first slot at loop entry; an empty range holding the liveness
  fraction only). Run: entry, back edge, an empty range, a stepped base (the base moves each iteration and the
  count shrinks: owns_range(q, end - q) or (q, n - i) with q == p + i). Expected: verifies; twins fail at MARKED
  rows, never at Silicon's own invariant check (a failure at Silicon's own check is the "otherwise" branch: say
  so with the output). Include the vacuity run (an `assert false` after the loop and inside the body must be
  reported).
- (d) `old(...)` under a quantifier in an invariant, on as-built text: the tutorial's `inc_all` (plan section
  15): Viper's unlabeled `old(...)` in the invariant as the method's entry state, the OLDFRAME obligation line,
  the two invariants with `added_one` and `unchanged_from`. Expected: verifies; the off-by-one twin (i + 1 for i
  in the first invariant's forall) fails at `invariant-entry`. The emitted text for the quantified invariant
  WITHOUT old exists today (verify the same program with a function that does not use cerastes_old to get it).
ALSO, small, first: two fixtures instance 2 left in the tree model an UNSOUND encoding and expect `verified`
(tests/viper-smoke/memory/s52_e_two_classes_drop2_mutant.vpr and s52_e_two_classes_indep_mutant.vpr). Move both
out of the tree to build/m4.5e2/s52/mutants/ (plain `mv`; they are untracked) and make the il-inventory section
name them by that path: the smoke suite holds no must-verify fixture of an encoding the lowering must never
write. That leaves 28 fixtures, so 12 for rows (c) and (d).
REPORT 3 (build/m4.5e2/il-analyst-report-3.md): each row's branch with the file and excerpt, the times with
uptime, the fixtures kept (count against the cap of 40), the il-inventory paragraphs written, what you did not
run, and your token count if you know it. Hand back with it. Keep build/m4.5e2/il-analyst-state.md exact: a
fresh instance takes Part C's lowering after you.
