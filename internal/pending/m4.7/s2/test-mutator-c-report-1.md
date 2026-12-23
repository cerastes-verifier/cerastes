# test-mutator-c report 1 (M4.7 session 2, Part X): the tests

## Outcome
111 files written under `build/m4.7/s2/part-x-tests/` (their paths in the tree): 46 positives, 55 `error`, 10
`rejected`. Nothing is in `$W/tests`. **No verifier run: every expectation is from the rule.** [R] (`sh
build/m4.7/s2/test-mutator-c/check.sh`: 440 gcc and clang compiles, 0 failures, native-ok ones without warnings; headers,
`twin_problem` and `cross_file_problems` on a mirror of the tree with the moves applied: 0 problems. Front end alone on
a copy of `build/cerastes-fe` of 22:39 local: 220 runs, 0 diagnostics.) Hashes before any run:
`build/m4.7/s2/test-mutator-c/prerun.sha256`. More files than "about 30": audit condition 4 asks each set for both
places (a declared-only function and `fnptr_ext`), and each positive needs its own `error` twin. About 220 runs.

## Needs a decision or a text change
1. **Question 725's twin: `pick` declared `static` is not enough.** [I, from record 0076 item 8's text] `user` has
   external linkage and reaches `pick`, so it is escaped, `get()` carries `s`'s atom, and the program would be refused
   at L20, not leak. My `owning_field_cover_static_leak.c` also renames `user` to `main` (a `static int user` would add
   the front-end warning "declared but never referenced" [R]). The sentence of question 725 (a) ("the same program with
   `pick` declared `static` (nobody outside can call it)") and the advisor's "not escaped, its Viper unchanged" are wrong
   in the same way; the record or `internal/questions.md` should say what the twin is.
2. **The refusal is wider than question 725 told the owner** ("whose address a contract hands out"). The rule as
   written (part-x X2, "whose atom can cover") is a test of types: a declared-only `get()` with `ensures(r, owns(*r))`
   of the static's pointee type refuses a static that no function hands out
   (`static_local_ext_reject_owning_cover_result.c`, `_pointer.c`). I pinned the rule as written. If the encoder builds
   "is returned" instead, these two flip, and that would be unsound for a foreign `pick`: keep the type test.

## Moving in (yours or mine, on your word)
- Copy `part-x-tests/tests/**` over the tree. ONE existing file is overwritten:
  `tests/memory/negative/owning_field_cover_fresh_leak.c` (your message, the owner's 725 (a): line 1 is
  `rejected cerastes-unsupported_declaration @ L20`, checked; its `Pins:` and pre-registration lines reworded; `diff`
  shows lines 1, 4, 5 only [R]).
- `git rm` five flipped pins in `tests/memory/negative/`: `fnptr_fence_bodiless_parameter.c`,
  `fnptr_fence_bodiless_result.c` (their positives: `fnptr_ext_bodiless_parameter.c`, `_result.c`),
  `fnptr_static_owning_pointer.c`, `_member.c`, `_reached.c` (rewritten as positives of the same names in
  `tests/memory/`, same programs, each with a `_dropped` twin).
- `tests/README.md` (memory row), proposed: "Part X: `static_local_ext_*` (no function pointer) and `fnptr_ext_*`".

## Not written
- Advisor report 1 Q1 (ii) is already in the tree as `negative/fnptr_static_escaped.c` with `fnptr_static_internal.c`
  (same shape); its variant through a declared-only function that takes K is `fnptr_ext_static_run.c`.
- Contract types through a pointer for the "written `ensures` hands over a fresh block" set: Part B; the set exists for
  a declared-only function only.
- A declared-only `pure` function, predicate or lemma ("apart"): no form of one that compiles natively was found worth
  pinning; not covered.

## Table (paths under `tests/memory/`; every row is in the modes of its file)
| File | Item | Expected | Twin | Unsure |
|---|---|---|---|---|
| fnptr_ext_bodiless_parameter.c | X3 | verified | - |  |
| fnptr_ext_bodiless_result.c | X3 | verified | - |  |
| fnptr_ext_no_recursion.c | X3 | verified | - |  |
| fnptr_ext_no_recursion_helper.c | X3 | verified | - |  |
| fnptr_ext_owning_cover_not_escaped.c | X2 | verified | - |  |
| fnptr_ext_owning_member.c | X2 | verified | - |  |
| fnptr_ext_owning_nested.c | X2 | verified | - |  |
| fnptr_ext_owning_pointer.c | X2 | verified | - |  |
| fnptr_ext_owning_two.c | X2 | verified | - |  |
| fnptr_ext_requires_designator.c | X3 | verified | - |  |
| fnptr_ext_requires_not_null.c | X3 | verified | - |  |
| fnptr_ext_result_at_once.c | X3 | verified | - |  |
| fnptr_ext_result_designators.c | X3 | verified | - |  |
| fnptr_ext_result_kept.c | X3 | verified | - |  |
| fnptr_ext_result_no_recursion.c | X3 | verified | - |  |
| fnptr_ext_static_foreign_op_other.c | X1 (fn ptr) | verified | - |  |
| fnptr_ext_static_hook_other.c | X1 (fn ptr) | verified | - |  |
| fnptr_ext_static_run_internal.c | X1 (fn ptr) | verified | - |  |
| fnptr_static_owning_member.c | X2 flip | verified | - |  |
| fnptr_static_owning_pointer.c | X2 flip | verified | - |  |
| fnptr_static_owning_reached.c | X2 flip | verified | - |  |
| negative/fnptr_ext_bodiless_parameter_needs.c | X3 | error function-type:precondition @ L20 | fnptr_ext_bodiless_parameter.c |  |
| negative/fnptr_ext_bodiless_result_unknown.c | X3 | error check @ L17 | fnptr_ext_bodiless_result.c |  |
| negative/fnptr_ext_contract_designator_unmet.c | X3 | error function-type:precondition @ L16 | fnptr_ext_requires_designator.c | line: the contract is the first conversion by source order; a first-read order would say the call |
| negative/fnptr_ext_no_recursion_helper_needs.c | X3 | error function-type:precondition @ L25 | fnptr_ext_no_recursion_helper.c |  |
| negative/fnptr_ext_no_recursion_needs.c | X3 | error function-type:precondition @ L20 | fnptr_ext_no_recursion.c |  |
| negative/fnptr_ext_owning_cover_not_escaped_wrong.c | X2 | error check @ L36 | fnptr_ext_owning_cover_not_escaped.c |  |
| negative/fnptr_ext_owning_dangling_at_call.c | X2 | error permission @ L23 | fnptr_ext_owning_pointer.c | category: permission at the call; a dangling compare in the closure could be lifetime |
| negative/fnptr_ext_owning_dropped.c | X2 | error leak @ L23 | fnptr_ext_owning_pointer.c |  |
| negative/fnptr_ext_owning_member_old_block.c | X2 | error permission @ L30 | fnptr_ext_owning_member.c | category: permission; the lowering could report lifetime first |
| negative/fnptr_ext_owning_nested_old_block.c | X2 | error permission @ L35 | fnptr_ext_owning_nested.c | category: permission; the lowering could report lifetime first |
| negative/fnptr_ext_owning_old_block_free.c | X2 | error invalid-free @ L24 | fnptr_ext_owning_pointer.c | category: invalid-free (0047 item 6: one invalid-free, no lifetime) |
| negative/fnptr_ext_owning_old_block_write.c | X2 | error permission @ L24 | fnptr_ext_owning_pointer.c | category: permission; the lowering could report lifetime first |
| negative/fnptr_ext_owning_two_dropped.c | X2 | error leak @ L35 | fnptr_ext_owning_two.c |  |
| negative/fnptr_ext_reject_higher_order.c | X3 | rejected unsupported_type @ L8 | fnptr_ext_bodiless_parameter.c |  |
| negative/fnptr_ext_reject_owning_cover.c | X2 | rejected unsupported_declaration @ L19 | fnptr_ext_owning_cover_not_escaped.c |  |
| negative/fnptr_ext_reject_pointer_to_pointer.c | X3 | rejected unsupported_type @ L8 | fnptr_ext_bodiless_parameter.c |  |
| negative/fnptr_ext_reject_recursion.c | X3 | rejected function_pointer_recursion @ L14 | fnptr_ext_no_recursion.c |  |
| negative/fnptr_ext_reject_recursion_helper.c | X3 | rejected function_pointer_recursion @ L24 | fnptr_ext_no_recursion_helper.c |  |
| negative/fnptr_ext_reject_recursion_result.c | X3 | rejected function_pointer_recursion @ L23 | fnptr_ext_result_no_recursion.c |  |
| negative/fnptr_ext_requires_designator_other.c | X3 | error precondition @ L27 | fnptr_ext_requires_designator.c |  |
| negative/fnptr_ext_requires_not_null_passes_null.c | X3 | error precondition @ L19 | fnptr_ext_requires_not_null.c |  |
| negative/fnptr_ext_requires_not_null_unchecked.c | X3 | error precondition @ L20 | fnptr_ext_requires_not_null.c |  |
| negative/fnptr_ext_result_at_once_no_null.c | X3 | error null-dereference @ L16 | fnptr_ext_result_at_once.c |  |
| negative/fnptr_ext_result_designators_one.c | X3 | error check @ L27 | fnptr_ext_result_designators.c |  |
| negative/fnptr_ext_result_kept_no_null.c | X3 | error null-dereference @ L17 | fnptr_ext_result_kept.c |  |
| negative/fnptr_ext_result_no_recursion_needs.c | X3 | error function-type:precondition @ L24 | fnptr_ext_result_no_recursion.c |  |
| negative/fnptr_ext_static_foreign_op.c | X1 (fn ptr) | error check @ L25 | fnptr_ext_static_foreign_op_other.c |  |
| negative/fnptr_ext_static_hook.c | X1 (fn ptr) | error check @ L18 | fnptr_ext_static_hook_other.c |  |
| negative/fnptr_ext_static_run.c | X1 (fn ptr) | error check @ L22 | fnptr_ext_static_run_internal.c |  |
| negative/fnptr_static_owning_member_dropped.c | X2 flip | error leak @ L19 | fnptr_static_owning_member.c |  |
| negative/fnptr_static_owning_pointer_dropped.c | X2 flip | error leak @ L14 | fnptr_static_owning_pointer.c |  |
| negative/fnptr_static_owning_reached_dropped.c | X2 flip | error leak @ L14 | fnptr_static_owning_reached.c |  |
| negative/owning_field_cover_fresh_leak.c | Q725 | rejected unsupported_declaration @ L20 | owning_field_cover.c |  |
| negative/owning_field_cover_static_leak.c | Q725 | error leak @ L31 | owning_field_cover.c |  |
| negative/static_local_ext_array_checked.c | X1 | error check @ L15 | static_local_ext_array.c |  |
| negative/static_local_ext_callback.c | X1 | error check @ L18 | static_local_ext_internal.c |  |
| negative/static_local_ext_cover_result_aliases.c | X2 | error check @ L19 | static_local_ext_cover_not_escaped.c | Silicon must split covered/given at the write |
| negative/static_local_ext_cover_result_wrong.c | X2 | error check @ L19 | static_local_ext_cover_result.c | Silicon must split covered/given at the write |
| negative/static_local_ext_extern_c.cpp | X1 | error check @ L15 | static_local_ext_unnamed.cpp |  |
| negative/static_local_ext_library_user.c | X1 | error check @ L18 | static_local_ext_library.c |  |
| negative/static_local_ext_noreturn_returns.c | X1 | error check @ L18 | static_local_ext_noreturn.c |  |
| negative/static_local_ext_not_main.c | X1 | error check @ L15 | static_local_ext_main.c |  |
| negative/static_local_ext_owning_chain_old_block.c | X2 | error permission @ L44 | static_local_ext_owning_chain.c | category: permission; the lowering could report lifetime first |
| negative/static_local_ext_owning_cover_not_escaped_wrong.c | X2 | error check @ L31 | static_local_ext_owning_cover_not_escaped.c |  |
| negative/static_local_ext_owning_dangling_at_call.c | X2 | error permission @ L25 | static_local_ext_owning_pointer.c | category: permission at the call; a dangling compare in the closure could be lifetime |
| negative/static_local_ext_owning_dropped.c | X2 | error leak @ L25 | static_local_ext_owning_pointer.c |  |
| negative/static_local_ext_owning_fresh_dropped.c | X2 | error leak @ L34 | static_local_ext_owning_fresh.c | leak line: the closing brace |
| negative/static_local_ext_owning_member_old_block.c | X2 | error permission @ L32 | static_local_ext_owning_member.c | category: permission; the lowering could report lifetime first |
| negative/static_local_ext_owning_nested_old_block.c | X2 | error permission @ L37 | static_local_ext_owning_nested.c | category: permission; the lowering could report lifetime first |
| negative/static_local_ext_owning_old_block_free.c | X2 | error invalid-free @ L26 | static_local_ext_owning_pointer.c | category: invalid-free (0047 item 6: one invalid-free, no lifetime) |
| negative/static_local_ext_owning_old_block_write.c | X2 | error permission @ L26 | static_local_ext_owning_pointer.c | category: permission; the lowering could report lifetime first |
| negative/static_local_ext_owning_other_type_dropped.c | X2 | error leak @ L46 | static_local_ext_owning_other_type.c |  |
| negative/static_local_ext_owning_two_dropped.c | X2 | error leak @ L37 | static_local_ext_owning_two.c |  |
| negative/static_local_ext_reached.c | X1 | error check @ L15 | static_local_ext_reached_internal.c |  |
| negative/static_local_ext_read_only_wrong.c | X1 | error check @ L17 | static_local_ext_read_only.c | a static const array beside a trusted atom |
| negative/static_local_ext_reject_owning_cover.c | X2 | rejected unsupported_declaration @ L21 | static_local_ext_owning_cover_not_escaped.c |  |
| negative/static_local_ext_reject_owning_cover_pointer.c | X2 | rejected unsupported_declaration @ L14 | static_local_ext_owning_other_type.c | rests on 'can cover' being the type test, not 'is returned' |
| negative/static_local_ext_reject_owning_cover_result.c | X2 | rejected unsupported_declaration @ L20 | static_local_ext_owning_other_type.c | rests on 'can cover' being the type test, not 'is returned' |
| negative/static_local_ext_set_feasible.c | X1 | error check @ L26 | static_local_ext_set.c |  |
| negative/static_local_ext_struct_checked.c | X1 | error check @ L20 | static_local_ext_struct.c |  |
| negative/static_local_ext_two_calls_unsequenced.c | X1 | error unsequenced @ L19 | static_local_ext_two_calls.c |  |
| negative/static_local_ext_two_declared_unsequenced.c | X1 | error unsequenced @ L19 | static_local_ext_two_declared.c | follows from the rule; a new error in a program that verified before |
| negative/static_local_ext_uncalled_wrong.c | X1 | error check @ L14 | static_local_ext_uncalled.c |  |
| negative/static_local_ext_written_atoms_checked.c | X1 | error check @ L17 | static_local_ext_written_atoms.c |  |
| negative/static_local_ext_written_load_checked.c | X1 | error check @ L18 | static_local_ext_written_load.c |  |
| static_local_ext_array.c | X1 | verified | - |  |
| static_local_ext_cover_not_escaped.c | X2 | verified | - |  |
| static_local_ext_cover_result.c | X2 | verified | - | Silicon must split covered/given at the write |
| static_local_ext_internal.c | X1 | verified | - |  |
| static_local_ext_library.c | X1 | verified | - |  |
| static_local_ext_main.c | X1 | verified | - |  |
| static_local_ext_noreturn.c | X1 | verified | - |  |
| static_local_ext_owning_chain.c | X2 | verified | - | a chain of owning members under a static struct beside a trusted method: a limit may refuse it |
| static_local_ext_owning_cover_not_escaped.c | X2 | verified | - |  |
| static_local_ext_owning_fresh.c | X2 | verified | - |  |
| static_local_ext_owning_member.c | X2 | verified | - |  |
| static_local_ext_owning_nested.c | X2 | verified | - |  |
| static_local_ext_owning_other_type.c | X2 | verified | - |  |
| static_local_ext_owning_pointer.c | X2 | verified | - |  |
| static_local_ext_owning_two.c | X2 | verified | - |  |
| static_local_ext_reached_internal.c | X1 | verified | - |  |
| static_local_ext_read_only.c | X1 | verified | - | a static const array beside a trusted atom |
| static_local_ext_set.c | X1 | verified | - |  |
| static_local_ext_struct.c | X1 | verified | - |  |
| static_local_ext_two_calls.c | X1 | verified | - |  |
| static_local_ext_two_declared.c | X1 | verified | - |  |
| static_local_ext_uncalled.c | X1 | verified | - |  |
| static_local_ext_unnamed.cpp | X1 | verified | - |  |
| static_local_ext_written_atoms.c | X1 | verified | - |  |
| static_local_ext_written_load.c | X1 | verified | - |  |
