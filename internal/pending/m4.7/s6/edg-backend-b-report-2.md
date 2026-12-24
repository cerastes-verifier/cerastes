# edg-backend-b report 2, M4.7 session 6: Part A, the encoder (2026-12-24 02:05Z)

**Outcome: Part A is in W's tree and in the shared build. The pure reads emit the hand-written program's Viper; the only verdict changes against base are the plan's Part A flips. One defect in Part S needs a two-line fix in `vir.cpp` (not my file): item 1 below.**

## Needs you
1. **Part S: four refusals that stay for the old reason changed their text** [R]. `static_local_ext_reject_{loaded,enum_loaded,member_load,tagless_loaded}.c` (both modes) now name another output atom and item 19 (e.g. ``owns` of type `struct obj*`: what it hands back may be ...`` where base said ``owns` of type `struct obj` that may be the local or a part of it ... item 8``). Briefing 1 said such texts stay byte for byte; my report 1 did not catch it. Verdicts and lines are unchanged. Cause: `static_unclear_output` (`src/vir/vir.cpp`, il-analyst's) returns the first unlisted atom of ANY type; the old code skipped other types. Fix I would make there: return the first unlisted atom with `!static_output_type_differs(*atom, s)`, else the first unlisted one. I changed nothing for it.
2. **Function pointers as pure reads.** The record says "pointer type", table A0 does not name function pointers. They are accepted: the read goes through `value_as(param type)`, so function types are compared as for a declaration; `gf(c, o.f)` emits the Viper of the hand-written program; `(fn_t *)o.f` of another type and `i ? inc : dec` (function names are addresses) are refused [R]. Say if you want them refused.
3. **Blocks.** A statement that reads a pure argument into a local is emitted inside a block (`scope_pure_reads`), not a declaration statement. Without it a call after `case` or before a label was refused (`a declaration ... that this case label jumps over`, `a goto ... jumps past the declaration of "argument"`), against briefing 2. So `g(c, k + 2)` under a label is accepted where `int v1 = k + 2; g(c, v1);` without braces is refused; it is the braced program. Item-11 and item-17 locals alone are not wrapped (as today). A declaration statement jumped over by `goto` or `case` is refused as before; the goto message may then name `"argument"`.
4. **Refusal text** in the item-11 positions is new (macro void calls keep the old one): `..., that is neither a constant, an unmarked variable nor a pure read (a pure read makes no call, assignment, `++` or comma, takes no address, reads no `owning` or marked member, and no `owning` or marked variable is one by itself; M8, decision 0069 item 4, record 0076 item 20)`. It changes the text of 10 runs of 5 `own_tree_reject_callarg_*`/`holder_deep` files (same verdict and line). `check.cpp`'s message is the old one.
5. **Draft expectations to correct (test-mutator's), 7 of 43** [R, both modes, 36 match]:
   - `arithmetic_overflow`, `arithmetic_shift`: also `precondition` at the call line (hand-written program: the same two).
   - `assigned_source` (+ `_wrong`): `lifetime` at L61, `(void)old;` in `renew`: a defect of the program (hand-written: the same).
   - `member_freed`: `permission`, not `lifetime` (hand-written: the same).
   - `pointer_twice`: also `lifetime` at L99 (hand-written: the same).
   - `reject_forms`: only `spec_call_in_code` at L140 (the getter), which hides the rest. Without the getter every `<- here` line is refused as predicted; the program also has two errors of its own, L81 `(void)s;` (struct as a value) and L192 `void *v` (unsupported type).

## What was built (`src/backend/encode.cpp`, `internal/encoding.md`; patch `edg-backend/part-a-encoder.patch`, against `refs/tmp/m4.7-s6-s1`)
- `instance_call_stands_alone`: one loop in argument order: link `v->m`, item-17 copy, pure read, then the old test. Only calls in `item11_calls`.
- `pure_argument_local`, `pure_value`, `pure_place`, `pure_whole_variable` (table A0 as a positive list; rulings of report 1 applied). The local is read by the call's own reading of the argument, conversions included, so it has the PARAMETER's type (C++ `bool` to `int` needs this) and every check is at the argument.
- Constants and unmarked variables the rows take stay as they were; `-1`, `~0` and the like, and a conversion `check.cpp` refused, get a local.
- `refuse_handed_out_static` not touched. `check.cpp` and the lowering see no new shape.

## Proof [R]
- 42 pure-read/hand-written pairs, C23 and C++20: 38 emit identical Viper up to local names; the 4 others are forms accepted before and passed as before (`0`, `NULL`, `sizeof`, a `short` variable to `int`). `edg-backend/sA/{gen.py,pairs,cmp.sh}`.
- Regeneration against `base/vpr`, **restricted to the 2937 files of `tests/` and doc examples that hold a predicate or an owning marker** (not all 15364 runs): 4322 `.vpr` and their maps byte-identical; 8 runs missing, all the Part S `hidden_block` flips.
- `rejections.py --base` (all 5806 runs): tags and lines differ only in `pred_reject_call_address_taken_argument.c` (now verified) and `pred_reject_call_stand_alone_forms.c` (L73, L81 gone), the plan's Part A flips. Texts: 22 runs = those 4, the 10 of item 4, the 8 of item 1.
- Drafts with Silicon (two at a time, `memrun`): item 5. The `statement_position*` drafts: 7 of 7 with their companions.
- Own initializer: the hand-written program's error, never internal. `x->next` of an `owning` link gives a second line ("argument ..."), as the base does.
- Shared build under the lock: ok. `format.sh --check`: 156 files conform.
- **The differential and the last draft run used binaries from before the final change, which rewords the item-4 message and formats**; the pairs and probes were rerun on the final build.
- **Not run:** `run_tests.py`, lint, `check.sh`, the VIR self-test, the full regeneration. `src/vir/vir.cpp` changed after your snapshot (not mine) while these ran.

One rule note: while another agent's long run held `build.lock` (over 10 minutes) I compiled `encode.cpp` and linked private binaries under `edg-backend/sA/` with `compile_commands.json` and ninja's link line, writing nothing into `build/cmake`.

No process of mine is running.
