# il-analyst-P, briefing 1: the texts of the new row groups, by hand, timed (role name `il-analyst-p`; 60 minutes)

Read `$S/briefings/common.md` first. You own no source file: everything under `$S/il-analyst-p/`; the outcome in `$S/row-shapes.md`. **Share:** 2 verifier runs through `memrun`.

Why: in session 1 a correct text of the freeze cost three to six times Silicon's time with two and three arrays in one function; it was found after the code. So the rows of record 0078 item 6 are timed before their code.
1. Take the Viper of twins that verify today with MUTABLE objects (a scalar global whose address is lent to a `reads` parameter; a structure global with two scalars, a nested structure, an `int[8]` and a `char[8]` member; a `static` structure local in a function that `main` calls in a loop) and edit by hand: `program_start`, the holder's `requires` and `ensures`, the loop's rows at `write / 2`, all values stated.
2. For the structure compare (a) one conjunction per block and (b) one clause per permission, flag and value, as `read_only_group_rows` prints an array's. One, two and three such objects in one function, with one loop and two calls of holders. Median of three runs each; the mutable twin beside it.
3. For the shape you recommend, the wrong variants, each of which must fail at its own row: a store through `(int *)&K`; a store into a member through a pointer; a callee that keeps the share; a claimed wrong value; `assert false` at the end of `main`; the liveness row doubled (must not make `main` vacuous unseen: show what happens).
Hand back the texts, the table of times and anything over 60 s. A text that needs an `inhale` or an axiom is no answer: say so.

**The binary:** `$S/il-analyst-p/cerastes` is a copy of session 1's last build; it is good for the mutable twins' Viper and stays yours while edg-backend rebuilds. `. $W/build/env.sh` for Silicon and Z3. `$S/tools/memrun` comes from edg-backend within minutes: write the twins and the hand edits first, run nothing without it.
