# Viper of the quantifier's positions of record 0086

The lowering's own text (`--cerastes_verify_selftest=silicon_timeout --keep-vpr`, S19 session 2's build), read by
`QuantifierPositionTests` of `scripts/test_lint_viper.py` and by the `fq-pos-*` classes of `scripts/test_lint_mutate.py`.
The map beside each file names its C++ source by base name.

| File | What it holds |
|---|---|
| `inv_arms`, `inv_and_under_or`, `inv_member_arm`, `inv_heap_guard` | loop invariants: arms, `&&` under `||`, a member array under an arm, a guard that reads memory |
| `check_arms`, `check_member_or`, `check_heap_guard`, `check_pure_guard` | the same in a `check`, and a `pure` function as the guard |
| `pure_ensures_left` | a quantifier on the left of `||` in a `pure` function's `ensures` |
| `app_loop_invariant` | a loop invariant that applies a `pure` function with a quantified `requires` |
| `app_loop_first_cell` | `tests/memory/forall_pure_first_loop.c` (C23): the clause also reads `a[0]` |
| `app_member_call` | `tests/memory/forall_call_member_argument.c` (C23): two calls of one expression, member arrays |
| `check_member_guard`, `loop_member_guard`, `loop_plain_guard`, `check_left_reads`, `check_guard_flag` | S19 audit QL: claims under a guard whose element rows carry it; a `pure` read on the right of a left quantifier; a guard that reads a pointer |
| `pure_ensures_old_two`, `pure_ensures_two_values` | two quantified `ensures` of a `pure` function; a `requires` with two value conjuncts |
| `do_once_guard` | `tests/memory/forall_do_while.c` (C23): the invariant of a `do ... while (0)` under a guard |
