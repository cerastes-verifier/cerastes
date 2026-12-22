# Two older limits of the Viper lint, found by four of Part B's tests (S11 session 1, 2026-12-22)

The four `.c` files here are the tests as first written. `scripts/lint_viper.py` refuses the Viper of each, so `check.sh` (which lints
every file the tests leave in `build/vpr`) would have been red; the tests in `tests/memory/` were reshaped instead. Nothing here is run.

| file | line of the `.vpr` (c23 and c++20) | rule that refuses it |
|---|---|---|
| `heap_loop_null_root_array_member.c`, `..._array_member_past_end.c` | 55: `f`'s `requires` for `(a == NULL \|\| cerastes_owns_block(a)) && ...`, `struct rec { int k; char name[8]; }` | "`forall` outside the shapes of decision 0059" |
| `heap_loop_null_root_beside_part_param.c`, `..._beside_part_param_wrong.c` | 42: `f`'s `requires` over `int *x` (`(p_x__0 == null) \|\| ...`), beside `struct buf *s` | "the rows of `p_x__0` ... are read under a structure type's table, and no type witness entry names `p_x__0`" (record 0064 item 17) |

- Not S11's text: the base binary (`frozen/base`, before Part A) emits the same lines from the same files, and the base lint refuses them.
- The verifier's verdicts are right: on Part B's binary (`frozen/b1`) all four verify or fail as their `expect:` lines say, in c23 and
  c++20.
- To reproduce: `cerastes verify <file> --keep-vpr`, then `python3 scripts/lint_viper.py <file>.vpr`.
