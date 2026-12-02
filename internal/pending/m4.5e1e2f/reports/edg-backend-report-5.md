# edg-backend report 5: the 26 hand-written witness entries of the lint fixtures, checked from source

Run 2026-12-01 21:20-21:35 UTC (window table, lane work 32 jobs; one emission run, 3 s). Emitted with the j1 build in lane work: `build/cerastes verify <src> --std=<mode> --keep-vpr=<out> --cerastes_verify_selftest=silicon_timeout`
(the regen_vpr.py path: Silicon is not run; every run exited 3 with the hook's message), from copies of the sources in ~/cerastes-e1e2/work/build/e1e2f-t5/src/. Fixtures read with `git show refs/tmp/e1e2f-lint34:scripts/testdata/<dir>/<name>.vpr`.
Lane work's HEAD was dd64ebc8a (tm02: j1 plus test files only; `git diff 5946262b3 HEAD -- src include CMakeLists.txt cmake` is empty) and build/cerastes is j1's (built 17:43 UTC, never rebuilt since): the emission is j1's. No fixture or file of the repository was edited or overwritten.
Comparison (build/m4.5e1e2f/t5/cmp.py, run on the box host): per method, the head line (`method ...`/`function ...` at column 0) of the fixture against the same method's head line of the emission: the set of entries after `// cerastes:struct-types`, and None against None
where no comment is due; plus strip-equal: the whole text of both after removing the comment, byte for byte (informational). No source had a mode line or options; c23 for the .c files, c++20 for G2.cpp.

## Result: all 26 sources found; **in all 26 the entries are equal on every method** (no method present in only one of fixture and emission; no method with a comment on one side and none on the other).
Strip-equal: 22 yes, 4 no (older encoder text, below).

| fixture (dir/name) | source found | mode | methods compared | entries equal? | strip-equal | notes |
|---|---|---|---|---|---|---|
| lint_step/real_five_global_shapes_g2 | ~/cerastes-e1e2/lint/build/audit-A1/lintsrc/G2.cpp | c++20 | 4 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| lint_step/real_gelem_copy_global_source | ~/cerastes-e1e2/work/build/e1e2e-lint3/probes/p7.c | c23 | 4 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| lint_step/real_gelem_copy_member_from_global | ~/cerastes-e1e2/work/build/e1e2e-lint3/probes/p8.c | c23 | 5 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| lint_step/real_gmatrix_beside_a4 | ~/cerastes-e1e2/lint/build/audit-L3/pa/a4_gmatrix_beside.c | c23 | 4 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| lint_step/real_onetable_f2 | ~/cerastes-e1e2/lint/build/audit-L3/pf/f2_one_table_control.c | c23 | 3 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| lint_step/real_plain_atom_l2 | ~/cerastes-e1e2/lint/build/audit-A1/lintsrc/L2.c | c23 | 5 (4 witnessed in the fixture, 4 in the emission) | yes | yes |  |
| lint_step/real_twotable_f1 | ~/cerastes-e1e2/lint/build/audit-L3/pf/f1_sarr_then_others.c | c23 | 4 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| lint_step/real_twotypes_e1 | ~/cerastes-e1e2/lint/build/audit-L3/pe/e1_two_sarr_explicit.c | c23 | 4 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| lint_step/real_twotypes_e2 | ~/cerastes-e1e2/lint/build/audit-L3/pe/e2_two_sarr_zero.c | c23 | 4 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| part_d/emitted_owner_reassigned | ~/cerastes-e1e2/edg/build/e1e2c-tm9/pv/src/v1c_reassign_fill.c | c23 | 8 (4 witnessed in the fixture, 4 in the emission) | yes | yes |  |
| part_d/emitted_written_guarded | ~/cerastes-e1e2/edg/build/e1e2c-tm9/g/g1_cond.c | c23 | 3 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_d/emitted_written_guarded_kept | ~/cerastes-e1e2/edg/build/e1e2c-tm9/g/g2_kept.c | c23 | 3 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_d/emitted_written_kept | ~/cerastes-e1e2/edg/build/e1e2c-tm9/pv/src/b3_entry_missing.c | c23 | 3 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_d/emitted_written_twice | ~/cerastes-e1e2/edg/build/e1e2c-tm9/pv/src/b10_twice.c | c23 | 3 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_e/real_ct_ct_member_copy | ~/cerastes-e1e2/edg/build/tm9probe/src/ct_member_copy.c | c23 | 6 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_e/real_ct_g05 | ~/cerastes-e1e2/edg/build/tm9probe/src/g05.c | c23 | 4 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| part_e/real_ct_gt_none | ~/cerastes-e1e2/edg/build/tm9probe/src/gt_none.c | c23 | 5 (1 witnessed in the fixture, 1 in the emission) | yes | yes |  |
| part_e/real_ct_t_none_owns | ~/cerastes-e1e2/edg/build/tm9probe/src/t_none_owns.c | c23 | 4 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_e/real_ct_t_none_reads | ~/cerastes-e1e2/edg/build/tm9probe/src/t_none_reads.c | c23 | 4 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_e/real_gu_contract_global | ~/cerastes-e1e2/edg/build/p6b/b6_gu.c | c23 | 5 (1 witnessed in the fixture, 1 in the emission) | yes | no (25 differing lines) | older encoder text: the trusted-contract comment says "type U" where the emission says "type struct U" (cosmetic comment) and, for gu, the contract text differs |
| part_e/real_mmp_cell_atom_result | ~/cerastes-e1e2/lint/build/tm6/qq03_348.c | c23 | 5 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_e/real_mmp_cell_atom_struct_array | ~/cerastes-e1e2/lint/build/tm6/cnt1.c | c23 | 3 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |
| part_e/real_mmp_nested_owns_star | ~/cerastes-e1e2/edg/build/p6b/q60_348.c | c23 | 4 (2 witnessed in the fixture, 2 in the emission) | yes | no (4 differing lines) | older encoder text: the trusted-contract comment says "type U" where the emission says "type struct U" |
| part_e/real_mmp_nested_owns_u | ~/cerastes-e1e2/edg/build/p6b/q61_348.c | c23 | 4 (2 witnessed in the fixture, 2 in the emission) | yes | no (4 differing lines) | older encoder text: the trusted-contract comment says "type U" where the emission says "type struct U" |
| part_e/real_mmp_nested_reads | ~/cerastes-e1e2/edg/build/p6b/q62_348.c | c23 | 4 (2 witnessed in the fixture, 2 in the emission) | yes | no (4 differing lines) | older encoder text: the trusted-contract comment says "type U" where the emission says "type struct U" |
| part_e/real_srange_two_receivers | ~/cerastes-e1e2/work/build/e1e2e-lint3/probes/p1.c | c23 | 8 (2 witnessed in the fixture, 2 in the emission) | yes | yes |  |

## Fixtures with no source found: none (26 of 26 found; the sources' md5s equal the copies in build/m4.5e1e2f/lint-owner/data/csrc where those exist; real_twotypes_e1/e2 are audit-L3/pe/e1_two_sarr_explicit.c and e2_two_sarr_zero.c, not in that csrc directory, found in lane lint and audit).
## Methods only in the fixture or only in the emission: none.

## The four strip-differences (informational; the head-line entries are equal in all four)
- real_mmp_nested_owns_star, real_mmp_nested_owns_u, real_mmp_nested_reads: 4 lines each: the `// cerastes:trusted-contract allocation of a local of type U:` comment of the two `alloc_struct_` methods reads `type struct U` in the emission (an older encoder wrote `type U`).
- real_gu_contract_global: 25 lines: the same comment, and the `ensures` of the function's contract is written as an initial-values block in the fixture and as per-cell `== 1`, `== 2`, `== 3` rows in the emission (an older encoder's text for the global's contract; a different emission, not a witness question).
- Example of an entry both ways (real_five_global_shapes_g2, the case lint-owner named): fixture and emission both read `method program_start() // cerastes:struct-types GB_gu__1=struct_0_U GB_gp__2=struct_1_P GB_gq__3=struct_2_Q GB_gpa__4=struct_1_P`.
