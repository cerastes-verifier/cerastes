# il-analyst report 1, M4.7 session 6: Part S in VIR (record 0076 item 19), with questions 821 (a) and 822 (a)

## Outcome
Both diffs are done and in W. No existing self-test case but the nine changed outcome. Outcome changes on tests are exactly the plan's 24 (item 19), then exactly the 4 `leaf_kinds` files (question 821). Two things for you: `VIR_CASES_MIN`, and the message of 4 old pins.

## To do (not my files)
- `scripts/check.sh`: `VIR_CASES_MIN=5182` -> **5173 with commit (1), 5174 with commit (2)** (5174 lowering, 1583 rejection cases now).
- Flips of 821 for the test-mutator: `M/static_local_ext_leaf_kinds{,_enum}.c` become rejected, `N/static_local_ext_leaf_kinds{,_enum}_checked.c` retire.

## Code [R: `git -C W diff`]
Commit (1) (your snapshot s1 plus `part-s-selftest.patch`):
- `src/vir/vir.cpp`: `output_listed` (new) is the positive test; `static_unclear_output` returns the first output atom it does not list (no type filter, no `continue`). New `static_output_type_differs(const Expr&, const Global&)`, a message choice only (used in `encode.cpp`; line in `interface-notes.md`).
- `src/vir/vir.h` comments; `src/vir/check.cpp` message (keeps "no cover lists") and the comment above `bodiless_statics`.
- `part-s-selftest.patch`: the nine `lc` cases become `rc` (`fnptr_rej_decl_other_type_*`), plus `fnptr_rej_decl_unclear_struct_twin_leaf`.

Commit (2): `part-s821.patch` (against the state after (1); `vir.cpp`, `vir.h`, `selftest_cases80.inc`, my one bullet of `internal/encoding.md`; the edg-backend's later line in that file is not in it).
- `case Cover::Leaf:` now asks `cover_leaf(l, t)` of EVERY leaf of `struct_object_leaves` (nested expanded; an array member is a leaf with `array`, so it refuses).
- **Deviation from "one added condition":** I removed `has_inexact_twin` and `array_holds`, which the new condition makes unreachable [I: all leaves exactly `t` and scalar leaves cannot be an as-one twin of anything else; no struct contains a compatible copy of itself by value] [R: the cases those two used to refuse (`element`, `enum_leaf`, `sign_leaf`, `twin_leaf`, `arrrej_static_table_handed_out`) are still refused]. The as-one test now only words the message, as item 19's "In code" says. Say if you want them kept.
- New cases: `fnptr_rej_decl_unclear_leaf_types`, `..._leaf_types_nested`, `fnptr_decl_handed_leaf_one_type_nested` (`lc`; new helper `sel_leaves_static`).

## The atom without a pointee type
It is returned (refused), not skipped: `output_listed` answers false for it. The encoder tests the pointee before `atom_pointee` (internal error), `check.cpp` refuses. [R] no source I tried makes one (`owns`/`live` of a function pointer, `live` of `void *` and of an incomplete struct pointer: all refused by the reader; `il-analyst/probe/`). [I] `check_program` refuses a non-block atom on a non-pointer (`accepted_pointer`), but the encoder asks before it runs.

## Evidence [R]
- Self-test after (1): 5173 lowering, 1581 rejection, 0 problems; every `.vpr`/`.map` equals `base/st` but for the nine retired pairs (`st-1.log`, `st-1.diff`).
- Self-test after (2): 5174, 1583, 0 problems; against (1) only the new `lc` pair is added (`st-2`). The new `lc` case run by Silicon (memrun): one error, `assert` at line 85, as its `expect:` says.
- Mutant (`all_of` -> `any_of` in the leaf case): 7 rejection cases fail, both new ones among them (`st-mut.log`).
- (1) differential, base `a263fab538`: regeneration restricted to the 1700 sources that can hold a `static` (token in the file or an included header): 45 runs of exactly the 24 files now refused, all by item 19's message; the other 2549 `.vpr`/`.map` byte-identical. All 5806 rejection runs: exit codes and texts as the base but 8 runs (below), after normalizing tree paths; 200-odd needed a rerun with W's include dir and vlibc fixture dir, which my binary has compiled in (`il-analyst/{cmp,rerun_fe,rerun_vlibc}.py`).
- (2) differential (binary of 02:53 local, which also holds the edg-backend's Part A): against (1) exactly `static_local_ext_leaf_kinds{,_enum}.c` and their `_checked` twins (8 runs) are newly refused; every written `.vpr`/`.map` equals the base's. Rejection runs not repeated for (2).

## For you to judge
**Message of 4 old pins** (`N/static_local_ext_reject_{loaded,enum_loaded,member_load,tagless_loaded}.c`; same category and line): the first unlisted atom is now `owns(*r)` of the pointer type, so the text names `struct obj*` and says "through a `void *`" (item 19), where it named the loaded `owns(**r)` of the local's type (item 8). Both are true. If you want the old texts: prefer the first unlisted atom whose type the local has (about 6 lines in `static_unclear_output`). Default: leave it.

## Not done
Step 2 (Part T) not started. No `run_tests.py`, no lint, no `test_run_tests.py`. My background processes have ended; `build/m4.7/s6/il-analyst/` holds scripts, logs and outputs (my binaries and objects removed).
