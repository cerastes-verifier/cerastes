# il-analyst-D (D2), report 2: rule D's code (S20 session 1)

`S` = `build/s20/s1`, `A` = `S/il-analyst-D`.

## Outcome
Rule D is written as a patch, `A/rule-d.patch` (855 lines: `lower.cpp`, `selftest.cpp` +2 lines, new `selftest_cases122.inc`).
`git apply --check` passes on the current worktree (`lower.cpp` with il-analyst-L2's uncommitted changes) and the result builds [R: `A/build9.log`].
Verdicts that change in the corpus: exactly the two approved flips of Commit 3. Nothing was committed, nothing in `$W/src` edited.

## For the orchestrator
1. **Flips** [R: `A/changed-d2.tsv`, `A/st-changed-d2.tsv`]: `tests/memory/negative/array_struct_loop_keep_false_alarm.c` verifies in both modes
   (move it with a must-fail twin), and self-test `e1e2b_loop_keep_false_alarm` (`selftest_cases35.inc`, about line 753) verifies.
   That file is not in my column and not in the patch: somebody gives the case its new outcome.
2. **Commit 2 first.** The helper shape (`owns(ga)`) needs item 3 A as filed (a by-name target in any global): with `holds_global_leaf`
   still in `loop_store_access` the stores through `ga` are unknown and the range gets nothing (fail closed). The current file has it.
3. **Two readings to confirm.**
   - `v[i].x = 5; v[j] = t;`: `x` gets no pair. `y` is reached by `v[j] = t` alone, at one index that is never assigned, so `y` keeps the
     elements below `j` (first bullet of item 6, per leaf). Sound (proved), and only `li_v_j` appears.
   - "under the atom's guard": only the quantified line is guarded; `li <= i` is a fact about two locals and stands bare.
4. **Whole-element stores cost nothing extra** [R: code]: the walk reads each `Store`'s own address, so `v[i] = s` gives index `i` and the leaf
   paths; `cells` and `globals` are untouched and nothing is recorded beside them. A call that puts `v` in them refuses.
5. il-analyst-L2's `by_read` second trigger (on A to C's rows) is left off D's rows (`ap_quant`/`rp_quant` default).

## What the patch does (functions, so a moved file can be redone: `A/apply.py <lower.cpp>`)
- `LoopAccess::index` (-1), set in `loop_store_access`: member chain with exactly one element step, the one next to the named root, not a `Sub`
  form, index a variable `loop_index_var` accepts (ReportAt and Convert stripped; 0022: every conversion is checked).
- `loop_index_var`, the one type test: `is_int()` (so no `bool`), no enum, no function number, not address-taken, not ghost. Signed only would be
  `&& v.type.int_type->is_signed`.
- `LoopIndexWalk`, `index_walk_{target,store,call,assign,expr,stmt}`, `loop_writes_nothing`: positive identification over the loop's statements; a
  call is what `writes_in_expr` records of it (any reach, `opaque`, the root in `cells`/`globals` refuses); `fold`, `unfold`, give-back, kept
  actions, `Atom`, `Instance`, `Unfolding`, an array zero/copy of structures refuse; every `Decl`/`Assign`/`AssignE` not `v + c` (c > 0) marks `v`.
- `loop_element_index`, `loop_below_invariants` (array places: struct leaf, `cells == 0`, `loc_name` empty; range places: `site_array`, `elem_st`,
  `cells == 0`, `owns`; only where the value row is not already given), member `loop_below_` (the pairs of the enclosing loops).
- In `loop()`: one call before the heap array parts' conjuncts (after the places' `acc` rows), the ghost assignments before `label lh_<n>`, the
  stack push and pop around body and step.

## The emitted lines, for `unkeep.py` and the lint [R: `A/p2/out/*.vpr`, `A/p/t_above.vpr`]
    var li_v_i__1__0: Int                              // li_<viper name of i>__<loop>; one per (loop, index)
    li_v_i__1__0 := v_i__1                             // immediately before `label lh_0`
    invariant li_v_i__1__0 <= v_i__1                   // the loop's own, and in nested loops that assign i the ghost of EACH enclosing pair
    // local array, or global in main (slot base `v_v__0` / `ga_g__0`):
    invariant forall k: Int :: { loc(member(loc(block_of(v_v__0), k), 0), 0) } (((0 <= k) && (k < 3)) && (k < li_v_i__1__0)) ==> (loc(member(loc(block_of(v_v__0), k), 0), 0).v_int == old[lh_0](loc(member(loc(block_of(v_v__0), k), 0), 0).v_int))
    // owns(ga) in another function; under a guard: (G) ==> (forall ...)
    invariant forall k: Int :: { loc(member(loc(block_of(ga_ga__0), k), 0), 0) } (((offset_of(ga_ga__0) <= k) && (k < (offset_of(ga_ga__0) + 3))) && (k < (offset_of(ga_ga__0) + li_v_i__1__0))) ==> (loc(member(loc(block_of(ga_ga__0), k), 0), 0).v_int == old[lh_0](loc(member(loc(block_of(ga_ga__0), k), 0), 0).v_int))
Order: after the array and range places' conjuncts, before the heap parts'; first the enclosing loops' `<=` lines, then per place (`<=` once per
index, before its first row). **Inverse:** drop every line containing `li_`; self-test header lines `// expect: .. @ L<n>` and the maps shift.

## Corpus [R]
Regeneration of `r2-final + item 3 A + rule D` (`frozen/d2`, `S/d2`) against the prototype r1 (`S/d0`). Every file with a `li_` line equals d0's
after dropping those lines (expect line numbers normalised): 36 test `.vpr` and 20 old self-test `.vpr` (lists `A/d2-li-{vpr,st}.txt`; my own cases
are the other 7 of that st list). Other d0/d2 differences are r2's and item 3 A's, not rule D's, and were not listed by me.
Changed programs (18), each a loop that stores `x[i].m` by name (every row's slot base is a `v_` local or `ga_` global):
`doc/.../memory/const_member_array.c`; `tests/memory/`: `array_struct_loop`, `const_mem_arr_forall_loop`, `const_mem_arr_loop`, `const_mem_arr_tag`,
`forall_struct_loop_fill`, `forall_struct_loop_leaves`, `forall_struct_loop_main_global`, `global_array_struct_loops`; `negative/`:
`array_struct_loop_fill_other_leaf`, `_keep_false_alarm`, `_sum_written`, `const_mem_arr_forall_loop_wrong`, `const_mem_arr_loop_vacuity`,
`forall_struct_loop_fill_wrong`, `_leaves_wrong`, `_main_global_wrong`, `global_array_struct_loop_kept_weak`.
Three of them already exercise the helper's range form.

## Runs (clang4 lane, 4 jobs; load 50 to 120 of 172)
- The 18 programs, both modes, `frozen/d2`: 36 runs, 7 to 27 s each, 436 s summed; categories and lines as expected except the one flip.
  Five loop tests, d0 against d1: 7 to 14 s on both (`A/loops-d{0,1}.tsv`).
- The 20 old self-test `.vpr` (direct Silicon): 19 as expected, `e1e2b_loop_keep_false_alarm` now `ok`.
- My 16 `loop_below_*` cases: all as expected (`A/st-d2.tsv`, 9 to 14 s). `cerastes-vir-selftest`: 6232 lowering cases, 2012 rejections, 0 problems.
  They were generated on `r2-final + item 3 A + D`, not on the newest file.

## T-D, the rows added (C programs `A/p2/`, C23 only; `A/p2-lane.tsv`)
| probe | pair? | outcome |
|---|---|---|
| `nest3` (L2 holds only L3, L3 does `i++`) | yes; `<=` on L2 and L3 | verifies |
| `nest3_written` (`v[0].x = 9` in L1) | no | the `check` fails |
| `for (int i = 1; n < 2; n++)` | yes | verifies (an annotation cannot name `i`) |
| `v[i].x = 5; v[j] = t;` (`whole_other`) | `y` at `j` only | the `check` of `x` fails (as today) |
| `v[2] = t` (`whole_const`) | no | the `check` fails (as today) |
| `v[i] = t` (`whole_same`) | yes, both leaves | verifies |
| `_Bool b; while (!b) { v[b].x = 5; b = b + 1; }` | no | the `check` fails (as today) |
| parameter index, `requires i == 1` | yes | verifies |
| `owns(ga)` helper, from `i == 1` / `i == 0` | yes | verifies / the `check` fails |
| guarded `c == 1 ? owns(ga) : 1` | yes, row under the guard | verifies |
C refuses `v[i] = f();` (question 333), so the by-object path is the self-test's `loop_below_whole_element` / `_whole_other` (aggregate stores).

## Not run
No C++20 probes (the 18 tests and the lint were not: the base lint refuses the quantified line, the lint owner's job). No `run_tests.py` run.
The new self-test cases have not been through `run_tests.py`, `lint_viper.py` or `check_parts.py`.

## Counsel calls
None.

## Left behind
No process of mine is running. `S/d-wt` (my worktree, its `lower.cpp` = current file + patch), `S/frozen/d1`, `S/frozen/d2`, `S/d0`, `S/d1`
(partial, unused), `S/d2`, and the lane's copies of `d0`, `d1`, `d2`.
