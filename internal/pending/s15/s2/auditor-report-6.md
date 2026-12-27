# Audit GL3 (Opus): the lint's fixes after Audit GL2, snapshot fb360787da (diff from 875773d538, scripts only)

`$S/audit-gl3` = here. Lints: new = 2a3bdb50 (`gl3-wt`), gl2 = 79024d94, C3 = dc0364ec (taken from commit 9604346b7e into `c3lint/`: `$W/scripts/lint_viper.py` was replaced by the new lint at 18:13:28 while I worked; my results after that use the pinned copy). Silicon: the pinned jar, one run at a time through `memrun`. Every claim is output I produced [R] unless marked [I].

## Verdict
**One blocking point, a false refusal (fail closed, not unsound): the lint refuses two of the snapshot's own tests, so `check.sh` would be red.**
**The one question, by the letter: yes, one shape (S1).** B2's widening lets a `__wf` row through that the previous snapshot refused, and a division by zero then verifies. I do not rate it blocking: `requires false` and `requires hv_0_post == 6` in a `__wf` are clean in the new lint and give the same (the S9 admission, Audit GL2's yardstick for its S1). It is a small fix.
B1, S2 and S4 of Audit GL2 held; a hole that all three lints share is left in S4's comparison (S2 below).

## Blocking
**B1. `const_stat_struct_lend_loaded.c` and `negative/const_stat_struct_lend_loaded_wrong.c`, both modes: 2 reports each** (4 files of `$S/pg2b/vpr/tests/memory/`, printed by the final binary; the command line `gl3-wt/scripts/lint_viper.py` says it too: "2 problems in 1 files"). gl2 gives the same 2 reports.
 - Line 235 "rows of a read-only block's group stand at a `return` or before a call ..", line 264 "the call of `f_holder__1` .. asserts the rows of their groups first".
 - Cause: `ro_empty_split` does not know a pointer LOADED from a cell. The lowering writes, between the holder's rows and the call, `if (lvloc(block_of(v_q__1)) == lvloc(block_of(v_q__1.v_ptr_struct_0_triple))) { }`; `ro_known_address` has no form `A.v_ptr_<t>`, so the split ends the window and the pending rows are dropped.
 - Fix, tried in memory (`trial2.py`, T3): in `ro_empty_split` ONLY, accept `A.v_ptr_<t>` of a known address `A`, and its liveness term. An empty split assumes and runs nothing. Do not put it into `ro_known_address`: that also feeds the assumed `__wf` rows.
 - With T3 and T1 (below): 387 files (every `const_stat_struct*`, `cstg*`, `rosg2*` of `pg2b`, GL2's `c` and `c2`, the fixtures, my probes), 0 reports. Add a fixture of this shape.

## Should fix
**S1. An address of the SAME structure in another spelling passes as "another object's address" in a `__wf` implication row** (`ro_struct_wf_row` through `ro_known_tests`; `ro_wf_place`). `edits/wfj-true-index.vpr`: one added row, always true, that gives the formal's ghost K.m's value 6 where `*p == 5`:
`requires (loc(member(loc(GB_K__0(), 0), 1), 0) == loc(member(loc(GB_K__0(), 0), 1), (res - res))) ==> (hv_0_post == hv_g0_m1_post)`

| file | new | gl2 | C3 | Silicon |
|---|---|---|---|---|
| `c/wfj.vpr`, unedited | clean | clean | 15 (every const structure) | fails at `100 / (*p - 5)`, as it must |
| `edits/wfj-true-index.vpr` | **clean** | refused (1: this row) | refused (15) | **verifies** (4.5 s) |

 - Also clean: the zero index on the inner `loc`, `(0 * res)`, a nested member's (`wfn-nested-true*`). `(0 + 0)`, `loc(block_of(A), offset_of(A))`, `|| true`, another leaf's address and a scalar's block are refused.
 - Fix, tried (T1): once the structure's own addresses are taken out, a condition that still holds `loc(member(@adN, ..` or the block's name is refused. All five edits are then refused; the 387 files stay clean.
 - Older and looser, not from this diff: the FORMAL's ghost is tied to no side. `(p_q__1 == K.m) ==> (hv_0_post == hv_g0_m1_post)`, `hv_0` being `*p`'s, is clean, and gl2 had no report for that row. `hv_<n>_m<k>` names its place, so it can be tied like `hv_g`.

**S2. Question 380 compares (k, N) without the member's PATH** (`lint_contract_length_counts`; old, in all three lints; now also the only check of a `const` structure's lengths). `struct In {int b[5];}; struct Q {int a[3]; struct In in;}`: `a` and `in.b` are both member 0, so `a` may have length 5.

| file (`a` at 5 in all rows, two zero cells added) | new | gl2 | C3 | Silicon |
|---|---|---|---|---|
| `edits/nestK-a5.vpr`, `const` M | clean | clean | refused (46, the shape) | **verifies** `M.a[4] == 0` (11.8 s) |
| `edits/nestM-a5.vpr`, mutable M beside a `const` array | clean | clean | clean | **verifies** (12.4 s) |
| `edits/nestU-a5.vpr`, mutable M, no tag | clean | clean | clean | **verifies** (4.5 s) |
| `c/nestK.vpr`, `c/nestU.vpr` unedited | clean | clean | - / clean | fail at the bounds row |

 - No regression, but the docstrings of `lint_facts_row_witness` ("question 380 then holds the lengths to it") and of the flipped admission LW2 claim more than is checked.
 - Fix: `ro_alloc_lengths` already reads the paths. Per global whose entry names a type with an allocation, the set {(path, N)} of the facts row must EQUAL the allocation's. In `pg2b`'s 23,240 files: 296 globals equal, 628 of a type without an allocation, 0 differ, 0 without an entry (`fix.py`), so the rule fits every real file, tagged or not. Tried on tagged files (T2 in `trial.py`): it refuses `nestM-a5` and `nestK-a5` and adds no report on 306 files.

## Notes
- N1. S3's narrow form is "not the group's position", not "a clause's position": a contradicting row at 1:1 is clean (`edits/str-K-at-1:1.vpr`, `str-S-at-1:1`; gl2 refused both). A row with no entry and a row at the group's position are refused. So a stray row of the lowering can hide at a clause's position or at any other. This is the decided form; `requires false` and `(..) && true` at the group's own position are clean as well, so little is lost.
- N2. `_held_lend_without_shares`: "the demand is never smaller than the chain" is not so. `assert P >= (none + ((X == Y) ? CHAIN : none))` is clean (gl2 and C3 refuse the unedited row too, their B2 gap), and so is a share whose test names the wrong address. Harmless for soundness [I]: an `assert` gives nothing, the callee's `requires` demands the permission, and dropping the row whole is an older admission. Correct the text, or require the chain outside the shares.
- N3. Fixtures: `struct_loop`, `struct_states`, `struct_static_local` and `other_snapshot` are byte for byte what `pg2b` has (comments apart). NOT what the final binary prints: `struct_arg`, `struct_beside`, `struct_split` (2, 2 and 4 empty splits missing) and `struct_contract` (3 lines). `struct_leaves` differs in 150 lines, so its test's source changed since [I]. Not determined for `struct_mix`, `struct_reads`, `mutable_struct_beside`, `other_{element,member,param,scalar}`, `struct_false_requires`, `struct_pointer_leaf`: they match only files of the lint-owners' own runs. Regenerate them all with `frozen/g2b`; the missing splits are the shape of B1.
- N4. Mutation classes: `ro-st-wf-equate` spells the same address as `0 + 0` and `block_of/offset_of` only; add an index that reads a name (S1). No class exchanges a length for that of another member with the same index (S2).
- N5. Two listed admissions of `test_lint_viper.py` (Part W A1; LW2 finding 3, question 439) became refusals through S4. Both only tighten; question 439's entry should say so, with S2's rest.
- N6. An entry that names the OTHER real type with that type's length is clean in new and gl2 (`oobHK-5-othertype`), as Audit GL2 listed.

## The brief's points
1. **B1: held.** Every `oob*-5*` edit is refused but `othertype` (N6). `oobM-5` and `oobM-5-dropped` are now refused too (C3 and gl2: clean). Dropped, bogus, renamed, doubled and moved entries, two globals of one type (`str-entry *`) and arrays of structures (`arrM-*`): all refused.
2. **S1, S2 of GL2:** the guard row and the pointer ghost's row held (another ghost, guard dropped, length as a ghost, null, another object's address: refused). The `(A == B)` row: S1 above.
3. **S3:** N1. **S4: held** but for S2 above; a second length row in `program_start` is refused.
4. **Classes and fixtures:** N3, N4.
5. **Earlier edits** (598 files, `cross-edits.txt`): refused by gl2 and clean now: 3, all contradicting value rows in a `requires` (`vacuous-holder-value`, `c-requires-v6`, `-v6r`), S3's decision. Clean in gl2 and refused now: 29.
6. **B2's shapes** in statements and splits: `!=`, a body, an `else`, a conjunction: refused. GL2's `c2` and `c3` files: 0 reports.
7. **Real files:** 1,626 of `pg2b` and GL2's probes (all tagged files, every 60th of all): only B1's 4 reported.

## Not reached
The two whole suites (yours; the log of `test_lint_mutate` ends in `rc=143 23:11:02`, a run that was killed, not by me; a run was live at 18:13). The whole base with the new lint. `pg2b` whole is your run (`orch/lintall/all.txt`, read): 28 problems in 23,240 files, 8 of them B1's; the other 20 are MANIFEST notices (files listed and not there, no MANIFEST in `st`). T1 to T3 on the whole corpus. The loop snapshots of a parameter's member (read only: an invariant is proved [I]).
