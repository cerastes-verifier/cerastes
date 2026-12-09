# Item 3 (the owner's, session 3): nested loops that read a structure's first node — the amendments, drafted before code

Applied to the records after Commit 4 is cut and before item 3's code lands in `src/` (invariant 6). Drafted
2026-12-09 ~13:35 UTC; revised 14:10 UTC from the il-analyst's scratch build (report-5: the gate lifted on a private
binary, the self-test and three Silicon runs; five corrections to the first draft, taken).

## Record 0073 item 13 (replace the parenthetical "not nested in another loop of the function (amended at Audit LL, ...
M8)")

> An ordinary loop (at Commit 3: not nested in another loop of the function, Audit LL's narrowing; widened in session 3
> by the owner's answer at session 2's close, question 4, "Build it in session 3", against the recommendation: an
> ordinary loop nested in other loops carries the place too when every enclosing loop carries the same place, that
> is, every enclosing loop is an ordinary loop that reads the leaf, directly or through the loops it holds; the
> snapshot `eb := L` (with its guard) and the amount `kl := perm(...)` then stand inside the enclosing loop's body,
> right before its own loop, after the alias guards' splits, once at each entry, decision 0045 item 14 amended for
> them), that loads ...

Add to the end of the item: "A nested loop's amount is read with `perm` at its entry: it is what the enclosing loop's
place holds (the whole liveness, as the enclosing loop carries the same place), and none only where the state holds
nothing, when the load reports `lifetime` (fail closed). A loop nested in a predicate loop is refused (the holder rule
of a predicate loop, at any depth)."

Not built (amend the M8 sentence): "for a loop nested in another loop" is deleted from D6's M8 list.

## Decision 0045 item 14 (an amendment note at the end of the record, dated)

> *2026-12-09, amended by 0073 (M4.5f5 session 3, item 13 as widened by the owner): item 14 — the place of record
> 0073 item 13 of a loop nested in another loop assigns its ghost `lb_` (`lb := null; if (<guard>) { lb := <the
> leaf> }`) and its amount `kl_lb_` (`kl_lb_ := perm(<the liveness cell of lb's block>)`, after the alias guards'
> splits) inside the enclosing loop's body, before its own loop, once per entry of that loop; the lint identifies
> that shape positively (the `lb_`/`kl_lb_` pair of one place, the `while` that follows carrying `lb_ != null ==>
> acc(<that cell>, kl_lb_)` and its not-lost row, every enclosing loop carrying a place of the same leaf). No other
> `lb_` ghost is assigned inside a loop's body: a nested loop's place through a heap read (over `cerastes_owns(*b)`,
> emitted since M4.5c2b and refused by the lint since) stays refused, with a twin. (The value snapshots `vs_...` of a
> nested loop were already assigned inside the enclosing body and are not this item's.)*
