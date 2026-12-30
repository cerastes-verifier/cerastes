# il-analyst-F4d, report 1: F4's last step

## Outcome: repair taken, f4d frozen, targeted tests green, ready for audit. No library route to the hole. No stop.

## Rule text for record 0087 item 3 (as `S/frozen/f4d` has it)
A fill flag starts as before (record 0056 item 2), except that it starts `false` where all of this holds:
1. The site is the encoder's own, its pointee no structure and no array, its place a chain of one or more members (no load, no index) over a variable or global by name.
2. In the loop body's own list of statements (plain nested blocks opened; not the step), the last store by name into that member puts there a new block without a value: the value is a call of a **routine of the library** that returns such a block (`malloc`, `vlibc_malloc`), or a local of the body read from the same member of a structure variable of the body that got it from such a call earlier in the list (between: nothing but harmless statements and `free` of the site's own value).
3. After that store to the end of the iteration (step included) and in the loop's condition stand only declarations, assignments, stores by name, expression statements and checks; none writes the member or a structure around it, none stores through a pointer; a call only of a returning function with a verified body that calls nothing, has no resource in its contract and takes only integers and `bool`s.
Anything else keeps today's value (so does a user's wrapper of `malloc`).

## Changed against F4c
`gives_unfilled_block` requires `callee->vlibc_routine` (check.cpp refuses that mark on a function with a body); two comments; two tests.
**`s2/f4c/f4c.patch` was incomplete:** it lacks 11 new test files (the moved pin among them), never `add -N`ed. Use `s2/f4c/f4d.patch`.

## Library routes (C23; base f4c0 against the repaired code; `il-analyst-F4d/p/`)
| program | base -> new |
|---|---|
| `malloc(0)`, `4*sizeof(int)`, `sizeof(char)`, `aligned_alloc`, `realloc(NULL,..)`, union owner, nothrow `new` | rejected on base; front end, not rerun |
| counted `n*sizeof(int)` (n a parameter, 0, `requires n==0`), `char` `malloc(n)` | `permission` at the store ("an owner holds one object"), same Viper |
| counted, `requires n==1`; `malloc(sizeof(int)*1)` | `uninitialized`, same Viper (counted spellings keep today's value) |
| `calloc` | verified, same Viper |
| `calloc`, `free`, `malloc`, int stored | `uninitialized` (false alarm) -> verified (intended) |

So the owned block always has one cell; nothing needed narrowing.
A never-returning callee (dead path after it) is not writable: loops need a measure, backward `goto` is unsupported, `decreases *` does not parse. `vlibc_malloc`: not probed.

## Tests (new in the tree; C23 and C++20)
| test | base | f4d |
|---|---|---|
| `owning_field_loop_null_giver.c` (q01 as it is, `main`, native-ok) | verified (C23) | verified (f4c: uninitialized L28) |
| `negative/owning_field_loop_null_giver_unfilled.c` (giver returns `malloc`) | uninitialized L41 (C23) | uninitialized L41 |

## Checks on f4d
- `lane_tests.sh`, all `tests/memory{,/negative}/owning_field_loop_*.c`, both modes: **106/106 pass** (`il-analyst-F4d/runs/f4d-loops`).
- Regeneration (19989, missing 0): vs b1 **0 common files differ**, only the removed pin and the 13 new tests; vs f4c only the 2 new tests.
- VIR self-test 6238/2012, 0 problems, files identical to F4c's (Silicon on `lown_flag_*` not repeated).
- `lint_viper.py -j 1` on the 26 new `.vpr`: clean, 12 with `wef_0_0__0 := false`; it has no rule on `wef_` values (grep).
- `format.sh --check`, `run_tests.py --check-headers`: ok.
- `f4d.patch` on 288adb303d: applies, tree equals snapshot `refs/tmp/s21-s2-f4d` (af93e730). On W now: applies without `src/viper`.

## Not run
Audit/counsel programs again (by reading, only a user's giver can move, back to base); lint suites, mutation, refusal texts, check.sh; the join with F3. No counsel call.

## Join
As F4c (`selftest-append.inc`, `define_lown_flag_cases();`). Keep `s2/f4d-wt` while `frozen/f4d` is used.
Slip: `cerastes-vir-selftest --help` wrote a new `W/--help`; removed.
