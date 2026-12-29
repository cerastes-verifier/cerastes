# Audit EL (Opus), S15 session 6: the lint of Part E, snapshot refs/tmp/s15-s6-e2

**Verdict: FAIL on one item, B1, and only by the letter of the brief's second blocking clause: a sentence is missing in the record.** I found no edited text that
hides a wrong program and that the record says the lint sees. With B1's sentence written, this is PASS with should-fix.

Lint: S/e2-wt/scripts (identical to the ref). Oracle: S/base-wt/scripts. Tool: S/frozen/e2. Paths below are under S/audit-el/. Edits: m1.py to m14.py (by hand), m15.py (lists a mutator's survivors); edited texts that passed: mut/.

## Blocking
**B1. A `const` leaf's row may now be read through a temporary, and record 0078 gives no reason.** `scripts/lint_viper.py` `const_place(.., bound=)` (12421), `binder` and `CONST_DECAY_RE` in `_const_body` (12685 on).
- Seen: in the old fixtures `cm_global`, `cm_heap`, `cm_lend_global`, `cm_lend_param_unsaid`, `cm_local`, `cm_two` I bound the base of a `>= (write / 2)` row to a fresh `t__99` or `fz__9`: the base refuses all of them, the new lint
  accepts all of them (`python3 -W ignore m7.py`, lines "BASE REFUSES, NEW ACCEPTS"). The word "temporary" does not occur in record 0078; `t__`, `fz__` and `ga_` do not either. `t__N` has its cause in `notes/m4.8.md` (`lint_gcall`), `ga_g` in the lint-owner's report 2.
- Harm: none found. The reading is right (one assignment in the method, above the row; twice, below, null or another member are refused), and the row is an `assert`, so it gives no permission.
- To close: one sentence in item 13 for `t__N` and `ga_g`. For `fz__N` no text of the tool needs it (it comes in because `FZ_TEMP_RE` matches both): refuse it, as `_frozen_exit` already does for an exit's rows.

## Should-fix
**S1. A late freeze of an array without an initializer passes, and Silicon does not see it.** `_initialization_problem` (13502). Older in kind: the base accepts the same edit on a scalar structure, and `notes/s9.md` ("A freeze that stands too late") lists it as open. Part E makes it matter more.
- Program p/n4.c: `struct item u[2]; *(int *)&u[0].id = 9; u[0].count = 1;`, the freeze and its two rows moved behind the last store: lint clean, and Silicon verifies it ("finished verification successfully", sil/n4.log). It also passes behind a user's `check` (N1_very_late).
- Why more: a `const` array without an initializer is rare; `struct item u[2];` followed by ordinary member stores is the normal form.
- s9.md says only "exactly the next element" passes. For arrays of structures any later element passes (`u[2].id` after `= {{1, 2}}`: Z2new_late_behind_skipped_element; the base's `fz_sarr` alike).
- Cheap repair: with no `zero_arr_*` fill, the stores in front of the freeze cover every cell of the array or none. Until then: correct s9.md. The net today is the must-fail test `const_mem_arr_noinit_store.c`.

**S2. Refusals of right texts (all older).** No new one found. Each was refused by the base's lint on the same program without `const`:
- a global array of structures whose element's type has no `alloc_<E>` ("no `alloc_struct_0_item` method of the file declares", 0064 item 17): e02*, l02, l03, l06, v01, my x4. Compared on the base: e02a, e02c, e02m0, l02, l03, l06, v01, with the same counts for the last four; the others show the same message only.
- a global array whose element has an array member ("row group of a matrix global"): m02, my g1.cpp; `owns_range` over several element types: e03; a by-value structure through a function pointer: d01; `return` behind a loop with a `break` that declares an array: my x3.
- `reads_range` of a `const` array whose callee reads an element (RO5): lint-owner/ro5/m.c, refused on the base. The snapshot's `const_mem_arr_ranges.c` avoids it; the draft in S/drafts does not.
Part E lets users write these forms with `const` members, so m4.8.md should list the first two as well.

## Notes
- N1. A word that names one leaf too many is accepted where the unit has neither an allocation nor a leaf table that contradicts it: `struct_0_item=0:int,1:int`, `..,7:int` (no such member), `struct_1_shelf=0:int` for `0_0:int` (m12.py K1, K2, K4 to K6, K8). With it a half on the
  mutable leaf in both lists passes too. It fails closed (K5: Silicon refuses the callee's store). The base accepts K4 to K6 alike. "Each entry a leaf of the type" is therefore not fully checked.
- N2. A unit whose every head lacks the word, whose `program_start` says `write` and whose trusted text lacks the phrase is clean (m1.py G9c). This is the limit the record admits (only the word says what is `const`); the two must-fail twins are the net.
- N3. An atom at `write` on a `const` leaf in both lists is clean (X7_const_write_both_lists), on the base too. The record does not claim the lint sees it; the caller's precondition does, where the function is called.
- N4. A caller's `assert forall` row at the half on a mutable leaf, or over a temporary bound to another array, is clean (X9, X10), on the base too. The call's own precondition asks the amount. My Silicon run of X10 did not finish in 100 s, so this is by reading.
- N5. My x1.c (2085 lines of Viper) takes the lint more than 60 s; the base takes more than 60 s on it without `const` as well (`lint_quantified_rows`). x1 is therefore not linted.
- N6. `lint_mutate.py` runs no `cm-` or `freeze` mutant with its default scope: it printed an empty table and "regressions 0". Use `--scope contracts`; an empty table should be an error.
- N7. `cm-word-*` survivors: `struct_2_hold2` in e09, a type the program never uses. `freeze-array-swapped` in e07: `fz__0`, bound on the other path to the same member. `cm-row-temp` in const_mem_arr_static: N4's row.

## Tried and held (expected refused, got refused, unless said)
| attempt | sites | result |
|---|---|---|
| `program_start`, array and member array: `v` or `d` at `write`, spelled `write`, `write / 1`, a sum; the half twice, in one row or two; element 0 once more; a half in the liveness or a value row | m1.py, 2 x 13 | refused |
| every half of `program_start` to `write`, one at a time: C++ external and `static` globals, depth two, a `static` local, a scalar beside the array | m14.py, g2.cpp, 34 rows; x2, 8 of 8; c01b, 2 of 2 | refused |
| the word: dropped on one head, another leaf, another type, another suffix, an outer entry dropped or moved | m1, m2, m4, m12 | refused |
| the freeze: count short or long (also with every row made to fit), twice, gone, gone with its method and halves, too late behind a second store | m2.py L1 to L4 | refused |
| the freeze of another type: two element types of equal shape, member arrays exchanged, a local by the other type's method, one of two member arrays forgotten with its halves | m4.py X1, X3 | refused |
| the method `fz_carr`: a flag's half or value dropped, no body, a trusted tag, `requires` at the half, `ensures false` | m2.py L8 | refused |
| an exit's flag cells: whole, gone, their row gone | m2.py L7 | refused |
| a `const` array or structure frozen in its `const` members only | m8.py | refused |
| a freeze forgotten beside a matrix member | m6.py | refused |
| `zero_arr_<E>` asking half of a `const` leaf, or nothing | m3.py Z2 to Z4 | refused |
| a half on a mutable leaf in both lists; one amount in `requires`, another in `ensures` | m4.py X6, X7b to X7e | refused |
| a store into a `const` leaf behind the freeze, without its row or with a row at the half | m2.py L9 | refused |
| a loop's rows of a local and of a global at `write`, at another share, of a mutable leaf at the half | m9.py | refused |
| `lint_mutate.py`, `cm-*` and `freeze-*` (no `freeze-share-*`), at most 8 for each class and file, over 14 of my texts | mm1.log, mm2.log | 6 clean mutants, all in N7 |
| the same classes (all, at most 10) over the 15 old `cm_*` fixtures against the base | old.log | 0 regressions |
| right texts: 70 lowerings of the snapshot's tests and page example, 31 in C++20, x2, y1, y2, z1, w1, g2, k1 | vt.log, v20.log | clean |
| test classes ConstArrayLeafTests, ConstLeafTempRootTests, ConstMemberTests (27), CmCarrClassTests, CmClassTests (3) | | green |
| the lint-owner's corpus run (old copy of the lint) | base-lint/done.* | 26 of 26 slices rc=0; read, not rerun |

## Not reached
- The full `test_lint_viper.py` and `test_lint_mutate.py` of this snapshot. The lint-owner's full runs are of the copy with Part W's patch; both still ran without a failure when I looked.
- The base corpus under the final lint (the loop-row rule came after that run); `freeze-share-*` mutants on new texts; `viper_mutate.py` beyond reading its diff; Part W's patch.
- The pointer constants of an element: the lint does not claim them; I did not look for more.
- Side effect: my first runs left compiled Python files in S/e2-wt/scripts/__pycache__ and S/base-wt/scripts/__pycache__ (ignored by git).
