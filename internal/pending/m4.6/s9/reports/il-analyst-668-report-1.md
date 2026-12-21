# il-analyst-668 report 1 (design only)

Outcome: design written at build/m4.6/s9/668/design-668.md (all of items 1 to 8, plus the orchestrator's plain_b/plain_d item). Nothing edited under src/, scripts/, tests/. No process running.

Key findings (all [R], evidence in $S/668/p, e):
- Cause confirmed: lend amount uses perm(lvloc(block_of(root)).lv) (lower.cpp call_atoms step 4, 18863-18960); in the model where the place's block is the group's, perm counts the group's share but Silicon's exhale draws only from the place's own chunk. Experiment: unchanged D2 Viper verifies with `inhale amt_0 >= write/4`, fails with write/5.
- Fix: for a lend whose argument is, as written, an unassigned formal's own place (param copy, ElemAddr/row/MemberAddr chain), replace perm(..) by perm(..) - one ite-term per held group (liveness; for a `reads` cell of a group's field also v/d cell terms). Same terms as 657's snapshot helpers. Hand-edited Viper verifies under Silicon for D2 (int, ptr cell), A2 rows_fit, owns/owns_range/reads cells, loops, struct, member, offset, strcpy-into-param, callee-holds-literal; keeping-callee twins still fail with user errors.
- Read-only globals fail too (not only literals): owns cell, owns_range, reads int cell, loops.
- Predicates keep byte identity: reads_range with a caller read amount, reads cell of a non-matching field with a reads caller, string/literal-rooted, local/heap/global, pointer-local-tied-to-literal all keep text. Suite scan (12191 Viper files): only 3 formal-rooted lends beside a group, all reads_range/string: unchanged. No stop rule trips. The simpler "always" alternative would change the 657 tests' Viper (not recommended).
- Expectation changes: no test pins exit 3 (cannot); doc memory.adoc:1782-1786 sentence and record 0075 item 9 "Listed limits" change; 12 mb_beside_* cases and 657's 52 tests keep verdict and Viper.
- Lint needs one pass lint_held_lends (twin of lint_held_snapshots), design section 6.
- Stays pinned: pointer-local copy of a formal (`int *r = p; set(r)`, probe c8, owner option offered), loaded/global pointer places (c9), array parts. A keeping callee on a `reads` cell of the group's field prints user error + internal check (exit 3), no test, record limit.
- plain_b.c/plain_d.c: DIFFERENT limit. No LIT_/GB_ in their Viper; two places lent in one call (local cell q and formal range a) whose blocks Silicon cannot separate; same perm-sum mechanism, other place's chunk. Only logged, not built.

Decisions needed from orchestrator: (1) whether to offer the owner the pointer-local-copy extension (design 10.1); (2) go-668.md when 663's snapshot is cut.
