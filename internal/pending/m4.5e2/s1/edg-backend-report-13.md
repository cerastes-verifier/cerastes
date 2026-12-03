# edg-backend report 13 (Task 9: Part B's joined proof), 2026-12-02

## Tree and lane
**refs/tmp/e2-jb1** (parent b1344a78) = e2-fp1's tree with `src/vir` and `src/viper` taken from refs/tmp/e2-il16 (171edfea85; on il15: it changes `src/vir/vir.cpp`, `src/viper/selftest.cpp`, `selftest_cases40.inc` and adds `selftest_cases41.inc`); `src/backend/encode.cpp` of e2-edg10 with **kPointerArithmetic {true} and kPointerUpdates {true}**
(only that edit); plus the 24 untracked `tests/memory/ptr_step_*.c` and `tests/memory/negative/ptr_step_*` files of the worktree. The two staging pins `reject_ptr_step_incdec.c` and `reject_ptr_step_compound.c` stay in the tree. 29 files differ from e2-fp1.
Lane **edg**: HEAD of the shipped snapshot, `git status --short` empty (after the ship, the build and the runs), full `build` (57 s). **Lane edg's build is held for the test-mutator's Part B run.** Baseline compared against: report 12's `e2-fp1-regen`, `e2-fp1-vir`, `e2-fp1-rej.txt` (in the same lane).

## (1) regen + vprdiff against e2-fp1
`regen_vpr.py --out build/e2-jb1-regen -j 4`: **7748 expected, 7746 written, 2 missing** (102 s, rc 1). The 2 missing are `tests/memory/negative/ptr_step_owning_member.c` [c23] and [c++20]: the **driver stops with status 2 at a front-end error in the TEST FILE**: `line 14: error #20: identifier "NULL" is undefined` (`CERASTES_REQUIRES(cerastes_owns(*p) && p->q != NULL)`; the file includes `<cerastes.h>` only, no `<stddef.h>`): a test defect, the test-mutator's; its registered row (`error leak @ L18`) cannot be observed until it is fixed.
`vprdiff.py build/e2-fp1-regen build/e2-jb1-regen`: **"compared 7746 entries (7708 in both): 7708 identical, 0 differences; 38 entries only in new; 0 allowed, 0 unexpected"**. No existing .vpr or .map differs; none is missing (the two missing are new tests).
The 38 new entries (19 programs, both modes): negative: `ptr_step_bounds`, `ptr_step_cell_wrong`, `ptr_step_element_wrong`, `ptr_step_global_wrong`, `ptr_step_loop_wrong`, `ptr_step_member_wrong`, `ptr_step_owning`, `ptr_step_owning_loop`, `ptr_step_param_wrong`, `ptr_step_store_wrong`, `ptr_step_value_wrong`; positive: `ptr_step_cell`, `ptr_step_element`, `ptr_step_global`, `ptr_step_local`, `ptr_step_loop`, `ptr_step_member`, `ptr_step_param`, `ptr_step_store` (all under tests/memory/ resp. tests/memory/negative/). Output kept: `~/cerastes-e1e2/edg/build/e2-jb1-regen/` (257 M).

## (2) VIR self-test
"**3725 lowering cases written, 640 rejection cases checked, 0 problems**" (fp1: 3698 and 637). `vprdiff.py build/e2-fp1-vir build/e2-jb1-vir`: **"3698 identical, 0 differences; 27 only in new; 0 unexpected"**: every e2-fp1 case byte-identical. The new cases: **27 `e2b_*`**: cell 1, copy 1, dead 1, local 4, null 1, param 3, star 2, structure 1, trap6 2, trap9 2, trap10 9 (the 54 `e2a_*` of Part A, including the 3 Flips P cases, unchanged). Output `~/cerastes-e1e2/edg/build/e2-jb1-vir/` (82 M).

## (3) rejections.py --base e2-fp1-rej.txt
2755 runs, 4203 lines (base: 2748, 4192), no exit 3 (rc 1 from the differences and the mismatches). The tool's MISMATCH list: **4 runs, exactly the two staging pins in both modes** ("expected a rejection, but verification errors were reported"). Every difference:
- **changed (the two staging pins, Flips B's rows):**
  - `reject_ptr_step_compound.c` [c23, c++20]: L15, L23, L30 `unsupported_expression` gone; one new verification error, `out-of-bounds` at L23.
  - `reject_ptr_step_incdec.c` [c23, c++20]: L17, L25, L33, L40, L49 `unsupported_expression` gone; one new verification error, `out-of-bounds` at L33.
- **added (Part B's new negatives that are rejections):** `ptr_step_reject_bool.cpp` [c++20] L10 `unsupported_expression`; `ptr_step_reject_pointee.c` [both] L13, L19, L25, L31 `unsupported_expression`; `ptr_step_reject_strict_uninit.c` [both] L21, L29, L36, L45 `uninit_ref_initialized`; `ptr_step_reject_unsequenced.c` [both] L12, L18, L25 `unsequenced_modification`.
- Nothing else differs (no removed entries; no change to any other test). The tool does not list the pure-verification negatives (the 11 verification-error tests above under (1)): they are not rejections.

## Part B's end-to-end probe (`build/cerastes verify <file> --std=<mode> --keep-vpr=...`, one run each, lane edg, outputs `~/cerastes-e1e2/edg/build/e2-jb1-probe/`)
| File | Mode | Result | Time | Rows | Kept |
|---|---|---|---|---|---|
| ptr_step_local.c | c23, c++20 | rc 0, verified | 9.5 s, 9.6 s | `verified`: agree | `ptr_step_local.{c23,c++20}.vpr` and `.vpr.map` |
| ptr_step_cell.c | c23, c++20 | rc 0, verified | 10.3 s, 9.9 s | agree | `ptr_step_cell.*` |
| ptr_step_store.c | c23, c++20 | rc 0, verified | 9.2 s, 8.3 s | agree | `ptr_step_store.*` |
| ptr_step_loop.c | c23, c++20 | rc 0, verified | 8.5 s, 8.3 s | agree | `ptr_step_loop.*` |
| negative/ptr_step_owning_member.c | c23, c++20 | **rc 2**, `#20: identifier "NULL" is undefined` at L14 (front end) | 0.02 s | `error leak @ L18`: **differs** (the test needs `<stddef.h>`) | none |
| negative/ptr_step_reject_unsequenced.c | c23, c++20 | rc 2, `unsequenced_modification` at L12 (`*p++ = *p`), L18 (`p = p++`), L25 (`return *q++ + *q`) | 0.02 s | the three registered rows: agree | none |
No internal error and no crash anywhere.

State: lane edg on e2-jb1, built, clean, **held for the test-mutator's Part B run** (no run or build will be started there). Lane work on e2-j2 (held), `e2-j2-regen` kept. Worktree encode.cpp == e2-edg10 with both flags false.
