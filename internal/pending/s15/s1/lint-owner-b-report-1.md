# lint-owner-b, report 1 (S15 session 1, 2026-12-25)

## Outcome
Done, all four: `fz_arr_T`; the capped amount of a loop's written `reads` atom; Audit LL's two holes and its class list; the evidence on the final lint. Not reviewed by anyone since Audit LL: the rules added for its findings are new code. [R]

Final files, sha256 [R]:
- `scripts/lint_viper.py` `7603c9810fd08e794507d46b499ec51fb53759c296201809e3e97d34ace373e8`
- `scripts/lint_mutate.py` `4f620c1b63d2341fe5b4dc4a328fa2218c04723815c61cf12d5bcd08e9a7a5d6`
- `scripts/test_lint_viper.py` `3a5e2be2267b90dbd1ae542c3b69666897c4c7e78f62de414cd74a4466858f1e`
- `scripts/test_lint_mutate.py` `01642279c36b439706bbf84d46cef35048060f0668f3a302be0d3eb4c18fcf45`
- `scripts/testdata/freezes/`: 23 emitted texts (new directory, untracked).

## Evidence on the final lint [R] (logs `lint-owner-b/final-*`)
- `lintcmp` against the base lint over `base/vpr`: 16516 files, 0 newly refused, 0 new lines, 0 gone.
- `l4/vpr`: 16670 files clean. `l4/st`: 5457 files, the one line is "no MANIFEST" (a self-test directory has none).
- Frozen programs regenerated with the 12:52 build (`lint-owner-b/regen`, the three listed-limit pins among them): 200 files clean.
- Mutants, every freeze class: 1412 program texts (`l4/vpr` and `regen`) 22382 mutants; 90 `cof_*` and 23 fixtures 4772 mutants. **No survivor.** (86 of them are refused by another rule of mine than the one their class was written for.)
- `test_lint_viper.py` 3112/3112, `test_lint_mutate.py` 169/169, 0 failures, in `run_selftests.py`'s units (`lint-owner-b/suites.py`: its table cut to the two suites, its "every suite on disk" check switched off). `PartESarrGlobalTests` is a unit of its own there and passes, so there is no red order to show on the base.
  `test_lint_mutate.py` ran partly beside a last edit of `lint_mutate.py` (one helper of the audit classes); `TestFreezeClasses`, its only reader, was rerun on the final file. `run_selftests.py` itself: not run.
- `TestFrozenLocals` 62, `TestFreezeClasses` 2. 13 copies of the lint with one check removed each: `TestFrozenLocals` failed on all 13 (run before the Audit LL rules; those have no such run).

## What the rules accept [R: scripts/lint_viper.py, the block "Frozen `const` locals"]
- `method fz_arr_<t>`: its whole text (`freeze_method_text`), body and empty `decreases`, no trusted tag, once per type, only where called. A call only as a freeze: `fz_arr_T(r, N)`, `r` an allocated local or a `fz__` temporary bound once, `N` a literal, read as two ranges and compared with the allocation; its map entry `internal`. A quantified `exhale` is no freeze.
- Freeze, exit, row: each conjunct one `acc(..)`, each disjunct one `perm(L) !=/== write|write / 2`, one per field.
- Between the allocation and the declaration's freeze (`_initialization_problem`): each cell stored once at most (an array element by a constant index); no address of the local bound to anything but a lowering temporary or handed to a call.
- A frozen local: assigned only by its allocation; has at least one scope exit; its liveness cell is exhaled only in one.
- The row of a store behind a freeze is read whole.
- `aw_v`/`aw_d := T ? (write / 2) : perm(R.f)`, T = `(write / 2) < perm(R.f)` or `(!(N)) && ..` with N the atom's own "on no automatic place"; only a `reads` atom (entry rows `> none`), only behind the freeze of a local with a cell of that field, only both lines of the pair together.

## Differences from what was asked, for your ruling
1. **A copy into the local is allowed** (`copy_arr_*`, the local's array as destination), counted as the one store of those elements. "No call argument but `zero_arr_*`" would refuse `const struct S v = u;` with an array member (probe `lint-owner-b/probe/cp.c`, fixture `copy_struct`).
2. **A field read is no use of the address** (`held_v_p__1 := .. v_p__1.v_ptr_int ..`, the ghost of an owning local): "on no right-hand side" refused 27 freezes of `l4/st`'s `cof_owned_*`.
3. Stricter than the auditor's rule: a store into the local before its freeze must be into a cell or a constant index of one of its arrays.
4. The pinned `fz_arr_` methods are blanked and taken out of `decls` for the older rules (`FreezeView.methods`, a few lines in `_lint_vpr_once`, which is not on S14's list; one in `lint_fn_cells`): besides the global facts and the quantified shapes, the leak rows behind `label l_end` and the function-pointer row rule read every method with a body.
5. Exits: demanded to exist, not per path.

## Owed, not my files
- `scripts/viper_mutate.py`, class `exhale-dropped`: finds `^\s*exhale ` only, so an array's freeze is outside the mutation lane (counsel report 1, change 5). Not built (checked: the file is unchanged).
- Record 0078 item 13 should name: the initialization rule, the capped amount, the exit that must exist, the call's category.

## Sentences for `internal/notes/s9.md`
**`lint_freezes` (record 0078), what it does not see.** (1) That a frozen local is exactly a `const` object. (2) A freeze that stands behind a forbidden FIRST store into a cell the initializer does not write (`const int k;`) passes and fails open; one in front of the initializer's last store passes and fails in Silicon at that store. (3) A frozen local's exits are demanded to exist: one of several dropped whole passes, as for every scalar local. (4) As before this record: a loop's permission row dropped; an entry or back-edge row at `write - write / 2`, `epsilon`, a `kl_` amount or fewer slots than the array has; a jump to another `switch`'s break label. (5) A loop's amount: that a cap was needed is not derivable, so a pair without it reads as before and fails in Silicon; a guard cut to its last conjunct passes (the amount never exceeds what is held). (6) A trusted tag parted from `fz_arr_T` by a blank line passes; the body stands, so nothing is assumed.

## counsel calls
None. Processes left running: none. Verifier runs: none.
