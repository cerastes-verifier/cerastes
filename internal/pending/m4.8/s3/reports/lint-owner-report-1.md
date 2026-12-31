# lint-owner report 1 (2026-12-31)

## Verdict
- Finding 1 (20 files, S21 meets M4.8): REPAIRED in the lint. 21,265 files clean.
- Finding 2 (Audit J #1, the two `const_mem_loop_owns_range_guard_loaded*` tests): STOPPED, not built. The field's name is not enough and, for the verified test, is not the cause.

## Finding 1
Cause (not what the briefing said): the 1c rule could not PARSE `assert forperm t: Ref [t.tok] :: ..`; no body held a negated contract ordering. `lint_atom_read_rows` has no reader of a framed read (it compares rows' text), so nothing to share.
Change: `_lint_negated` reads the token leak row's exemption. There a contract ordering under `!` stays refused; two offsets are compared under `!` only by a framed read's membership test; a `?:` on a cell's membership must read that cell and field, else that field's zero or the next such read. Other lines unchanged; rule 1a's reader unchanged.
Two points wider than the briefing's words: the zero is the field's (`0`, `null`, `false`), and the named place may be any address (`== loc(member(eb_2, 0), 0)` occurs).
Diff: scripts/lint_viper.py, scripts/test_lint_viper.py (class NegatedLeakRowTests), about 160 lines added. lint_mutate.py, test_lint_mutate.py, token table: unchanged. No counsel call.

Numbers
- Full lint over S/side-join1/vpr: `21265 files clean` (S/lint-owner/fulllint.log, -j 8). Run before the last change (named place may be any address); that only tightens marked leak rows, which in this corpus are the 20 lines, linted again: clean.
- Planted faults in the 20 real rows (S/lint-owner/plant.py): 124 mutants (statement under `!`, statement or bare offsets as the value, dummy 1, another cell read), 0 survivors.
- lint_mutate: rank classes over 201 files with `rank` + the 20 (--scope contracts, 3 per class and file), against HEAD's lint: 0 clean mutants, 0 regressions; `rank-row-of-two-dropped` ran no mutant (both scopes). All classes over the 20, unsampled, against S21's own lint: 0 regressions; only the control is clean. The 20 files hold no ordering, so no rank mutant applies to them.
- Suites whole, by class: 366 classes, 4,175 tests; 2 classes red (ProbeTwinTests, ReadOnlyBlockTests) only because W/build/tools/viper-tokens.jar is stale (ecaadd54fe16, source 287d7940a166); both pass in S/lint-owner/sroot with a current jar. NegatedLeakRow + PointerOrder rerun after the last edit: 46 OK. The new class fails against HEAD's lint.

## Finding 2 (diagnosis; reproduced: 10 findings, the other 13 of the 15 new tests clean, S/lint-owner/vpr15)
1. Verified test, 1 a mode, line 190: the cell refused is `v_pp__0.v_ptr_struct_0_one`, the pointer `*pp` ITSELF, not a leaf of it, and not const. Its snapshot `aw_v0__0` is the `reads(*pp)` atom's. The rule counts it as an `owns` atom's too, because it collects kinds by any name in a row, and the `owns` rows ("without owning `*pp->x`", lines 212-221) name `aw_v0__0` inside the address guard `(aw_v0__0 > none) ? v_pp__0.v_ptr_struct_0_one : null`. A lint-only repair looks possible: in that collection (`kind.update(..)`) skip a name that stands only as such a read's guard. NOT tried, no test written.
2. Unheld twin, 4 a mode, lines 144, 145, 221, 222: `>= (write / 2)` of v_int/d_int on the leaf behind the loaded root. The file holds NO `cerastes:const-leaves` word (0 occurrences: no `alloc_struct_0_one`, no witness). The field's name gives the structure, nothing in the text says which leaf is `const`. Accepting it would accept write/2 on any leaf of an unnamed structure. It needs the lowering to write the word (`aw_note_leaf_root`, src/): pending with S9, as you said.
   (The verified file's `f_of_loaded__0` head has no word either; its only word is on `alloc_struct_0_one`.)
Not done for finding 2: class tests, lint_mutate over the two files.

## Item 4: can another M4.8 lint rule meet these rows, in a program no test has
- S20 (reasoned, not probed): yes, narrowly: a new line comparing the offsets of two pointers the user also ordered, without the one-block test before it, is refused by 1a ("offsets alone behind the row").
- S19 (reasoned, not probed): `a || forall` as `!a ==> ..` is safe (antecedent not read); a contract ordering negated as a conjunct instead would be refused by 1c.
- S21 (probed, front end only, no Silicon, so "right program" is by reading; S/lint-owner/probes, probes2). All fail closed, all refused by HEAD's lint too:
  - `a < b || owns_block(q)`: refused "under a `!`" (the leak row states the `||` path as a conjunct `!(left)`, with the contract's meaning). Same for `(a[0] == 0 || a + 1 < a) || owns_block(q)`.
  - `(a < b) ? owns_block(q) : true`, `!(a < b) || owns_block(q)`: C's order in the leak row, refused "cannot read" by 1a (its reader does not read `forperm`).
- Also seen, older, not lint: `CERASTES_INVARIANT((a + 1 < a) || cerastes_owns_block(q))` with `int *a` a parameter ends in `internal_inconsistency` (record 0065 item 7), S/lint-owner/probes/ptr_order.c.

## Not run
check.sh, bootstrap, any Silicon run, the full lint after the last edit (see above), S19/S20 probes. An auditor reads the diff next.
