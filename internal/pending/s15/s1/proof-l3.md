# Proofs for Commit 1 over snapshot l3 (edg-backend-d)

Snapshot `a5842056de` (`refs/tmp/s15-s1-l3`), frozen `frozen/l3`, checkout `l3-wt`; baseline `base/` = `25b1b3e113`. Run 17:35Z to 17:47Z with `tools/proof.sh l3 $S/l3-wt l3 10` (outputs `l3/`, logs `l3-logs/`). All [R].

| Proof | Result |
|---|---|
| (a) self-test | 5450 lowering + 1712 rejection cases, 0 problems; `tools/cmpreg.py base/st l3/st`: all 10,734 baseline files byte-identical, 166 new. Against `l2/st`: 38 files differ and 22 are new, all `cof_*` |
| (b) regeneration | 16670 expected, 16668 written, 2 missing (below); `tools/unfreeze.py base/vpr l3/vpr` (`edg-backend-d/unfreeze-l3.log`): 16516 baseline `.vpr` compared, 40 files of 24 programs changed, **0 not explained**, maps included; only in base 0, only in new 152. The 40-file list is line for line l1's (T-L's 16 plus the 8 of `tests/run_contracts/`) |
| (c) rejections | `rejections.py` rc 0 (no header mismatch). `base/rejections.txt` to `l3`: only the 6 files that left `negative/` (the plan's 4 flips + 1521's 2) and L23 of `fnptr_cell_reject_const_struct_local.c`; every added line is a `const_obj_*` test. `tools/cmptexts.py base/rej-out l3/rej-out`: 6307 common, 2 differ (the struct_local two), only in base 11, only in new 38 (new tests). **No newly refused existing program** |
| (d) verdicts of the 24 changed programs | frozen l3, each mode of its header (`edg-backend-d/tl-verdicts.log`): every one as its `expect:` lines say (17 `verified`, the rest the same category and line). The three `rc=2` lines there are `.cpp` run-contract files my script also ran as c23; their c++20 runs verify |

## The 2 missing files: a new test's text as of the snapshot
`tests/memory/const_obj_local_jumps.c` (both modes) had a `get` call inside `CERASTES_CHECK` in the snapshot (`call_in_annotation`); the tree's text was corrected afterwards. Four new tests changed after the snapshot (`const_obj_local_{arrays,jumps,owning}.c`, `negative/const_obj_local_beside_list_wrong.c`): regenerated from the tree with `frozen/l3`, 8 expected, 8 written.
`src/` of l3 was the tree's when the proof ran; `scripts/test_lint_{viper,mutate}.py` differed (no part of this proof).
