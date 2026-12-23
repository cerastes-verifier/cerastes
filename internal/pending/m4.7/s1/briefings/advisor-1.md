# Advisor call 1 (M4.7 session 1): the checkpoint before record 0076 is filed, with its open points

W = /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7, S = $W/build/m4.7/s1. Session: M4.7, session 1.
Plan: $W/.claude/plans/m4-7-function-pointers.md (§2 is the rule text the record is written from; §9 the stop rules).
State log: $S/orchestrator-state.md. **Kind of call: a checkpoint (the record before it is filed, invariant 6) and the
questions below.** It blocks the filing, not a commit of code. Write your report to $S/advisor-report-1.md too.

**The record's draft:** $S/record-0076-draft.md, complete. It is the plan's §2 with the changes that Step 0 brought. What
changed and why is in $S/record-open-points.md (O1 to O15; each names the item). Your own read of the plan's draft:
$W/internal/pending/m4.7/planning/advisor-read.md.

**Evidence on disk:** P94: $S/edg-backend-report-1.md and `internal/il-inventory.md`, "M4.7: function pointers". S62 (a) and
(c): $S/il-analyst-s62-report-1.md, -2.md, fixtures under $S/s62/fixtures/. The fork series (branch `cerastes-fntype`, worktree
/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7-fork): $S/edg-fork-report-2.md. The lint's survey:
$S/lint-owner-report-1.md. The flips and Part A's tests: $S/test-mutator-report-1.md, -2.md. Two probes run on the
sources of today: $S/orch/o1_exported_static_callback.c and o1_exported_global_callback.c (both `verified`, exit 0).

## Questions

**Q1 (item 8; soundness; the main one).** *Unsound if left as the plan has it.* The plan's item 8 gives a declared-only
function the `static` locals' atoms only when its signature mentions a pointer to K. A registered callback escapes it:
`set_hook(cb); … fire();`, both declared only, `cb` a `static` function with a `static` local `n` that calls `fire()` after
`n = x` and then checks `n == x`: `fire` calls `cb` through the pointer it was given earlier, and the caller keeps `n`.
Options: (a) the draft's rule: in a unit that converts a function to a pointer, every function without a body that is no library
routine carries, and passes to its callers, the `static` locals' atoms of every function the unit converts, to whatever type
(fail closed; the price: such a local is unknown after any call of a declared-only function, and `f() + g()` over two
such calls is `unsequenced`; no unit without a conversion changes); (b) the plan's text, with the case a stated limit (unsound
in principle); (c) only functions the unit calls after a conversion (order is not decidable modularly: no). *Recommended:
(a).* Is (a) complete? In particular: should a pointer handed out by a conversion to K also count when the function is only
stored in a global or a structure (I read (a) as covering it: the conversion is what counts), and must the same hold for
`fnptr_ext_<k>` (a foreign function of type K1 may call a pointer of type K2 it was given: the draft's first bullet gives
`fnptr_ext_<k>` only K's possible targets; is it a "function without a body that is no library routine" of the second bullet,
as I would now write explicitly)?

**Q2 (the same hole as it exists TODAY, without function pointers).** `o1_exported_static_callback.c`: an exported `g` with a
`static` local that calls the declared-only `fire()`; `fire`'s unit may call `g` by name. It verifies `check(n == x)` today.
Record 0041 item 3's assumption (b) asks a bodyless contract to state every GLOBAL it changes "including through a call back into
this unit"; a `static` local cannot be stated, and 0041 item 12's sentence "which only loses the two-call report" is wrong here.
**Unsound in principle, older than this row.** Options: (a) a question to the owner at this session's close, with the fix on
offer (every declared-only, non-library function carries the `static` locals' atoms of the unit's exported functions: existing
programs' Viper changes, so it is a flips list and an audit of its own; Part X builds the very mechanism, so Part X is the
cheapest place), and the page's sentence corrected meanwhile; (b) build it in Part X without asking (the plan's §9 makes a
change to an existing program's Viper a stop); (c) state it as a limit only. *Recommended: (a), with the owner's recommended
answer being to build it in Part X.*

**Q3 (item 8, "possible target").** The draft widens it: a function whose address was converted to ANOTHER type of the same
signature counts whatever its linkage (O2), and signatures are compared by C's compatibility, not VIR's equality, "where
unsure, it counts" (O3). Under Q1 (a) with `fnptr_ext_<k>` included, O2 becomes redundant. Keep both, or simplify the
item to one rule: "**what this unit did not write the body of** (`fnptr_ext_<k>`, a declared-only non-library function) carries
the atoms of every function whose address this unit converts, and `fnptr_ext_<k>` also those of every exported function of a type
compatible with K"? *Recommended: the one rule.* (Q2's answer may later widen its first half to every exported function.)

**Q4 (item 5's override, O6 and O7).** The fixed message grammar with the row's own category in brackets, one note. Any
objection? It is what the user reads: "`f` does not satisfy `K`: [permission] …". *Recommended: as drafted.*

**Q5 (item 4, designators in contracts, `check`s and invariants).** Accepted as an operand of `==`/`!=`, making the function an
implementer. Is there a soundness hole in letting a CONTRACT of a function without a body name a designator (`ensures(r, r ==
inc)`: trusted; the number is the unit's own; another unit reads its own number)? *Recommended: accepted as drafted.*

**Q6 (O9, O15).** Two forms with no consumer in the plan's §1: a user predicate over a structure with a function-pointer member
(refused, M8), a `const` local or parameter of function-pointer type (refused, S15, by answer 711's text). Both fail closed.
Owner's answer 700 is "every position". *Recommended: refuse both, and tell the owner at the close, since each is a hole a user
may meet (the memory of his answers: he takes the wider option where the narrow one leaves a hole a user would meet).*

**Q7 (item 1).** The comparison of declarations extended to results and variables; a contract on the sequence shape refused;
`K p` read as `K *p`. *Recommended: as drafted.* Is there a way left by which a written `requires` of a typedef is dropped
silently (the plan's stop)?

**Q8 (the flips outside the plan's lists).** `forall_reject_form_pointer_global.c` loses `unsupported_type @ L17` in Part C;
`range_reject_function_pointer.c` (F5, listed for Part R) changes in Part A. The first is an `expect:` line outside the Flips:
the owner's. *Recommended: ask at the close; neither blocks this session.*

**The checkpoint:** is there anything in items 1 to 18 that is unsound as written, or that Step 0's evidence does not carry? Which
sentence would you change before it is filed? The audits (A, X, N) come later; what must be right now is the rule text.
