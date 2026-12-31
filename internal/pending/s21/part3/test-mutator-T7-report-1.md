# T7: tests of record 0087 item 7. r4 was not there at hand-back: the harness run on r4 is NOT done

Written (add -N): 24 verified + 29 must-fail, `tests/memory[/negative]/loop_atom_read_*.c`. Generator
`S/test-mutator-T7/gen.py`, list `list.txt`. No existing test edited.

## Outcomes (both modes; native-ok on the positives)
- **48 pass on r2.** 1 fails: `peek_alias.c` (permission @L23, "does not hold before that atom"; base verified);
  left as it is, as you said, with `_freed` (@L25, passes).
- **4 not run on r2 or r4** (audit R S1): `dangling_owner`, `_two_clauses`, `dangling_global` (base, c23: permission
  at the `while`, as expected), `dangling_owner_f5` (base exit 2; its line is from the record only). Right twins:
  `two_atom_owner`, `null_owner` (your e02_ok, e11_null_ok, without the C++20 warning 550).
- z01: `live_after_block` / `owns_after_block` `_false_alarm`; twins `live_alone`, `block_after_block`.
- `back_edge_freed` @ the loop body's closing brace. I had pre-registered the clause.
- Lost and pinned: `order`, `order_iteration` (row at the END of an iteration only; base verified), `written_owns`,
  `owns_after_block`, `live_after_block`.

## Tell the record / the page
1. With `&w` standing, `owns_block(w->peek)` by name is exit 2 (base and r2; peek is not `owning`). Item 7's way out
   "the owner's own name (`w->peek`)" does not hold for `owns_block` there. It does without `&w`.
2. The alias in a guard only, `(*pw)->n == 1 || .. owns_block(q)`, is lost on r2 too (base verified; `w->n` verifies).
   `scratch/d_guard_alias.c`, not pinned: run it on r4 with `peek_alias`.
3. `written_owns`: `owns_block(w)` first is exit 2 (r2); the way out is `owns_block(q)` (`owner_guard.c`).
4. "Write the other atom first" works only where the structure has an `owning` member (as item 7 says).

## Left out (same rule, same shape)
g5 (= owner_guard_freed), g6_plain_v (= two_owners_freed), g8_plain_v (= member_range_freed), g9 (=
range_guard_local), k3m (= held_twice), k5 and k8e (same read row as peek_alias_freed, which is k8d), k7 (owns through
an owner, as peek_owns_freed = k8b), the analyst's four `*_dangling` (the S1 tests), a true k8b (lost, as
written_owns).

## Also run
- Contracts sweep, 24 positives: L1 24 same; L2 16 same, 8 refused (const value parameter); 0 different.
- `--check-headers`: whole tree ok; the 53 again after the last edits.
- F5 list on r2: 10 `reject_*` + doc example pass (local). Its lane run `r2-t7t5` I stopped at your message: 10
  done, 0 fail (tests in flight finishing). `written_atom_member*` not run.
- Last edits (order, order_false_alarm, order_iteration, guard_off_null, _freed): run locally on r2, pass.
- No mutants, no check.sh. No counsel call.

## For r4 (102 files: list.txt + F5's list + written_atom_member*; doc example local)
    W=.../worktrees/s21; S=$W/build/s21/s2
    OUT=$S/test-mutator-T7/runs $S/tools/lane_tests.sh r4 $W $S/test-mutator-T7/r4.list 4
Expected: all pass; if `loop_atom_read_peek_alias.c` fails, the decision is yours. The F5 part is slow on a loaded
box (long tests took 11 to 13 min each at load 75).
