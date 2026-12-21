# auditor-p (M4.6 session 9): question 663's rule (a pointer comparison in a trusted contract), one full round, 120 minutes

Read first: `$S/briefings/common.md` (S = `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6/build/m4.6/s9`).
You cannot write files: write your report to a scratch file of your own choosing that you can create (if none, put it
in the hand-back) and hand back its path, the verdict (PASS / PASS WITH SHOULD-FIX / BLOCKING) and the blocking list.
The orchestrator saves it as `$S/auditor-report-p-1.md`. **Machine share: 2 verifier runs** (a `run_tests.py` runner of the tests is active) (no-Silicon probes through
the regeneration hook, or direct Silicon under `timeout` in the foreground; no `run_tests.py`). Time box: 120 minutes.

**What to read.** The snapshot `refs/tmp/m4.6-s9-p` (`47d7fc3a`), checked out at `$S/audit-p` (read only;
`third_party/*` and `build/edg`, `build/tools` are symlinks to the main worktree's; `$S/audit-p/build/env.sh` points
at the frozen binaries of the change, `$S/frozen/p2/`; the base binaries of the tip `e27bfed6` are `$S/frozen/base/`).
Its diff against the tip: `$S/audit-p.diff`. The rule: decision 0037 item 12, the paragraph "Amended in M4.6 session 9
(questions 662 and 663 ...)", in the snapshot's `internal/decisions/0037-pointer-parameters-and-contracts.md`.
Background: the design `internal/pending/m4.6/s8/662/design-P.md` (§1 the criterion, §3 the escapes it tried) and the
predecessor `design-B.md`; the probes `internal/pending/m4.6/s8/662/probes/`; the implementers' reports
`$S/il-analyst-663-report-1.md` and `$S/il-analyst-663b-report-1.md`; the tests' report `$S/test-mutator-663-report-1.md` to `-3.md` (every pin, its outcome).

**The question is soundness: can a program whose trusted contract compares pointers still verify a claim that a real
C run falsifies?** Each answer [R] with file:line or a probe's output, or [I].
1. **The criterion** (record, *Which `ensures` occurrences are accepted* and *The `requires`*): is each accepted class
   sound (weak; stated on bare operands with a `requires` atom, for `==`/`!=` only; **same-root** (ii'); a designation,
   by `==` or by a STRONG **ordering**, under the chain rule with its **same-root exception**, and obligation H; the
   **frame tie** `P == old(P)` (iv), whatever `P`'s ownership, including `not_invalidating`'s spliced equalities; the
   mirror's strong, stated and same-root)? The ordering half rests on C++20 [expr.rel] (unspecified order of unrelated
   pointers) and C's undefined order: check the record's claim. Is obligation H the only residual, stated truthfully?
   The ties, same-root and orderings were added after the first build (the advisor's ruling on four extra flips and an
   ordering escape found by the tests): attack them hardest.
2. **The walk against the code:** every VIR node kind that can stand in a contract (vir.h's `Expr::Kind`): is each
   walked with the right polarity or as a value, with no child skipped (an atom's place, count, offset; `Old`,
   `OldValue`, `Apply`, `Forall`, `ForallArg`, `Instance`, `Cond`, `ToBool`, `BoolToInt`, `Field`, `Deref`, `Convert`,
   `Index`, a `?:` of pointers)? Does `bool_core` peel anything that changes polarity?
3. **Escapes** (a program per escape, on `$S/frozen/p2/`; any that verifies a wrong claim is BLOCKING): the session 8
   probes (`pc*.c`, `e1` to `e6`); the chain rule across two `ensures` clauses and through polarity
   (`!(r != a || r != b)`, `!(r != a) && !(r != b)`, a `?:` whose arms each conjoin two designations); the same-root
   exception (`p <= r && r <= p + i` with `i` a parameter; `p + i` vs `old(p) + j`; a "same root" through a pointer
   local or a member that is not one; `r == p && r == p + 1`); a frame tie whose two sides read different objects
   (`a->b->x == old(a->b->x)` where the function re-points `a->b`; `P == old(P) && P == q`; a tie inside a VALUE
   position); orderings (lone, bridge, value, mixed with `==`, the mirror's `!(a < b)`); a designation whose
   "input" is not one (a post-state read through a place owned only by an `ensures` atom, a guarded `owns`, an
   `owns_range` covering the cell, a member path through an owned pointer to another owned cell); a stated operand that
   is not bare (`p + i` beside a range); equality without `==`/`!=` (`<=` both ways, `p - q == 0`, integer casts); a
   `pure` function or a getter or a predicate instance that compares; the not_invalidating marker's spliced equalities
   on a bodiless function (`Clause::added`); a vlibc routine's contract and the platform allocation views (unchanged
   and sound?); a function declared twice, once with a body (is the trusted copy walked?); C++ spellings
   (`cerastes::`, references, `nullptr`, `this`); a `requires` mirror escape (`requires(!(a == b))`, a guard).
4. **Byte identity:** the rule only refuses: confirm from the code that it writes nothing into the Viper of an
   accepted program, and read the regeneration's report (`$S/edg-backend-base-report-2.md`) if it is there.
5. **The two rewritten tests** (`tests/memory/old_loop_entry_given_plain.c`, `negative/old_loop_entry_given_equal.c`):
   do they keep their verdict and their cause, and is the designation they now use sound?
6. Anything in the record's text or the pages (`annotations.adoc` "Pointers compared in a contract without a body",
   `error-messages.adoc`'s `pointer-comparison` parenthesis, `memory.adoc`'s contract bullet) that is not true of the
   code.
Report: verdict, blocking items (each with the program), should-fix items, what you did not check.
