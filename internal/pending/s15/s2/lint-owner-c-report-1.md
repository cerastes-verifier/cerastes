# lint-owner-c report 1 (S15 session 2): Audit GL2's points

`S=$W/build/s15/s2`, `G=$S/g2-wt`, `L=$S/lint-owner-c`. All work is in `$G/scripts`; nothing touched in `$W`. No commit, no counsel call.

## Outcome
B1, B2, S1, S2, S3 (narrow form), S4 are done. Final lint: 0 reports on the base's 22,755 files and on 34,703 new files. [R]

## Files (sha256)
- `scripts/lint_viper.py` 2a3bdb50cb741c9e3241de645debb21cdd7b29f5e51c4d27eaad4cbcdbd8e40f
- `scripts/lint_mutate.py` 6f1c68350cf83e6580327c5cb082efcd04144ce92bc7d033fda860663f9cb5a6
- `scripts/test_lint_viper.py` 22061ff840f0ae9c9cc2501394baf3675e97dd07f2f1c50a43e4b8a5f8ce22d1
- `scripts/test_lint_mutate.py` 2fa434cb9bbbd35fbfe654fec8cce78879b6c28915ea58b0b77f658b9d51b5c3
- `scripts/testdata/part_g2/`: 8 new fixtures with maps (untracked like the rest of the directory; 18 fixtures, 1.5 MB): `emitted_ro_other_{param,member,element,scalar,snapshot}`, `emitted_ro_mutable_struct_beside`, `emitted_ro_struct_{false_requires,pointer_leaf}`. From il-analyst-l-c's `after5`. The ten older ones are untouched: where `contract`/`leaves` differ from today's Viper, their test sources were edited after the snapshot [I].

## What the new rules accept (positive identification) [R]
- **The other pointer** (`ro_known_address`): a name; `loc(GB(), i)`; `loc(member(A, k), i)`; `loc(block_of(A), offset_of(A) + i)`; `i` = arithmetic over numbers, names, `offset_of(A)` and cell values of known addresses. Used in the alias tests of `assert`/call lines, a framed read's test, a definition check's `(A == B)`, the empty split between a holder's rows and its call, and a split that names a `const` array beside a scalar or structure.
- **Lend amounts:** in `assert perm(..) >= A` only, a second pointer's share ` + ((X == Y) ? B : none)`, `==` only (`_held_lend_without_shares`).
- **Loop snapshot:** the place may be `loc(member(p, k), 0)` (nested too), `p` a formal (`SNAPSHOT_PLACE`). This also tightens: a plain `perm(..)` snapshot of such a place beside a held group is now refused (none in any corpus).
- **B1** (`lint_facts_row_witness`): tagged file: every global whose member lengths stand in the facts row has its entry; a type without `alloc_` is accepted only where every length is 1 (decision 0063 item 15: a structure with an array member always has its allocation). A bogus name on an all-1 global cannot be told apart, and then no table is read. The facts-line exemption from the table reading is withheld where the line's first receiver is a structure global without an entry.
- **S4:** question 380 reads `program_start`'s first `ensures`, in every file.
- **S1** (`ro_ghost_implication`): a guard row has the two exact guard forms and the pre and post of one ghost; an `(A == B)` row has one state and each structure ghost's own leaf address is A or B. Tighter than the audit's words: A and B must be places as the lowering writes them (no `loc(block_of(..))`, no arithmetic of literals), else `wf-ABsame`/`wf-ABmem` state the equality with no condition.
- **S2:** a pointer ghost's lengths are those of its field's `alloc_struct_..`, or all 1 where there is none.
- **S3:** a contradicting `requires` value row is refused only at a source position of the group's rows. `contra_req.c` is clean.
- **N4:** said in the rule comment and in `ro_ghost_implication`: `hv_g` only.

## For the orchestrator
1. **Three edits that were refused are now clean, by S3's narrow form:** `audit-gl/edits/vacuous-holder-value.vpr`, `audit-gl2/edits/c-requires-v6.vpr`, `c-requires-v6r.vpr`. Each puts a wrong value in a row at a CLAUSE's position, which is a user's false `requires`. Your "refused stays refused" and the S3 decision cannot both hold for them. Every other previously refused edit of both audits stays refused (352 and 246 files compared with the pre-change lint).
2. **S4 closes two listed admissions; I turned their tests into refusals** (`WitnessTests`): `test_a_real_texts_global_entry_renamed_is_refused_at_the_facts_row` (Part W A1) and `test_lw2_g1_a_structure_globals_group_restated_consistently_is_refused` (question 439, listed for the owner: now closed; `gp.a[3]` no longer lint clean). No base file changed verdict.
3. **S3 also changed two row tests** of `ReadOnlyScalarBlockTests` / `ReadOnlyStructTests`: the contradicting row is now placed at the group's position (refused) and at a clause's (clean).
4. **`audit-gl2/edits/oobHK-5-othertype.vpr` is still clean:** the entry names the other real type with that type's length. The older admission the audit names; Commit 3's lint refused this file only because it knows no structure block. All other `oob*` are refused.
5. **B2 had causes beyond the audit's two:** the share sum in lend rows (older: the lint of `9e83b3fe0d` refuses the `const` ARRAY form too), il-analyst-l-c's empty splits between rows and call, and his member-place loop snapshot (`cstg_lendp_loop{,_vacuity,_wrong}` were refused by the lint as it stood: with this lint they are clean).
6. **Older false refusals, not fixed:** (a) a holder of a `const` array that reads an element beside a pointer lent twice (`L/p/parT.c`): 3 rules still report, as the `9e83b3fe0d` lint does on the base binary's Viper; (b) a mutable array of structures without an array member beside a `const` array (`L/p/arrst.c`): `no alloc_struct_1_P` and `rows of GB_M stand out of place`, the same under Commit 3's lint.

## Proof [R]
- Base regeneration + self-test files: 22,755, 0 reports (`L/final-base.txt`).
- 34,703 files, 0 reports (`L/final-new.txt`): `const_stat_*`/`const_obj_*` tests regenerated with `after5` (458), `audit-gl2` vpr + st, il-analyst-l-c `regen-base5` and `st`, `g1a_vpr`/`g1a_st`, fixtures of part_g1 and part_g2. All 43 audit probes of `c2`/`c3` and 9 scalar probes of mine are clean.
- Mutation, every `ro-*` class, unsampled, both scopes, part_g1 + part_g2: 0 regressions; the only clean mutants are 14 `ro-value-changed`, each an initial value of a `const` array that no method holds (record 0041 item 3) (`L/mut-{contracts,trusted}.txt`). The snapshot fixture: the `held-*` classes too, 0 clean.
- `witness-*` crossed with Commit 3's lint on `audit-gl2/c`, both scopes: 0 regressions (the audit had 4).
- New mutant classes `ro-st-wf-equate`, `ro-st-wf-pointer-count`; fixed a no-op `held-cond-changed` mutant on a nested place (4 "survivors" were the unchanged file).
- Tests: 204 tests of the affected `test_lint_viper.py` classes on the final files OK; a wider 832-test selection gave 2 failures caused by my editing the lint under it (`inspect.getsource`), both classes rerun OK; `test_lint_mutate.py` RoClass, RoCell, RoSt, Held, Witness, Lend classes OK (RoSt, Held rerun after the last edit of the mutator).
- NOT RUN: the whole `test_lint_viper.py` and `test_lint_mutate.py` suites (waiting for your word); `run_tests.py`; Silicon (no new claim needs it).

## Processes
None of mine is left.
