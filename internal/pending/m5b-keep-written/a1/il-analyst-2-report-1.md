# il-analyst-2, report 1 (M5b keep-written, half A, a1, A0): table T-C

## Outcome
T-C is written: `S/tables/tc.md` (part 1 by grammar form; part 2 all 995 + 172 lines of the two compiler lists; part 3 M9; edits E1 to E21, E14 void). **M9 can be built** by the plan's condition: 8 places (4 comparisons, 3 birth stamps, the implicit carry), under 12; with the stamps of item 1 no written literal was lost in any probe on the pin.

## For the orchestrator (rule text and expectations; section 0 of tc.md has the evidence)
1. **M9 as written loses the mark on every string literal, `nullptr` and `__null`** (their constants have no position: `literals.c:2517`, `make_zero_operand`), not only on joined strings. Text needed: their birth sites give the constant the operand's four coordinates.
2. **M9's paren widening changes IL positions** of every parenthesized literal inside an expression, bound or template argument (`#define N (16)`), so T-I's "no file of Commit 2's tree" fails as stated. Either T-I strips the position lines too, or M9 keeps the range in `an_operand` (catches less). I would strip the lines and keep the plan's condition.
3. **M5's list lacks:** automatic-storage compound literal `(int){5}` and `__extension__` (M9 sees neither), statement expression, `__builtin_addressof`, a member/element/`*p` read of a constant. The value equals the literal's in each, so no wrong value found. I would add them and clear (E9, E16).
4. **F6 (il-analyst's T-O) holds from this side:** M5's clear at the name leaves an unconverted enumerator use bare; it needs T-O's expression.
5. Two implementation traps that would verify wrong programs: set the field on the operand's constant, never on `const_for_curr_token` (`__func__` reuses it, `expr.c:43005`); clear at `decl_spec.c:6037`, else `B` in `{A = 1, B}` keeps A's mark.

## What the table rests on
- [run] pin probes (`S/il-analyst-2/probes/`): IL display summaries, gdb prints of operand and constant positions, and a gdb trace: every explicit cast form tried (C style, static, reinterpret, const, `T(e)`, `T{e}`) passes `type_change_constant_full` with `is_implicit_cast` FALSE, while `{}` and `int x{5}` do not. So one clear there covers the casts, and `int{}` keeps value 2. `dynamic_cast` and GNU `<? >?` not probed; structured bindings UNCLEAR.
- [read] nearly all verdicts of part 2 and all edits; nothing was built with a field. In-place value changes are in no compiler list: Audit M should search writes of `integer_value`, `float_value`, `type` itself.

## Counsel
0 of 3 used.

## Files and cleanup
`S/tables/tc.md`; `S/il-analyst-2/` (`classify.py`, `writes.py` regenerate part 2 from the lists; `probes/`); `S/il-analyst-2-state.md`. Nothing of mine is running; no source file changed; my export of the pin's `src` and my scratch IL files are removed (`probes/ctx.py` needs a source tree given to it). One cleanup command was refused by the harness's safety check (an `rm` on a shell variable); I reissued it with literal paths, as the check advises.
