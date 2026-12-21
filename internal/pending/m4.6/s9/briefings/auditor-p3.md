# auditor-p3 (M4.6 session 9): the third read of question 663's rule (scoped, 35 minutes)

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9`).
You cannot write files: write your report to a scratch file you can create and hand back its path, the verdict and the
blocking list. **Share: 3 verifier runs** (direct Silicon under `timeout` in the foreground, or the regeneration hook;
no `run_tests.py`). Time box: 35 minutes.

**History.** Audit P (`$S/auditor-report-p-1.md`) blocked the frame tie (B1) and orderings with null (B2); the fix was
re-read by Audit P2 (`$S/auditor-report-p2-1.md`), which blocked B3: one cell under two place keys through a loaded
pointer the contract re-points (and a tie spelled `!(P != old(P))`). The third build (`$S/frozen/p5/`; report
`$S/il-analyst-663c-report-1.md`, its §3 lists every branch that tests the operator) makes an output's place hold no
loaded pointer, lets only a frame tie pass through a load, and classifies by operands and polarity. The rule's text:
decision 0037 item 12's amendment in the session worktree (`internal/decisions/0037-pointer-parameters-and-contracts.md`;
read (iii), (iv), "The invariant", "Classification by shape and polarity"). Code: `src/vir/check.cpp`
`TrustedPointerEq` in the session worktree (read only); the diff from the first audited snapshot:
`$S/audit-p3-full.diff` (Audit P2's diff `$S/audit-p2.diff` covers the earlier part).

**Attack the invariant** ("every designated or tied cell has an address fixed before the call and is owned by a
`requires` atom, so two keys cannot name one cell"), each a program on `p5`; a wrong verification is BLOCKING:
1. one cell under two keys **without** a load: equal subscripts or offsets spelled differently, a parameter that points
   at an owned global (`requires(p == &g && owns(g))`), `*p` and `p[0]`, a member through a pointer and a by-value copy;
2. input loads that alias an owned cell (a `reads` path, a pointer stored in a global, `old(*pp)` vs `*qq` with `qq` and
   `pp` equal);
3. tie spellings (`old(P) == P`, `!(P != old(P))`, under `?:`, double negation, inside a guard) and ties combined with
   designations of the same cell under another spelling;
4. the earlier blocked programs (`$S/audit-p-probes/p/`, `$S/audit-p2-probes/p/`) still refused on p5.
Report: verdict, blocking items (each with its program), should-fix, not checked.
