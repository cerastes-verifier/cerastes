# lint-owner-6, addition to briefing 1: the findings of the re-read (S/audit-ql2/report.md)

The re-read of lint-owner-5's fixes ended while you worked. The files are yours, so its findings come to you; your binding rule and these fixes are read together and committed together. Do these first if you are not in the middle of an edit. (S = W/build/s19/s2; the auditor's tried copies: `S/audit-ql2/l2/scripts/fix2.py` has change B, `fix3.py` both; the edited texts: `S/audit-ql2/p`.)

1. **Blocking 1, change A** (`lint_pf_quantified_framing`): when a clause takes a framing row, every row with the same prior and trigger counts as used. Texts: `e7_drop60_61`, `e9_drop60` and the other e7, e8, e9 edits.
2. **Blocking 2 and 3, change B** (`guarded_claim_problems`): a claim whose guard an earlier clause states, and a member claim without a guard, are not skipped. Texts: `g1x_swapped`, `g3x_swapped`, `g3_swapped`, `g3_dropped`, `n1x_unguarded`, `k5b_unguarded`.
3. **Should-fix 1:** the guard of a read that names no binder (`b[0]` beside the quantifier, or in its argument, in a loop invariant) is compared too: `k4t_b0swapped`, `k8l_b0swapped`. If this costs right texts of the corpus, do not build it; say so, with the count.
4. **Should-fix 2:** `n6r` (a `do … while (0)` with a clause before the quantified one: the marked rows stand inside `if (S) { .. }`) is a right text of the tool and must be accepted. Its wrong neighbour (the rows inside the `if` of another clause's condition) stays refused.
5. **Should-fix 3:** `pf_unguarded_prior` takes a wrapper apart only if `!=` splits it in exactly two and no `||`, `==>` or `?` stands at its top level.
Each with a test that fails without it (a fixture or an edit of one; keep the fixtures small). The auditor's three notes for `s9.md` are mine.

Then your own rule, then **one** run of both whole suites and **one** corpus run over `S/w3/vpr`, `S/w3/st`, `S/orch/lintc/vpr`, `S/orch/lintc/vpr5` for everything together. Report as in briefing 1, with a table: finding, place, test. If your context passes 300,000 tokens, stop at a clean point, write your state file and hand back.
