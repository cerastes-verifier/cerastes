# lint-owner, report 2 (S15 session 6): Part E's lint on the tool's real output

Outcome: items 1 to 3 are done; item 4 is clean as far as it has run and still runs (13 of 26 slices). One gap in the nets needs your decision (A). Part W's rules are NOT started (context).

## A. Decision for you: a local array that is only used locally has no net for a forgotten freeze
`E`'s word `cerastes:const-leaves` stands only on `fz_carr_<E>` and on heads that name `E`. In a unit where no other head names `E` (`const_arr_local`), a lowering that forgot the freeze would also drop the method, and with it the word: the call, the method and the half of every exit and loop row gone lints CLEAN (hand mutant, `mut/hand/run_nets.py`). No row of Silicon's would see it either. Member arrays (the outer structure's word), global arrays and parameters are caught.
Not a wrong program today (the tool does freeze); the store twins are the only net for this site.
Fix, if wanted: the lowering puts `E`'s word on the head of `alloc_arr_<E>` (also `zero_arr_`) and `_const_required` in the lint names it. It is a change of record 0078 item 13 and of the texts of `const` arrays of today, so I made neither.

## Item 1 (global array loop): done
`CONST_DECAY_RE` in `_const_body`: `ga_g := loc(GB_g(), 0)`, the same name `g` on both sides, one assignment in the method, above the row. All of il-analyst-L's probes lint clean. Mutants: `cm-row-temp` now also binds `ga_` to null and to another global's block; unit test with "assigned twice", "bound below the rows", "another block".
Added one rule the record states and the lint lacked: a loop row at `write` on a `const` leaf of a global (`GB_`/`ga_`/temporary bound to one) is refused. Silicon refused it anyway. Class `cm-global-loop-write`.

## Item 2: real texts
- Drafts lowered with `frozen/e1` (83 files, 9 rejections) and the 13 `const_arr_*`: all lint clean except `const_mem_arr_ranges` (both modes). This is OLDER than the session: the variant with a non-`const` `int id`, lowered by `frozen/base`, is refused by HEAD's lint with the same message (record 0075 item 11: the address of an element of a `const` array inside the framed read of a range lend, `ids(cg, 2)`). Not changed. The test `tests/memory/const_mem_arr_ranges.c` has it: its verification will fail at the lint stage. Choose: drop `ids(cg, 2)` there, or a lint repair (a widening of rule RO5; needs care).
- The new tests in the tree (143 lowerings, `frozen/e1`): lint clean but the same two. 8 lowerings of `verified` tests were REJECTED by the e1 binary (e.g. `const_mem_arr_const_whole`, `_result` in c23; `_loop` in c++20): for test-mutator, unless e1 is older than the fix.
- Mutants `cm-*` and `freeze*` over 46 draft/self-test files: 0 survivors. Over 22 probe files: 2 survivors, both `freeze-type-swapped` in `b/l3.vpr` between `fz_sarr_struct_0_item` and `fz_sarr_struct_1_all`, whose bodies are identical (an equivalent mutant; not a `carr` text).
- Nets: `program_start` at `write`, both paths: refused. Freeze call gone / count short / method short a leaf: refused. Freeze gone with all shares: refused for a member array, not for a local one (A). Exit and loop rows at another leaf's amount: refused. Word entry missing or invented, outer and element: refused. Atom's half on a mutable leaf, either list: refused.
- Not refused, and Silicon sees each (they fail closed): a kept-value row moved to a mutable leaf (an invariant, proved by Silicon; the lint cannot know what the loop writes); a caller's range row weakened to `write / 2` on a mutable leaf (the call's precondition asks the amount).

## Item 3: tests
- Fixtures (tool output, map paths made neutral): `scripts/testdata/part_sp/cm_carr_{local,member,global,range,loop,gloop,gmember}.vpr{,.map}` (228 KB with maps).
- `test_lint_viper.py`: class `ConstArrayLeafTests` (10 tests). `test_lint_mutate.py`: `CmCarrClassTests`; the sorted class list and one "seen" assertion of `CmClassTests` updated for the new class.
- Green: `ConstArrayLeafTests`, `ConstLeafTempRootTests`, `ConstMemberTests`, `CmClassTests`, `CmCarrClassTests`, `TestFreezeClasses`, `TestFreezeSarrClasses`.
- Not run: the other classes, `run_selftests.py`, `check.sh`, any verifier run.

## Item 4: the base corpus (25934 files of `base/vpr` and `base/st`)
- The 372 files with a `const` word: clean under the FINAL lint. The 320 files of `e1/vpr` with a word: clean too.
- The whole corpus: 13 of 26 slices done, all clean, under a copy taken before the loop-row rule (that rule reads only files with a word). Still running, detached (`setsid`, `CERASTES_JOBS=1`), about 45 minutes more at load 49:
  `ls S/lint-owner/base-lint/done.* | wc -l` must reach 26; `grep -L "^rc=0" S/lint-owner/base-lint/done.*` must print nothing. If it died: `S/lint-owner/base-lint/run.sh` goes on from the done files.

Files changed (mine only): `scripts/lint_viper.py`, `lint_mutate.py`, `test_lint_viper.py`, `test_lint_mutate.py`, `scripts/testdata/part_sp/`. No counsel call. State: `S/lint-owner-state.md`.
