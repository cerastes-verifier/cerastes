# edg-backend report 6 (instance 4): Task 6, edits of Part X's build-side files

6a. Two files edited, nothing run (no box, no build needed).
- scripts/check.sh line 106: VIR_CASES_MIN=3725 -> 3738 (only change).
- internal/encoding.md lines 432-436 (the call/return paragraph of record 0028 item 11): added (1) "Before all of a call's rows" sentence: per argument whose callee parameter is a pointer to a structure, an explicit `permission` row ("passes `&p[n]`, ..." / "passes a pointer, ..."), the callee's wf_expr formula at the argument's value, null allowed, no guard, reaches free of a structure pointer; fresh `Ref` local `b__<n>` assigned on the line before when the argument is not a plain variable and the pointee's shape holds a quantifier (Silicon refuses an address expression in the trigger), no map entry; (2) after the return's rows, the same row over the result ("returns ..."), from the function's `ensures`, same binding; leaves of by-value structures have no row (listed limit, record 0065 item 11).
- `git diff --stat`: 2 files, 3 insertions, 3 deletions (the paragraph is a few long lines).

Developer guide sentence (doc/ is the orchestrator's; NOT edited). File doc/modules/ROOT/pages/dev/architecture.adoc, lines 132-135 (the sentence "... and a call, a return and a framed element read have their own explicit rows, so Silicon's check of the quantified permission never fails first."). Suggested addition after that sentence (line 135, before "The lint admits exactly ..."):
  "A call to a function that takes a pointer to a structure, and a return of one, also have an explicit `+permission+` row asserting the well-formedness formula the callee's `+requires+` (the function's `+ensures+`) states for that pointer (decision {gh}/internal/decisions/0065-pointer-arithmetic-and-heap-arrays.md[0065], item 11), so a pointer formed outside the structures the function holds is reported at its C line, not by Silicon's own check of the call; where the shape holds a quantifier the row is written over a fresh `+Ref+` local (`+b__<n>+`), because Silicon refuses an address expression in a quantifier's trigger."
(No other page in dev/ lists the explicit rows.)

Token count: about 45,000. Task 7 not started (waits for the final snapshot name). Worktree src/backend untouched.
