# test-mutator-b report 1 (M4.7 s4): Part C's tests in the tree, their runs, the page's examples

## Outcome
**The set is in the tree and passes on `$W/build/cerastes` with F1 and N1 (sha a6f0611e, copied to `test-mutator-b/bin-f1`): 221 new test files
(61 verified, 85 error, 74 rejected, 1 frontend-error), 2 page examples, and the flips of `FLIPS.txt` (5 files deleted, 3 changed). No wrong program
verified in any run.** `run_tests.py --check-headers`: 12034 of 12034, 0 orphan goldens [R].
**One thing blocks the commit: the lint refuses 12 lines in 4 test programs (2 modes each). Both rules are on the lint's side and older than Part C.**
The mutation lane has not started (your word).

## Decisions for you
1. **The two lint false refusals** (below) will fail `check.sh`'s lint with these tests in [I: it lints `build/vpr`]. My proposal: a lint-owner fixes
   them with self-tests. I did not reshape the four programs to get round them.
2. **Your item (3) had a premise that is false** [R]: a `static` local is **not** known at the entry of a `static` function. It is unknown in every
   function but `main`, an integer `static int n = 5` included (`test-mutator-b/probe/e03/`: integer, member, function pointer fail `check`; `main`
   verifies). The pair is therefore `fnptr_cell_static_struct_main.c` (verified) with `_exported.c` and `_internal_function.c` (both `check`). Any
   sentence for the page or Audit C's N5 that says "make it `static`" would be wrong.

## The lint (`CERASTES_JOBS=1`, W's `lint_viper.py`, 287 files of the final run: 12 problems, all in these) [R]
| rule (message) | tests | Viper | reproduces without Part C |
|---|---|---|---|
| "`x` holds a function pointer, about which no fact is stated but equality" (~L23600: it skips the `(` before the name and reads the `+`): `n + ((f == NULL) ? 1 : 0)` | `fnptr_cell_global_init_impl.c` | `t__1` in a sum | yes: `probe/f.c`, `frozen/base1` Viper under `b0b4fb58`'s own lint |
| "a clause of `fnptr_call_1` states more than its function type" (~L23099: "no `requires` of a C function says this of the block"): a global's `len`/`lvloc` facts on the dispatcher when only `main` reads the global and the type has no implementer | `fnptr_cell_global_zero_call.c`, `_struct_zero_call.c`, `_unknown_unguarded.c` (negative) | dispatcher head | yes: `probe/e2.c` (an `int` global), same two |

The Viper reads right in both [I]. Probe files under `test-mutator-b/probe/` (old lint unpacked in `probe/oldlint/`).

## Runs (all beside other agents; run1 and run3 before the memory failure, run4 on through `MEM_ONE=34G tools/memrun` with `-j 3`)
| log | binary | result | time |
|---|---|---|---|
| run1 | frozen/c1 | 571 passed, 40 failed (26 files) | 5 min 29 s, `-j 5` |
| run3 | frozen/c1 | 611 passed, 0 failed | 5 min 43 s, `-j 6` |
| run4 | bin-f1 | 637 passed, 10 failed (4 files of mine) | 8 min |
| run6 | bin-f1 | 671 passed, 2 failed (1 file of mine) | 5 min 23 s |
| run7 | bin-f1 | the reworked static pair: 14 passed | |

Logs in `test-mutator-b/`. They ran through `test-mutator-b/mirror` (copies of W's `scripts/`, `tests/`, `doc/`; `build/env.sh` names the binary).

## Slow ones
- Over 60 s, alone: `fnptr_join_kept_cell_wrong.c` (60.6 s) and `fnptr_join_returned_cell_wrong.c` (87.9 s): four or five `static` locals beside
  functions without a body. Split in halves (`*_wrong.c`, `*_wrong_more.c`, at most three `static` locals a unit): 8 to 9 s and 13 to 16 s, alone [R].
- Every other file timed (261 runs, under load) was at most 19 s [R: `times.log`]. The files added after that were not timed one by one.

## Corrected expectations of new tests (question 160), one by one
The predecessor's set (`part-c-tests/`), under `tests/memory/negative/`:
1. `fnptr_cell_freed_read.c`: `lifetime` -> `permission` (L29). The read after `free` is "without owning it", as for an `int` member.
2. `fnptr_cell_reject_array_of_struct.c`: a second line, `unsupported_expression` at the element's use (L24; the first is now L23). What the
   verifier does for every refused array of structures.
3. `..._reject_block_extern_type.c`: `annotation_mismatch` L19 -> L17: I took the two `cerastes_reads(hook)` clauses out (an atom on a refused
   global was reported again), so the file has one reason.
4. `..._reject_by_value_self.c`: `unsupported_type` -> `unsupported_declaration` (L11, L12: the member is what is refused).
5. `..._reject_compound_literal.c`: `unsupported_expression` -> `unsupported_type` (the literal's type).
6. `..._reject_global_array.c`: `unsupported_declaration` -> `unsupported_type`.
7. `..._reject_global_array_of_struct.c`: `unsupported_declaration` L15 -> `unsupported_type` L16, plus `unsupported_expression` L20.
8. `..._reject_static_array_of_struct.c`: the same, L17 -> L18, plus `unsupported_expression` L19.
9. `..._reject_global_noreturn.c`: L17 -> L16 (program repaired: `abort()` in place of `ensures(false)` and `for(;;)`).
10. `..._reject_lemma_read.c`: `ghost` -> `unsupported_type`.
11. `fnptr_reject_auto_reference.cpp`: `unsupported_type` now L11, plus `unsupported_expression` L12 (the base reports both).
12. `..._reject_owning_payload.c`: removed; in its place `fnptr_cell_owning_holder.c` (verified), `_holder_freed.c` (`permission`), `_holder_null.c`
    (`null-dereference`).
13. `..._reject_node.c`, `..._reject_predicate_member.c`: removed (your word); the fences replace them.
14. `fnptr_join_*_cell_wrong.c`: split; same categories, lines renumbered (kept: `check`, `check` | `permission`, `check`; returned: three
    `check` | two `permission`, two `check`).

Mine, corrected after a probe or a run:
15. `..._reject_recursion_type_result/_transitive/_declared.c`: the line of `f`'s definition -> the conversion site (L24, L36, L33; Audit R S2).
16. `..._reject_static_addr_types.c`: `unsupported_expression` -> `unsupported_declaration`, four lines (Audit R S2).
17. `fnptr_fence_node_payload.c`: `unsupported_declaration` -> `unsupported_annotation` (L14, the `owning` member).
18. The `static` structure pair: decision 2 above.

Programs repaired with the expectation unchanged (each was wrong for a reason of its own): `fnptr_auto.c`, `_auto_forms_cpp.cpp` (also dropped the
`if` with a declaration), `_cell_incomplete_contract.c` and `_self_struct.c` (unnamed parameter), `_cell_loop.c`, `_loop_nulled.c`, `_cell_pp_sites.c`,
`_static_init_escape*.c`, the `join` files (a `static` read by annotations only warns), `_reject_atomic`, `_by_value_self`, `_const_param_address`
(`[[maybe_unused]]`), and `fnptr_cell_static_addr.c` (Audit R S2: the `ensures` without a body now gives back `owns(cell)`).

## Added this run (beyond the predecessor's set)
- Your first message: `fnptr_cell_contract_state.c` with `_no_null` and `_claim` twins; `annotations/negative/fn_type_contract_owns_incomplete.c`
  (`incomplete_type_not_allowed`); `..._reject_ghost_parameter.c`.
- F1: `fnptr_cell_type_reaches_type.c`, its `_claim` twin, `..._reject_recursion_type_{result,transitive,declared}.c`.
- F2: `fnptr_cell_static_addr.c`, `_claim` twin, `..._reject_{static_addr,init_addr,compare_addr}_types.c`; `fnptr_cell_global_tentative.c` with
  `_external.c`.
- Checkpoint: `fnptr_fence_node.c`, `_node_payload.c`, `_predicate_member.c`, `_sibling_operation.c` (L48); question 744:
  `fnptr_typedef_repeated.c`, `_requires.c` (`precondition`), `_plain_first.c` (`check`); the `static` pair.

## The page
`doc/modules/ROOT/examples/memory/function_pointer.c` (tags `type`, `use`) and `function_pointer_error.c` (tag `source`); both pass in both modes
with `native-ok` on the first. `ERRORLINES`, from `cerastes verify function_pointer_error.c` [R]:
```
function_pointer_error.c:22: error: null-dereference: calls `c->step`, which may be null
function_pointer_error.c:22: note: a call through a function pointer needs it to be non-null
```

## Message texts that read badly (no wrong verdict; nothing changed)
- An element of a refused array of structures: the text lists array members, `owning`, `const`, and not a function-pointer member.
- A compound literal of `K *`: the catch-all type text names arrays and results, not the literal.
- A function-pointer type is printed without its pointer in some refusals: "a member that is of the type int (struct taken)", "type `int (int)`
  (a `const` function pointer ...)".
- `fnptr_fence_predicate_member.c` is refused for "a value clause but no nested instance" (nothing about the callback); the next commit changes it.
- `cerastes_old(x)` in a body `CERASTES_CHECK` is refused as "a conversion to or from a pointer type" (seen on frozen/c1; base not checked).

## State
- Not run: `viper_mutate.py`, `test_run_tests.py`, `build_docs.sh`, `check.sh`, `rejections.py`, any compiler check of the negative twins beyond the
  first set's and six of mine.
- Deletions are in the working tree only (no `git rm`). No file under `scripts/` changed by me. No process of mine is left.
- My context is large. For the mutation lane a fresh agent from `test-mutator-b-state.md` and this report may be the better choice.
