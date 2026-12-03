# test-mutator report 9 (Part B's twins, Part B re-checked against record 0065 item 6 as amended), M4.5e2 session 1, 2026-12-02
Base b1344a78. **No test was run through the verifier.** Every row was written into its file before any run. Ran: `run_tests.py --check-headers tests/memory` (local, static): **3402 of 3402 headers ok**; `rt.cross_file_problems()` now lists **nothing** (the seven Part B positives have their error twins). The generator is build/m4.5e2/mk_partb_twins.py.USED-DO-NOT-RERUN (never run again; it read ptr_step_value_wrong.c's functions and each `@ L<n>` was recomputed from its `// <- here` marker).

## (1) Part B's twins: one negative per positive, one function per expected error
I split ptr_step_value_wrong.c's wrong-value functions (they existed for every target) into per-positive files and added a loop twin; every row is `error postcondition` at the function's `return`, both modes.
| twin file (negative/) | names | functions and rows |
|---|---|---|
| ptr_step_cell_wrong.c | ptr_step_cell.c | `pp_wrong` (`(*pp)++`, claims `*q == 3`) @ L16; `taken_wrong` (`q++` with `&q` taken) @ L26 |
| ptr_step_element_wrong.c | ptr_step_element.c | `element_wrong` (`ps[1]++`) @ L16 |
| ptr_step_global_wrong.c | ptr_step_global.c | `global_wrong` (`gp++`, claims `garr[0]`, the value is `garr[1]`) @ L18 |
| ptr_step_loop_wrong.c (new) | ptr_step_loop.c | `walk_wrong`: the positive's walking loop (invariants `0 <= i <= n` and `q == &a[i]`, unchanged) returning `i` against `r == n + 1` @ L22 |
| ptr_step_member_wrong.c | ptr_step_member.c | `ps_wrong` (`ps->p++`) @ L20; `s_wrong` (`s.p++`) @ L30 |
| ptr_step_param_wrong.c | ptr_step_param.c | `param_wrong` (`p++`, claims `p[0]`, reads `p[1]`) @ L14 |
| ptr_step_store_wrong.c | ptr_step_store.c | `fill_wrong` (`*p++ = v` twice, claims `p[1] == 9`) @ L16; `copy_wrong` (`*q++ = *p++`, claims `r == 4`, it is 3) @ L28 |
| ptr_step_value_wrong.c (kept, shrunk to the local target) | ptr_step_local.c | the eight functions `inc_post_wrong` @ L21, `inc_pre_wrong` @ L30, `dec_post_wrong` @ L39, `dec_pre_wrong` @ L48, `add_wrong` @ L57, `sub_wrong` @ L66, `post_value_wrong` @ L75, `pre_value_wrong` @ L84 |
The loop twin is a wrong-value claim, not a dropped invariant: dropping `q == &a[i]` would leave `q` free in the body, so `q++` would draw its own bound/null/lifetime rows and the file would hold several errors for one function.

## (2) Part B re-checked against record 0065 item 6 as amended (read; nothing run)
- **Stepped owner reports `leak`:** negative/ptr_step_owning.c is `error leak @ L17` since report 8 (record item 6: the ending row comes first, one fault, one report; il-analyst-3's finding). Its Pins says so. The twin is owning_local_free.c, unchanged.
- **Row pointers' `m++`/`m += 1`:** the record (item 1 row 4, question 479) lists the update on a row pointer as rejected at its C line. negative/ptr_step_reject_pointee.c (c23, c++20, twin ptr_step_local.c) now holds four rows, all `rejected cerastes-unsupported_expression`: `row_inc` `m++` @ L13, `row_add` `m += 1` @ L19, `row_dec` `m--` @ L25, `row_sub` `m -= 1` @ L31 (the last two are new; the Pins cites question 479). The record does say it now, so the earlier "not in the record in words" caveat is closed. No `void *` or function-pointer update can exist (declarations are rejected, a cast is not an lvalue), as report 6 said.
- **Marked locals under `--strict-init`:** negative/ptr_step_reject_strict_uninit.c matches the record word for word and is unchanged: the two parameters stepped and then passed on to a marked parameter (`stepped_must` @ L21 and `stepped_ref` @ L29, the pass-on `init(p)`) and the two marked locals whose step is the error at the update (`stepped_marked_local` `q++` @ L36, `stepped_marked_local_add` `q += 1` @ L45), all `uninit_ref_initialized`, `verify-options: --strict-init`, both modes.
- **`bool += p` (C++):** ptr_step_reject_bool.cpp, `unsupported_expression` @ L10, c++20: as the record.
- **Sequencing:** ptr_step_reject_unsequenced.c, `unsequenced_modification` @ L12, L18, L25, both modes: as the record (`*p++ = *p`, `p = p++`, `*q++ + *q`); the integer forms' compiler cells are the Pins' citation.
- **One defect found in ptr_step_bounds.c and fixed (new file):** `loop_past` stepped `q` past the array inside a loop whose body also steps `q` and `i` after the write; after the failing write Silicon continues (the `p[n]` pins show out-of-bounds and permission together), so the function would also have drawn `out-of-bounds` at `q++` and `invariant-preserved`, not the one registered row. It is now: the loop walks the whole array (`i < 2`, `q == &a[i]`), leaving `q` one past the end, and the write `*q = 7;` AFTER the loop is the one error: `error permission @ L147` (a plain `*q` one past the end keeps its rows, record item 3). Its other eleven `out-of-bounds` rows step once and return without using the stepped pointer: unchanged (@ L32 to L130).

## State
- No tracked file changed in this task (only untracked files of mine; tracked changes remain Flips A, tests/README.md, scripts/run_tests.py, scripts/test_run_tests.py from earlier reports).
- Part B is now 22 files: 8 positives (local, cell, element, global, loop, member, param, store), 14 negatives (bounds, owning, value_wrong, reject_bool, reject_pointee, reject_strict_uninit, reject_unsequenced, and the seven new `_wrong` files: cell, element, global, loop, member, param, store). Part B was 15; +7. Part A is 44.
- The staging pins reject_ptr_step_incdec.c and reject_ptr_step_compound.c (tracked) retire at Flips B, not touched.
- Waiting for your "joined build ready" (Part B's run, then Flips B and Flips P are yours to name).
First-run risks of this task: every `_wrong` twin assumes a single postcondition error per function (no neighbouring row); `row_dec`/`row_sub`; `loop_past`'s one `permission`.
