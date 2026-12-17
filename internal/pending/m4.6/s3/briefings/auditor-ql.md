# Soundness re-read QL: the Viper lint's two changes of M4.6 session 3, scoped, 45 minutes

You are the soundness-auditor of cerastes M4.6 session 3. You read and probe; you never edit any repository file, and
you never call the advisor. **Write your full report to `build/m4.6/s3/auditor-ql/report.md`** (scratch only under
`build/m4.6/s3/auditor-ql/`), and hand back only the verdict line (PASS, or BLOCKING with the count), the blocking
list and the report's path. Machine share: 1 (every lint with `CERASTES_JOBS=1`).

**Why the lint matters.** `scripts/lint_viper.py` (record 0067) positively identifies every row the encoder emits, so
that a lowering bug that drops or regroups a row (a soundness bug Silicon cannot see) is caught: a lint that admits a
shape the lowering must never print is a hole. The oracle is the base lint, `git show 31ca9b27:scripts/lint_viper.py`.

**The diff:** `git diff refs/tmp/m4.6-s3-q2 refs/tmp/m4.6-s3-ql1 -- scripts/` in
`/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6` (`lint_viper.py` +89 lines; tests and fixtures).
Two changes:
1. **The string-call rule's full-expression relaxation** (`_foreign_call_ok`, `_string_call_problem`,
   `_string_call_follows`; record 0075 item 7's "As built" bullet *The lint (item 18)* and Audit BL's guarantees,
   `internal/pending/m4.6/s2/auditor-report-4.md`, `-6.md` should-fix 2; the lint-owner's
   `build/m4.6/s3/lint-owner-report-1.md`): a string call's rows may now have other calls' complete row groups and
   call lines (`t__<k> := name(args)`, bare `name(args)`) between them and the call, if those name neither the ghost
   nor the pointer. The wording changed from "no call between" to "no call naming the ghost or pointer between" (the
   lint-owner argues it fails closed: Silicon checks the callee's `requires` at the string call). Attack: can a
   foreign call between the ghost's binding and the string call change what the ghost means (the heap the ghost was
   computed from: a call that writes the array the ghost measured, a call whose argument aliases the pointer through
   another temporary), so that the rows NEW-T/NEW-N describe a stale array and a wrong program verifies? Is every
   guarantee of Audit BL still enforced for the string call itself?
2. **The negated quantifier's rule** (`negated_ensures_problem`, `lint_negated_quantifiers`; record 0075 item 14's block
   "The negated quantifier, as designed": `!(forall` printed on one kind of line only, a `pf_` function's `ensures`;
   `build/m4.6/s3/lint-owner-report-2.md`): attack it with the text moved anywhere else, a guard that holds what it may
   not, a different quantifier shape.
Emitted Viper to lint: `build/m4.6/s3/q/vpr`, `build/m4.6/s3/q2/vpr`, `build/m4.6/s3/q2/selftest`, the base
`build/m4.6/s3/base/vpr`. Each blocking item: a hand-written Viper program the new lint admits that the lowering
must never print, where the difference could hide a wrong verification. Should-fix: the rest that matters.
