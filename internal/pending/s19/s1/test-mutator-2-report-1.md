# test-mutator-2, report 1: the drafts of Parts A and B, and the rest of table T-0 (S19 session 1)

**Outcome: the drafts of both parts stand in `build/s19/s1/tests-a/` and `tests-b/`; nothing is in `tests/`.** Every draft passes the EDG front end on the base with no error or warning in either mode (the base's refusals are cerastes diagnostics), every `native-ok` one compiles with gcc and clang (`-Wall -Wextra -Werror`, C23 and C++20), and no `run_tests.py` ran. **Lines and categories of every twin marked other than Y are predictions**, to be judged on the part's build; so is every "verified" not marked Y.

Base column: Y = gives the expected outcome now; N3 = exit 3; Nr = refused (the position is not open yet); - = not run (large programs, left for Part A's build). Runs: lane `tm2-a2`, `tm2-a3`, `tm2-b1` to `b3` (`lane-runs/`); regenerate Part B with `python3 $S/tm/genb.py && python3 $S/tm/lines.py` (after `rm -rf $S/tests-b/*; mkdir -p $S/tests-b/negative`).

**tests-a/** (twins in `negative/`)

| Positive (verified) | Pins | Base | Twins: suffix, expected, base |
|---|---|---|---|
| call_lend_repeated | item 1: calls in turn, loop, nested | Y | freed permission L72 Y |
| call_ten_pushes | item 1: ten calls, local list | - | count check L72 - |
| call_ten_pushes_param | items 1+3: ten calls, list rooted at a parameter | - | count postcondition L60 - |
| call_lend_struct_eight | item 2: eight members lent whole | - | missing permission L60 - |
| call_lend_range_local | item 3, E19: range beside locals | N3 | kept permission L21 N3 |
| call_lend_range_empty | item 3: empty-able parameter range beside a local | N3 | borrowed permission L18 Y; more permission L22 N3 |
| call_lend_local_range_cell | item 3: local range before a parameter cell | N3 | borrowed permission L18 Y; kept permission L20 N3 |
| call_lend_param_atoms | items 1+3: two atoms one object; write after a kept share | Y | kept_local permission L43 Y; kept_parameter permission L52 Y; read_member permission L34 Y |
| call_two_given_results | item 4: E20, E3 | - | destroyed_twice permission L46 N3 |
| call_lend_two_paths | item 4: one of two paths; copy of a result | N3 | borrowed permission L22 Y; copy_twice permission L31 N3; given_twice permission L23 N3 |
| call_static_locals_hooked | item 5: C3 | - | one_global permission L65 -; same_global permission L67 - |

**tests-b/** (twins in `negative/`)

| Positive (verified) | Pins | Base | Twins: suffix, expected, base |
|---|---|---|---|
| forall_call_argument | item 6: E7, g(a,3) and g(a+1,2) | N3 | negative_element precondition L33 N3; past permission L40 N3 |
| forall_pure_first_way | item 7: way out, four argument kinds | Y | wrong check L21 Y |
| forall_pure_first_loop | item 7: loop invariant stays | Y | wrong precondition L27 Y |
| forall_or_right_check | 8a: right of ||, check | Nr | false check L18 Nr; guard check L29 Nr; past out-of-bounds L18 Nr |
| forall_arm_check | 8a: arm, check | Nr | false check L18 Nr; guard check L29 Nr; past out-of-bounds L18 Nr |
| forall_or_right_invariant | 8a: right of ||, invariant, search loop | Nr | false invariant-preserved L19 Nr; missed invariant-preserved L35 Nr; past permission L35 Nr |
| forall_arm_invariant | 8a: arm, invariant | Nr | false invariant-preserved L19 Nr; past out-of-bounds L19 Nr |
| forall_left_of_or | 8b: left of ||: contract, check, invariant | Nr | caller precondition L25 Nr; invariant_false invariant-preserved L43 Nr; right_row division-by-zero L33 Nr; unframed out-of-bounds L33 Nr |
| forall_left_of_or_pure | 8b: pure ensures | Nr | wrong postcondition L20 Nr |
| forall_do_while | 8c: do-while invariant | Nr | false invariant-entry L18 Nr; guard invariant-entry L29 Nr; past permission L18 Nr |
| forall_guard_reads | 8: guard that reads memory | Nr | range permission L18 Nr; unframed permission L18 Nr |
| do_while_pure_read | item 9 | Y | dangling lifetime L25 N3 |

Refusal pins of Part B (`negative/forall_reject_*`, expected `rejected cerastes-unsupported_annotation`, suffix, line, base): cast_or L17 Y; condition_check L17 Y; condition_invariant L18 Y; double_not_check L17 Y; not_or_check L17 Y; not_or_requires L15 Y; or_atom L15 Y; or_forall_check L17 Y; or_forall_contract L15 Y; or_instance L21 Y; pure_first_do_while L24 N3; pure_first_global L26 N3; pure_first_local_array L24 N3; pure_first_parameter L24 N3; pure_first_pointer_local L25 N3; pure_requires_arm L15 N3; pure_requires_left_of_or L15 Y; pure_requires_or_right L15 N3.

## The six flips (none changed)
Five would verify in every mode they list once the position is open, so each moves to `tests/memory/`, holding the draft of the same name (the pin's program plus more): `or_right_check` -> `forall_or_right_check`, `or_right_invariant` -> `forall_or_right_invariant`, `arm_check` -> `forall_arm_check`, `arm_invariant` -> `forall_arm_invariant`, `left_of_or` -> `forall_left_of_or`. `do_while_invariant` does not verify (its `requires` has no quantifier: `invariant-entry`), so it is deleted; `forall_do_while` and `forall_do_while_false` (the pin's case) hold the form.

## To decide or check on the build
1. **Line of item 7's refusal.** I expect the `check` or invariant line. The base's internal error stands at the pure function's `requires` line (11). If the build refuses there, the record's "its line" needs the orchestrator's reading; I change no line to fit without that.
2. **The way out of item 7 cannot be written inside the `pure` function:** `requires(a[0] == v && cerastes_forall(.., v))` is refused by the base (a value clause that reads memory in a `pure` `requires`, record 0062 item 3). The draft's way out drops the application: `check(s[0] == 0)` and a direct quantifier. The page should say that.
3. **A range atom's guard cannot read memory,** so the guard pair ties `*p == flag` and guards the atom by `flag`.
4. **Categories least sure:** `out-of-bounds` or `permission` for a quantifier that reads past (`*_past`, also `forall_call_argument_past`).
5. Changed from my predecessor's Part A drafts: `call_lend_repeated_freed` is `permission`, not `lifetime` (measured on the base, both modes); `call_static_locals_hooked*` read `n` through `note(n)` (C++20 warned "set but never used"), so their lines moved and the base figures of report 1 are of the old text; `(void)` uses added for native builds.
6. Not done: time limits and `tests/long/` placement (need the parts' builds); no doc example.

## Table T-0, the rest (base, C++20; the C23 column is report 1's; jobs `tm-t0-cost20`, `tm-t0-e2m`; box loaded)
| Entry | Program | C++20 |
|---|---|---|
| C4 | `i01_owning_both_correct.c`, `four_outputs_no_verdict.c` | no verdict (300 s; 9.1, 5.0 GB) |
| C11 | `w4_pass` / `w4_wrong` / `w4_unwritten` / `w4_writes_only` | 0 in 16 s / 1 `check` in 43 s / 1 `uninitialized` in 34 s / 0 in 12 s |
| C11 | `w8_pure_only` / `w8_writes_only` / `w8_nocheck` | 0 in 5 s / 0 in 211 s / 0 in 230 s |
| C11 | `w8_pass`, `w8_wrong`, `w8_unwritten` | no verdict |
| C12 | `call_struct3_keep_R` / `_Wa` | 0 in 26 s / 1 `check` L34 in 36 s (C23: no verdict) |
| C13 | `l1.c` | 1 in 164 s: `overflow` L17, `postcondition` L20 |
| C13 | `s1h.c`, `z01_two_members.c` | no verdict |
| C14 | `pf5.c` | no verdict |
| E2 | `e2_48_right` / `_wrong` (C23) | 0 in 155 s / 1 in 159 s |

**`l1.c`** (by reading, not measured further): the program is right (`n == 1`, each step writes `X - X`, so it returns 0). The `postcondition` error is honest: `x` is written through `p` and the invariant does not say `x == 0`. The `overflow` error looks false: every element of the `const` aggregates is small, and their values at the index `j` are not known in the loop.

`tm-t0-ctl`: the `call_static_locals_hooked` pair is "not measured (memory)" at 8 GB in both modes, as report 1 said.

No counsel call. New helpers: `tools/tm_native.sh` (native check), `tools/tm_fe.sh` (base front end and encoder, no Silicon).
