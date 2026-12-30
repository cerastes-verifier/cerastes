# Brief for the advisor (Fable): the read of record 0086 before it is filed

**Session:** S19 session 1 (Repairs at calls), branch `s19`, worktree W = /home/matt/Documents/cerastes/cerastes/.claude/worktrees/s19, S = $W/build/s19/s1. **Plan:** `$W/.claude/plans/m4-8-c-parity-close-out.md`, §3 (approved by the owner on 2026-12-29; §2 the rules of the row).
**Kind of call:** the design read that the plan names (Fable call 1 of 2). No code is written; the record is filed after your read (invariant 6). **Your report:** `$S/advisor-report-1.md` as well as the hand-back (if you cannot write it, hand it back whole).

**Read:** `$S/record-0086-draft.md` (the whole text). Evidence: `$S/il-analyst-C-report-1.md` and `-2.md` (table T-A, hand-edited Viper, C23 only), `$S/il-analyst-Q-report-1.md` (design of Part B), `$S/il-analyst-Q2-state.md` (its later measurements), the programs under `$S/t-a/` and `$S/q-probes/`.
Code of the base: `src/vir/lower.cpp` `call_atoms` 22803 to 24573 (the amounts from 24055, the sum row 24516), the call 24765 to 25055, `binary` 22431 and 22505, `do_once` 39929, `annotation()` 28147, `fq_base_formals` 17795; `src/backend/encode.cpp` 20601, 21590, 37932; `src/vir/check.cpp` 8622.

**The questions**
1. **Does any rule text let a wrong program verify?** Items 1 to 5 (names, minima, caps, dropped terms), 6 (bound arguments), 8 (positions, above all (b), the left of `||`, and a guard that reads memory), 9 (the rows of a `do … while (0)`). What would have to be added to a "Sound because"?
2. **Item 4's guarded cap**, `min(m, (none < o) ? o : write)`, replaces the plan's case split, which T-A showed to refuse a right program. Is the replacement right, also where `o` is unconstrained, where the call that gives the pointer stands in a loop, and where two calls give the pointer its value? *Options:* (a) the guarded term (recommended: measured, an expression, no branch); (b) a ghost share local assigned beside each pointer assignment (`capS`, verified too; new statements outside the call); (c) no cap for a reassigned pointer (exit 3 stays for `g = get(); if (c) g = get();`).
3. **Item 3's reach:** cells and ranges (recommended; report 2 shows an ordinary program that only the cell cap mends; about 1,460 files change), or ranges only (668 files, that program stays exit 3). The files a cap touches will be run through Silicon, because text cannot show a refusal. Is there a right program that a cap can refuse which this misses?
4. **Item 9** changes existing Viper where the plan expected none (question 2221): fixed here (recommended: (c) needs the rows, stricter only), or a refusal of `pure` applications there. Agree?
5. **Item 11 (the lint):** is there a wrong amount that the described rules would accept?
6. Anything in the plan's §3 that the record leaves out or changes without saying so.

None of these blocks other work but the filing; the filing blocks all code. Say first: file as it is, file with these changes (word for word where you can), or do not file.
**State log:** `$S/orchestrator-state.md`.
