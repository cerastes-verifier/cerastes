# Part M: the orchestrator's decisions on the three designs (M4.6 session 7, before the pre-code audit)

Designs: `design-m-vir.md` (il-analyst-m), `design-m-encoder.md` (edg-backend-m), `design-m-lint.md` (lint-owner-m).
These decisions are subject to the pre-code audit; go files follow it.

1. **D1, the scope of the disjunct: wide** (`design-m-vir.md` 2.2). `|| ARGV_LIVE(block_of(X))` in every use row of a
   pointer value in the entry's body (`ptr_use`, `struct_ptr_uses`, the two callers of `global_live_disjunct`), after
   the globals' disjuncts; in no other method. Item 17's argument is about the block (`ARGV_LIVE(b)` provable only for
   the argument strings' blocks), whichever pointer reaches it; the plan's tests need `s = argv[i]; s != NULL`. The
   record's "the load row of a loaded pointer" is amended to "the use row of a pointer value in the entry's body".
2. **D2, an `ensures` of `main` that names `argv`:** refused at its C line by the encoder (text edg-backend-m's),
   backstopped by `check.cpp`, pinned, home M8: a deviation. An `ensures` over `argc` and the result stays as today.
3. **D3, where the entry's read atom is built:** `Builder::give_entry_args(f, loc)` (`src/vir`, il-analyst's), called
   once by the encoder before `set_entry`; it appends exactly one synthetic `reads_range(argv, argc + 1)` clause to the
   entry's `requires_`; the entry prints no `requires` row (its rows come from `program_start`'s `ensures`).
   `check.cpp`'s `entry()` admits exactly that clause, field by field, and refuses every `ensures` atom of the entry
   and any mention of `argv` in its `ensures` (`design-m-vir.md` 5). A user's `requires` on `main` stays refused by the
   encoder before the clause is added.
4. **The amount:** the entry's place amount is a `Perm` local `amt_0`, declared `var amt_0: Perm`, assigned once,
   exactly `write / 2`, as the statement right after the call `program_start(p_argc, p_argv)` and before the parameter
   copies (`design-m-vir.md` 4.1 ALIGN 4 and 6). The lint pins it positively (declared once, assigned once, that text,
   that position, only in the entry of a program whose `program_start` has the two formals).
5. **`ARGV_LIVE` in loop invariants: none** (spike v2 verifies without it); the lint's sweep refuses it in any
   invariant. The 13 argument rows are the last rows of `program_start`; only row 13 states `ARGV_LIVE`; the
   declaration is the first function line after `lvloc`, printed only in a program with this entry.
6. **`argc < INT_MAX` is not given** (C23 does not exclude `argc == INT_MAX`; nothing beyond 5.1.2.3.2 (2) is assumed):
   `argc + 1` in a program overflows as any `int` sum may; the `reads_range(argv, argc + 1)` pin falls as `overflow`.
7. **Entry form** (`design-m-encoder.md` 1): the global-namespace, non-`static` `main` returning `int` with exactly
   (`int` [top-level `const`], `char **` / `char *argv[]` / `char **const` / typedefs of these), named or unnamed, no
   array bound, no marker, no default argument; anything else with parameters refused `unsupported_declaration`, a
   bodiless `main` with another list included; a parameterless `main` byte-identical. The forms refused beyond item
   17's list (array bound, default argument, marker on a parameter, C `static main` with parameters, non-`int` result)
   are deviations with home M8.
8. **The load row's category is `lifetime`** (the code's), not item 17's "(`permission`)": an expectation correction of
   the record's text.
9. **`design-m-lint.md`:** rules D (with the closed list of `domain Block`'s functions), P, E, B (wide: B3 drops), S
   (the token sweep: the soundness pin) stand; rule L becomes "never in an invariant" (S covers it); a rule for
   `amt_0` as in 4. The lint code starts after question 654's commit.
