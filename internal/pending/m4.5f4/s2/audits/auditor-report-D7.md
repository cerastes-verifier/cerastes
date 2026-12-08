# Re-read of the D7 refusal (snapshot audit-C4, 0cf492f2 over 21e74eb4; c4/bin) — saved by the orchestrator (condensed)

**No blocking finding** (~30 min, 10 over the box; /tmp/claude-1000/rereadD7/; nothing written to the repository).
1. Fires in every loop position: while/for bodies, depth 2 under if/block/switch (3 errors), an outer loop after an
   inner loop ended, a do-once in a loop, `return f(s)` and `int z = f(s)` in a loop, a node block site
   (`take(struct node *n)`, b8); the condition, a `for` step and a real `do ... while` are refused first by the reader
   (stand-alone call rule; 0069 item 4; a predicate loop is not a do-while); not outside loops (a7: 6 functions verify;
   a11 for-init verifies).
2. Refuses nothing it should not: e3, e4, c1 verify; ten Part C positives verify on c4; the pin rejected at L42;
   `stack_push(s, i)` in a loop refused identically on c3 and c4 by 0070 item 11.
3. A call in a loop whose callee's ENSURES holds a result site with a list (create_stack): accepted (D7 skips ensures
   sites); correct programs verify (c4, c7); every wrong one fails (c1, c3, c9 leak; c10 permission; c12 check; d1, d2,
   d4 leak; d6 permission); c6, c8, c11 refused; the fold in the loop is over the bare variable; no inhale/assume; lint
   clean (worktree lint).
4. `loop_depth_` reset per function (check.cpp:2287); no early exit between ++ (4781-4784) and -- (4885-4888); same
   DoOnce guard on both sides.
**SF1.** The depth accounting is pinned at one position (a `while` body at depth 1): add a reject in an outer loop after
an inner loop (a4), an accept after a loop ended (a7 g2), a `for`-body reject (b1). **SF2.** The accepted ENSURES form
has no test: a must-verify (c4/c7) and a must-fail (c1/c9). **N3.** check.cpp:2037's "condition, body or step" rests on
reading for condition/step/DoWhile. **N4.** D7 also refuses a single node handed over by its block site (b8): name it.
**N5.** The snapshot's lint (df80d0ce) refuses `decreases PL_…` in list loops; the worktree's lint is clean: lint claims
need the worktree's lint.
