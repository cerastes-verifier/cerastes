# edg-backend report 9 (Task 4: Part A's joined proof), 2026-12-02

## 0. The tree and the lane
- **refs/tmp/e2-j1** (commit d8c681bdff7c, parent b1344a78, `git commit-tree`): `src/vir`, `src/viper` of refs/tmp/e2-il11 (1b9359554e); `src/backend/encode.cpp` of refs/tmp/e2-edg08 (546509fef2; the worktree's equals it) with `kPointerArithmetic {true}`, `kPointerUpdates {false}` (the only edit, made in the composed tree);
  `scripts/test_lint_viper.py` and `scripts/testdata/part_a/**` of refs/tmp/e2-lint05 (6a48c0d526; only those paths); the 37 untracked `tests/memory/ptr_arith_*.c` and `tests/memory/negative/ptr_arith_*.c/.cpp` of the worktree as they were when I composed (the test-mutator-2's corrected versions; no `ptr_step_*`; the three old Flips A pin files untouched). 63 files differ from b1344a78.
- **Lane work**, HEAD d8c681bdff, `git status --short` empty (after the ship and after every run), `box_lane.sh build work` (full build, 52 s). **Builds in lane work are held for the test-mutator's run** (nothing else will be built or shipped there until you say).
  md5 of the lane binaries: cerastes b616dc441ce5.., cerastes-vir-selftest ba5e4d448d6e..
- Disk first: deleted my superseded outputs in lanes edg and work (the `e2-edg02..08-rej` records, `e2-a01`, `e2-probe-1b`, `e2-probe-2`, `e2-probe-3b/out`, `e2-closed*-rej`, `e2-edg0*o-rej`, `e2-a0*-rej`, the scripts); kept `edg/build/e2-base` (332 M, the baseline copy), `e2-frozen`, `e2-edg04-rej.txt`,
  `e2-rejected-base.txt`, `work/build/e2-closed5-rej.txt`; touched nothing under `build/e1e2*`. `quota -s` now: 298 G used of 290 soft / 300 hard (about 2 GB headroom; the quota is the account's, other agents' files are not mine).

## 1. regen_vpr.py and vprdiff.py against the Step 0 baseline
`regen_vpr.py --out build/e2-j1-regen -j 6` (run 20261202T191528Z-a399a751): **7696 expected, 7696 written, 0 missing** (60 s).
`vprdiff.py ~/cerastes-e1e2/base/build/e2-base/regen build/e2-j1-regen`: **"compared 7696 entries (7643 in both): 7643 identical, 0 differences; 53 entries only in new (new tests); 0 allowed, 0 unexpected"**. No existing program's `.vpr` or `.map` differs or is missing.
**The regen output for the lint-owner: `~/cerastes-e1e2/work/build/e2-j1-regen/` (254 M; `<test path>.<mode>.vpr` and `.vpr.map`; the 53 new entries are the Part A tests' Viper, e.g. `tests/memory/ptr_arith_*.c.{c23,c++20}.vpr`, 27 files named ptr_arith_*.vpr at tests/memory/ level; MANIFEST inside). I keep it until you tell me it was copied.**

## 2. The VIR self-test against the baseline
`build/cerastes-vir-selftest build/e2-j1-vir` -> "3695 lowering cases written to build/e2-j1-vir, **634 rejection cases checked, 0 problems**" (baseline: 3644 and 586). `vprdiff.py ~/cerastes-e1e2/base/build/e2-base/vir build/e2-j1-vir`: **"compared 3695 entries (3644 in both): 3644 identical, 0 differences; 51 only in new; 0 unexpected"**: every old case byte-identical.
New lowering cases: **51 `e2a_*` (21 `e2a_a2c_*`, 17 `e2a_a3_*`, 13 `e2a_a4_*`)**; new rejection cases: 48 (586 to 634). Output kept at `~/cerastes-e1e2/work/build/e2-j1-vir/` (81 M).

## 3. rejections.py --base (the Step 0 record: lane `build/e2-rejected-base.txt`, a copy of build/m4.5e2/s0/rejected-base.txt's content as used for all earlier proofs)
2750 runs, 4208 lines (base: 2736, 4144); no exit 3; the record is `~/cerastes-e1e2/work/build/e2-j1-rej.txt`, the log `e2-j1-rej.log` (a copy of the log without notes: build/m4.5e2/logs/e2-j1-rej.out).
**changed: exactly the six runs of the plan's section 11 Flips A, nothing else; removed: none; global_array... see below; global_address_arith_cpp.cpp does NOT differ.**
| Flip (section 11) | Runs | Base -> now |
|---|---|---|
| `array_reject_pointer_arith.c` L12, L17, L22 | c23, c++20 | `unsupported_expression` -> verification errors: L12 `lifetime` + `null-dereference`; L17 `lifetime` x2 + `pointer-comparison`; L22 `lifetime` x2 + `pointer-comparison` |
| `reject_struct_member_arith.c` L15 | c23, c++20 | `unsupported_expression` at L15 -> `pointer-comparison` at L16 (a verification error) |
| `global_array_reject_expressions.c` L37 | c23, c++20 | `unsupported_expression` gone (the file keeps its other rejections) |
**added: 30 entries** (new files): (a) 16 entries of Commit 1's eight files (`reject_contract_pointer_add.c`, `reject_owns_block_element_contract.c`, `..._element_loop.c`, `..._local_object.c`, `reject_ptr_step_compound.c`, `reject_ptr_step_incdec.c`, `reject_range_at_element_address.c`, `reject_range_at_offset.c`: both modes each; as in every earlier proof);
(b) 14 entries of Part A's new negatives: `ptr_arith_reject_addr_of_deref.cpp` [c++20] L13 `unsupported_expression`; `ptr_arith_reject_folded.c` [both] L21, L26, L31 `unsupported_expression`; `ptr_arith_reject_int_minus_ptr.c` [c23] L12 `expr_not_arithmetic`, L17 `incompatible_operands` and `.cpp` [c++20] L11 `expr_not_arithmetic_or_unscoped_enum`, L16 `incompatible_operands` (front end);
`ptr_arith_reject_pointee.c` [c23] L16 `unsupported_expression`, **L21 `unsupported_type`**, L27 `unsupported_expression`; `ptr_arith_reject_pointee_add.c` [both] L15, L20 `unsupported_expression`; `ptr_arith_reject_pure_arg.c` [both] L17 `unsupported_expression`;
`ptr_arith_reject_row_add.c` [both] L20 `unsupported_expression`, **L28 `unsupported_expression`**, L36 `unsupported_type`; `ptr_arith_reject_shapes.c` [both] the 15 rows (`array_address_null_test` L28/36/41/103, `return_local_address` L47/53, `self_comparison` L58/63, `unsupported_expression` L68/73/78/83/88/93/98).
**The tool's MISMATCH list (9 runs), classified:**
- the six Flips A runs above (their `expect:` rows are the Flips'; the test-mutator edits them at its run);
- **`ptr_arith_reject_pointee.c` [c23]: expected `unsupported_expression` @ L21, got `unsupported_type` @ L21** (`return (void *)p < (void *)q;`: "type `void * (a pointer to void)` is not supported ..." from the comparison's operand type, not the pointee test). Rows L16 and L27 agree. A pin/expect difference of the new file: the tag of the ordering of `void *` casts.
- **`ptr_arith_reject_row_add.c` [both]: expected `unsupported_type` @ L28, got `unsupported_expression` @ L28** (`return ignore(m + i);`: with question 479 the pointee test refuses `m + i` itself, before the call-argument type test; L20 and L36 agree). Differs from its registered row.
No other difference in 2750 runs. (The front-end-warning rows of ptr_arith_reject_pointee.c and the shapes file are the harness's to judge at the test-mutator's run; this tool lists errors.)

## 4. State
Lane work: tree e2-j1, built, clean. Lane edg: e2-edg08. Nothing is running. Local scripts: build/m4.5e2/edg/j1-regen.sh, j1-rej.sh. State file updated.
