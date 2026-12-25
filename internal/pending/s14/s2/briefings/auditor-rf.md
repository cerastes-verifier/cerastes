# Re-read RF (Opus, 25 minutes): the fixes after Audit F

You are the soundness-auditor, a fresh instance. Read `$S/briefings/common.md` (you spawn no agent); record 0077 items 2, 6, 11; `$S/audit-f/report.md` findings 1 and 2; `$S/il-analyst-l-c-report-1.md`; `$S/edg-backend-b-report-2.md`; questions 1423 and 1424 in `$W/internal/questions.md`.
**What is read, and nothing else:** `git -C $W diff 6db6bb40ee <f2> -- src include` (my message has f2): `guarded_conjunct` and the backstop in `src/vir/lower.cpp`, `keeps_split` in `src/backend/encode.cpp`, the four self-test cases. **You write** under `$S/audit-rf/` only. **Share:** 2 verifier runs at a time through `$S/tools/memrun`.
1. Is each new spelling of a guarded conjunct equivalent to the guard's meaning, on both sides of the wand and in the give-back's row (`pg_` form), in every nesting of `&&`, `||`, `?:`, `!` (a weaker conjunct on the right side, or a stronger one lost on the left, would let a wrong fact or an overflow through)? Generate 20 clauses with a guard that matters (an overflow only where the guard holds, and one only where it does not) and run them.
2. The order of the conjuncts: is every partial term still under what makes it defined?
3. Does the reader's refusal of question 1424 let one of its seven operators through (a nested conversion, `?:`, a parenthesis, a constant that folds)?
4. Can the backstop's `internal_error` fire on a correct program that the reader accepts?
**Report:** `$S/audit-rf/report.md`, verdict first; at most 20 lines handed back.
