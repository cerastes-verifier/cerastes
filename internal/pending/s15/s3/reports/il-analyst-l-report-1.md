# il-analyst-l, report 1: Part A in the lowering, points 1 to 5 (S15 session 3, 2026-12-27)

## Outcome
Points 1 to 5 of briefing 1 are built for the read-only (static) shapes [R]. The regeneration of the base is byte for byte. Silicon over the self-test's new cases: 95 of 96 passed, the one failure was my case's expected line; fixed and passing.
**Point 6 is NOT started**: my context is past 300k tokens, so a fresh instance takes `briefings/il-analyst-l-2.md` (state file: `il-analyst-l-state.md`).

## Built [R] (`src/vir/lower.cpp`; clang-format 23.1.3 run on my three files)
- **Group** (1): `read_only_array_group` / `read_only_element_rows` call the mutable twin's `array_start_rows` / `matrix_start_rows` / `agg_array_start_rows` at `write / 2` (share parameter; null keeps every mutable text); `perms` two per leaf; ONE liveness row, last.
  Accepted (positive, `is_known_elements`): cells `bool`/integer/enum/pointer (null, or a non-read-only global's address)/fn pointer; rows of cells; structures whose object leaves are cells or 1D arrays of cells (no fn pointer in an array member or a member row). Anything else: internal error.
- **Member blocks** (2): nothing new. `member_inv`/`loc_inv` (prelude) keep elements apart; `global_fact_clauses` already states `len(member(..))` and slot facts for every global, read-only ones too (program_start, `requires`, `__wf`).
- **`HeldGroup`** (3): new `path`, `cells`; one entry per element leaf, `lv` in the block's first only. Readers: `own_live_perm` (skips null `lv`); `own_cell_perm` (a leaf entry subtracts under `leaf_in_range`; old entries' text unchanged);
  `older_text` and `own_value_cells` (field suffix only); `own_param`, call split 3c and the loop's member snapshot (`const_object`: true for arrays of structures and rows, false for scalar arrays); `held_cells` (skips arrays and array leaves: quantified, no split).
- **Reads** (4): code reads need nothing. New: a cell through an element of structures or rows (`ro_element_chain`: member and element steps over the block's name, both the P3 and the decay forms) in a loop annotation (`inv_ro_element`: bound per index, flag, named value),
  in a contract (`contract_read`: the chain's term, framed by `range_covers_cell` over the first array, `out-of-bounds` text), in `elem_ref` and the two-state agreement of `__wf`. No element value in `__wf`, as for a `const` array.
- **Held keys, value keys, entry places** (5): unchanged; they already skip every read-only global.
- **Guard:** a frozen structure with a three-dimensional member now reaches its text before the leaf walk (105's `cof_raw_matrix_member` passes).
- **M4.5e3's list:** `contract_read` only (three small hunks). `call_atoms`, `array_copy_stmt` untouched.

## Self-test (`src/viper/selftest_cases107.inc`, new, `git add -N`; include and `define_ro7_cases()` in `selftest.cpp`)
il-analyst-v's cases (accepted and refused), and 6 shapes x (positive, wrong check / invariant / ensures, vacuity, kept share at return and at call, zeros), 2 and 3 blocks (positive and vacuity), and index bounds in invariant / code / contract.
`cerastes-vir-selftest`: **5787 lowering, 1826 rejection cases, 0 problems** (base 5691 / 1796): `check.sh`'s floors and `test_run_tests.py` need the new counts (not my files).

## Evidence [R]
- Base self-test files: 11382 of 11382 byte-identical, 0 missing (`il-analyst-l/st`, against `base/st`).
- Base regeneration: every `.vpr` and `.map` byte-identical (only `MANIFEST` and `.regen.lock` differ): `il-analyst-l/regen` (25 pairs of `tests/vlibc` fixtures could not run from `base-wt`; redone from `W` in `regen-vl`: 50 of 50 files equal).
- Silicon, `run_tests.py -v -j 2` over the 96 new files (`sil.log`): 95 pass; `ro7_matrix_index_code_fail` had the wrong line (rerun alone: passes, `sil1.log`). **Per-case times were not recorded** (load average up to 90; the whole run about 35 min).
- Probes (`il-analyst-l/p`): contracts, loops, `check` over struct arrays, matrices, member arrays: `a1-a3`, `c2`, `c3` verified; `check(false)` twins, wrong `ensures`, out-of-bounds in a contract and a loop fail at their rows. Lends of `&T[i]`, a row, a matrix, the whole array (`l1`), a cell beside a loop (`l2`): verified; wrong twins fail.
- test-mutator's positive drafts (`pos.log`, `pos2.log`, binary before point 6): static shapes pass but for these, **none in the lowering**:
  - frozen locals (`const_arr_local_{before,jumps,loop,rows,struct}`): point 6, internal error as expected;
  - `const_arr_{ptr,local_ptr,member_ptr,struct_member_arrays}` in C: `CHECK(q[0] == &x)`, "taking an address ... folded to a constant" (the draft's form);
  - `const_arr_header.c`: a header `static` named in a contract (private-name rule); `const_arr_row_param.c`: a LOCAL `const int (*p)[3] = C;` is `unsupported_type` (encoder; is it in item 7?);
  - `const_arr_rows_fnptr.c` in C: a folded element of a function-pointer matrix in `check` (encoder); `sizeof_string.c`: `conversion` at L15 (Part Z was not in my binary's encoder, or a fault of it: edg-backend).
  The 77 negative twins: not run.

## For the orchestrator
No decision needed from me. No counsel call. Not run: `run_tests.py` over `tests/`, `check.sh`, the lint, `viper_mutate.py`. No process of mine is left.
