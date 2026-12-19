# il-analyst-m report 1 (M4.6 session 7, Part M, design phase)

Outcome: design done, `$S/design-m-vir.md` (all seven brief items; [R]/[I] marked). No edit of `src/`, no process left running. Waiting for `$S/go-m.md`.

## The design in six lines
1. The entry holds `argv[0 .. argc]` as the generic read-range place of a `requires reads_range(argv, argc + 1)`: the encoder calls one new `Builder::give_entry_args(f, loc)` (before `set_entry`) which adds that one synthetic clause; the entry prints no `requires` row and no ghost-amount formal; the amount is a Perm local `amt_0 := write / 2` assigned right after `program_start(p_argc__0, p_argv__1)`.
2. `program_start(p_argc__0: Int, p_argv__1: Ref)`: 13 `ensures` rows (S61's text), the last rows of the method; `ARGV_LIVE` only in row 13; the prelude line is the first function line after `lvloc`, printed only with this entry.
3. Disjunct `|| ARGV_LIVE(block_of(X))` at the two builders of a pointer's use row (`ptr_use` lower.cpp:7427, `struct_ptr_uses` 19912, the only two callers of `global_live_disjunct`), in the entry's body only.
4. No loop invariant prints `ARGV_LIVE` (spike v2), so the lint's L-a is moot.
5. `check.cpp` `entry()` (1274): positive identification of the two entry forms (no parameters; or `(int, char **)` with exactly the one clause, no ensures atom, no `argv` in ensures).
6. Byte-identity of every other program: all edits under `prog_.entry_has_args()`; proof = self-test directory diff (frozen base vs new) + regen corpus `vprdiff` + lint + format.

## Evidence (Silicon, 4 s each, `$S/il-analyst-m/p2/*.out`)
v0 S61 fixture verifies 3.59 s; v1 (local `amt_0 := write / 2`, loops over `amt_0`) verifies; v2 (v1 without the ARGV_LIVE invariant) verifies; v3 (v2 without the disjunct) fails at the use row; v4 (assert write on argv[0]'s cell) fails; v6 (v2 + a call lending `write / 4` to a helper holding `reads_range(argv, argc + 1)`) verifies in main, errors only inside the helper's own load row/loop. `p1/count.vpr` (the generic lowering of a non-entry function with the same atom) has S61's loop text. `p3`: today every use of `argv` fails in the base (lifetime, null-dereference, permission).

## Decisions I need
- **D1 (scope of the use row).** Wide (my design): the disjunct in every use row of the entry's body (a local `s = argv[0]; s != NULL` passes; `argv[0][0]` fails two rows, `out-of-bounds` + `permission`, as test-mutator pre-registered) versus narrow (only a direct load; `argv[0][0]` also fails `lifetime`; `s != NULL` fails). Recommendation: wide. Sound by the record's block-based argument.
- **D2 (a form not in the plan).** An `ensures` of `main` that names `argv` is refused (C line, pinned, home M8; check.cpp backstop): deviation to report. `ensures` over `argc` and the result stay.
- **D3 (mismatch with `design-m-encoder.md`, which prefers lowering to make the atom).** The Builder must: `lower_program` takes `const Program&` (lower.h:84) and every consumer reads `requires_`. One extra encoder line; the encoder's reasons (a)-(c) are kept by check.cpp refusing every ensures atom of the entry and by one row builder.

## For the lint-owner (answers to its ALIGN 1-8; design-m-vir.md 4.1)
Declaration right after `lvloc`; formals = the entry's own; 13 rows last; call first then `amt_0 := write / 2` then copies; disjunct in the entry body only; loops name the Perm **local** `amt_0` (no literal `write / 2`; the base lint must accept a local `amt_<k>` as a place amount: if costly I can substitute the literal at 9 sites, say so before the go file); order `perm || globals || ARGV_LIVE`; any operand identifier X.

## For the auditor
Section 3 lists each consumer of "this block is live"; the one new note is 3.6: an `argv` group at `write / 2` beside literal groups at `write / (L + 1)` — aliasing is never provable so no store becomes provable, but the literal item's inequality `L / (L + 1) < write` no longer covers a unit with literals and this entry.

## Files (code phase)
`src/vir/vir.h`, `vir.cpp`, `check.cpp`, `lower.cpp`, `lowered.h`; `src/viper/prelude.{h,cpp}`, `emit.cpp`, `selftest.cpp`, new `src/viper/selftest_cases71.inc` (orchestrator: `git add -N`).
