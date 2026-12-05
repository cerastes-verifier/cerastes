# il-analyst-3, report 4: H1 lowering STEP A (the counted atom, the checker's rule, the readers table, the loud guards)

Worktree /home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3, HEAD 13720dfe plus my uncommitted edits. Nothing committed, staged or stashed. No process left running.

## Result in one paragraph

Step A is built and green. The counted atom exists (`Builder::counted_block_atom`), `check_program` accepts it only on the result of a one-parameter, one-clause, bodiless, trusted, platform allocation view of one of the eight integer types, and every site S1 to S8 plus the counted view's own contract raises an internal error naming record 0065 for an array-allocated type. The self-test passes (0 problems), and the emitted Viper of every existing self-test case is byte-identical to `build/m4.5e2/s4/final/vir`. The full regeneration of the test corpus is NOT run (edg-backend's job). I ran no Silicon and no C test.

## 1. The readers table (first deliverable, written before any edit)

`build/m4.5e2/s5/ownsblock-readers.md`: 67 rows (check.cpp 15, vir.cpp/vir.h 11, lower.cpp 41), each with file:function:line (lines as of HEAD, before my edits) and a class. Read, not run.

Summary by class:
- **C (handles the count)**: 10 rows. The count is consumed in exactly three places: the checker's rule (done), `block_atom`/`block_conj`/`block_pure` (step B), the `run()` pre-pass (done). The others handle a counted site the same as an uncounted view (call result needs no split, loop-may-allocate, `Uninit` mode, `is_heap_program`).
- **L (made loud in step A)**: the counted view's own contract (`block_atom`), `framing` (12816, cheap insurance: K3 leaves no read in the view), and S1 to S8.
- **U (unreachable)**: about 45 rows, each by one of five properties of the checker's rule (K1 `ensures` only; K2 on the `Result`, `via` empty; K3 bodiless, one Int parameter, one clause, no other atom, not `deallocates`, `RefToUninit`, platform; K4 integer pointee; K5 count is `Formal 0`, the only block atom).
- The only readers that SEE a counted atom at all are the view's own contract (rows 27 to 33) and a call of the view (rows 38, 44, 50). Everything else reads `requires` sites, sites through a load, a formal's site, a body, or a range atom's `b` (rows 66, 67: all over `atoms_of`, which `contract_atoms` fills without block atoms).
- Finding: the "a view takes no parameter" rule (check.cpp 2302) is for `Allocator::Vlibc` ONLY (`f.params.empty()`). A platform view has no parameter rule today, so nothing had to change for the counted platform view; the counted rule itself refuses vlibc.

## 2. Functions changed (file:function, one line each)

- src/vir/vir.h: `Builder::counted_block_atom` declared; comments on `AtomKind::OwnsBlock` (counted atoms).
- src/vir/vir.cpp: `Builder::counted_block_atom` (atom(OwnsBlock) then `b = count`; c_text `owns_block(p, n)` when both have a spelling); `atom_partners` (an `OwnsBlock` counted and an uncounted site never partner; two counted ones on `same_pure_expr` counts; byte-neutral for uncounted).
- src/vir/check.cpp: `Checker::expr`, `OwnsBlock` branch (a counted atom outside an `ensures`, or in an invariant, is an error; `sub(e.b)`); new `Checker::counted_block_rule` (per function: K1 to K5); `Checker::block_atoms` calls it for each counted site.
- src/vir/lower.cpp:
  - `Lowerer::run`: the `array_allocated` pre-pass (inserts the `IntType*` of each counted atom's pointee into `counted_alloc_ints_`; keyed by the VIR integer type, never `cell_suffix`; `long`/`long long` share one pointer).
  - new `array_allocated`, `pointee_of`, `array_allocated_loud`; member `counted_alloc_ints_` (named so, because `array_alloc_` already exists for local arrays).
  - `block_atom`: counted-atom guard (step B text) and S1 guard (`cf_->deallocates`).
  - `block_rows`: S2 (free rows, trap T1) and S3 (`len == 1` becomes a user row, trap 8) guard.
  - `call` (the sequencing record of a block site): S4 guard (callee `deallocates`, trap T2).
  - `owning_rows`, `global_owner_rows`, `leaf_value_rule`: S5 guards (trap T5). `leaf_value_rule` gained a `const Type& ptr_type` parameter; its four callers pass the leaf's or store's pointer type.
  - `owner_rows` and `wblock_rows`: S6 guards (trap 8).
  - `flag_follows`: S8 guard (trap T7; it returns `nullptr` after raising).
  - `loop_places` heap section: S7 guard (item 19), before the holder/place split.
- src/viper/selftest_cases17.inc: helper `heap_alloc_counted_view(k, name, pointee, requires_n = true)` beside `heap_alloc_view`.
- src/viper/selftest_cases46.inc (new, untracked): `define_h1a_cases()`; src/viper/selftest.cpp: the `#include` and the call.

## 3. Verification (all under the run lock)

- Build: `flock build/m4.5e2/s5/run.lock flock build/m4.5e2/build.lock cmake --build build/cmake -j16` green with -Werror (three times; last after formatting).
- `scripts/format.sh --check`: 102 files conform. I ran `scripts/format.sh` once (it reformatted only my three tracked files) and formatted `selftest_cases46.inc` with the pinned clang-format and `src/.clang-format` (the script skips untracked files).
- Self-test (`build/m4.5e2/s5/selftest-A.log`): `cerastes-vir-selftest: 4111 lowering cases written to build/vir-selftest, 765 rejection cases checked, 0 problems`. Lowering cases 4111 (unchanged; `VIR_CASES_MIN` need not move); rejection cases 735 to 765 (+30: 16 `rc`, 14 `rh`).
- Neutrality: `diff -rq build/m4.5e2/s4/final/vir build/vir-selftest` printed nothing: 0 differences over 8,222 files (4,111 .vpr plus 4,111 .map), same file count on both sides.
- First run had 1 problem (the S8 case did not reach `flag_follows`: its owner was keyed). I changed my new case (a loop that calls a trusted `noop()` and does not name the owner, so the owner is carried unmentioned) and it reaches it. No existing case and no existing `expect:` line was touched.

## 4. The new cases (src/viper/selftest_cases46.inc)

`rc` (check_program refuses, each with its own text): `h1a_check_constant_count`, `_two_parameters`, `_pointer_count_parameter`, `_vlibc`, `_result_not_uninit`, `_with_body`, `_second_clause`, `_deallocation_view`, `_char_element`, `_bool_element`, `_enum_element`, `_int128_element`, `_struct_element`, `_on_a_requires`, `_on_a_parameter_in_an_ensures`, `_in_a_loop_invariant`.

`rh` (check_program ACCEPTS, so each also proves a well-formed counted view is accepted; lowering raises the named site; `must_contain` is the full site text, which includes "record 0065 item 17"): `h1a_loud_counted_view_contract` (item 16), `_free_contract_S1` (T1), `_free_rows_S2` (T1), `_free_sequencing_S4` (T2), `_callee_one_object_S3` and `_return_one_object_S3` (trap 8), `_owning_local_S5`, `_owning_global_S5`, `_owning_named_leaf_S5`, `_owning_field_via_pointer_S5` (T5), `_loop_place_S7` (item 19), `_written_site_loop_S6`, `_loop_owner_S6` (trap 8), `_flag_follows_S8` (T7). Each comment names the step that turns it into a verify or fail case.

Not covered by a case: a NEGATIVE ("the int free does not raise when only `long` is counted"): the counted view's own contract always raises in step A, so a unit with a counted view always has an internal error and the harness (any error containing the text) cannot assert an absence. The keying is pinned positively (S2 fires for the type counted) and by the readers table; the first positive `lc` case of step B (a `long` counted view beside one-object `int` code) is the place for the negative.

## 5. What step B must do first (exact sites, the guard each replaces)

1. `Lowerer::block_atom` (lower.cpp, the `e.b != nullptr` guard): give `block_conj` and `block_pure` the count (`lower(*e.b, env, guard, gdep, fl).e`, as `range_atom_value` does), `len(block_of(res)) == n`, the cells through `range_perm(res, int_lit("0"), count, "v_"+sfx)` and `range_quant`; remove the guard and `h1a_loud_counted_view_contract`. Note the first positive emit decides two UNCLEAR points: that Silicon still derives distinctness of a counted result from the unquantified token and liveness conjuncts (readers row 38), and the lint's pin of the view header (note section 8, Q4: scripts/lint_viper.py, not mine).
2. Same function, the S1 guard (`cf_->deallocates`): the free view's `requires` states the quantified cells over `len(block_of(p))` and drops `len == 1`.
3. `Lowerer::block_rows` top guard (S2/S3): one guard serves both; replace by the marked range rows for `dealloc` (after the existing token, offset and liveness rows: trap T6) and by the user `len == 1` row (`permission`, text of item 17) for `!dealloc` (also at a return and for a written site).
4. `call`, the block-site loop of the sequencing record (S4): one range `Acc::Atom` (count `len(block_of(ptr))`) for a `deallocates` callee.
5. S5: `owning_rows`, `global_owner_rows`, `leaf_value_rule`: the `len == 1` user row after the existing offset-and-token conjunct. S6: `owner_rows`, `wblock_rows`: the user row. S8: `flag_follows`: just `return nullptr`, no error. `has_range_atom` (row 36): decide whether the counted view's ensures wants the one-clause-per-conjunct split (a trusted contract is inhaled, never asserted, so one clause is fine).
6. S7 (`loop_places` heap section) is step C.
7. The floors: each case above that becomes a verify or fail case stays in the count; `VIR_CASES_MIN` (check.sh) and the 3491 pin in `scripts/test_run_tests.py` move only when lowering cases are added (none in step A).

## 6. Questions and risks (fail closed or unsound first)

- Q1 (fail closed): the checker's rule is NARROWER than the record's words, deliberately: it also requires exactly one parameter, exactly one `ensures` clause, no other permission atom and `contract_atoms(f)` empty, because the 45 "unreachable" rows rest on it. The encoder's counted view (`requires 0 <= n`, `ensures r == NULL || owns_block(r, n)`) fits. If the encoder wants a second ensures clause or a second parameter, it reports to the orchestrator and the rule and rows 30, 31, 34, 37 are re-read. I would keep it.
- Q2 (fail closed): the count's integer type is free (any `Int` formal): the encoder's `size_t` is fine. B must read it with `lower(*e.b, ...)` and a range of that type.
- Q3 (fail closed): the guards fire for EVERY use of an array-allocated type in the unit, including one-object blocks of the same type (per type, by design); today that is only a self-test.
- Risk (unsound if a later step forgets): none new in step A. A site missing from my table would be silent; I found none by reading every `blocks_of`, `contract_block_atoms`, `loop_block_atoms`, `block_cells`, `block_rows` and `atom->b` reference. Not read in depth: the bodies of `owner_invariants`/`wblock_invariants` beyond their `block_lens` lines and `loop_places` 22470 to 22660 (classed by the S6/S7 guards, which stop them first).
- The `Where::Hook` harness passes a case when ANY error contains the text; I made each text carry its site tag. The cases therefore also show which OTHER sites fire in the same unit (several do), which is expected.

Evidence files: build/m4.5e2/s5/ownsblock-readers.md, build/m4.5e2/s5/selftest-A.log, build/m4.5e2/s5/il-analyst-3-state.md.
