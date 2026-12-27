# il-analyst-l, report 1: Part G1, the lowering of the read-only scalar (2026-12-26)

**Outcome:** built; my self-test cases and il-analyst-V's pass; every self-test file of the base is byte for byte. Part G2 not started. Counsel calls: none.

## Changes [R: `git diff`]
`src/vir/lower.cpp` (by function):
- `program_start_method`: `g.read_only` is tested before the structure and scalar branches (in the tree and built since 18:00Z, before the encoder's gate).
- `read_only_group_rows` -> new `read_only_cell_rows` for a scalar: `acc(v, write/2)`, `acc(d, write/2)`, flag, value, `acc(lv, write/2)`. **Positive identification** (`is_known_cell`): type bool, or an Int type with `int_type` (enumerations and function pointers included), `init_kind == Value`, no target, leaves, elems, `owning`, `ref_to_uninit`. Anything else, a read-only structure included, is an `internal_error`. The rows match `row-shapes.md`.
- `held_groups`: a scalar is one cell (`count` 1, its own suffix); unknown shape: `internal_error`.
- `held_keys`: the entry's loops make no cell place for a read-only block (else its share is asked twice).
- `contract_read`: the read of a scalar block by name is framed by the group (`internal_error` if not held).
- `wf_method`: the post-state ghost of such a read equals the pre-state one.
- `inv_deref`: **found by my loop case**: `*K` in a loop annotation asked for a place and got a failing `permission` row (`invariant ... ==> false`, `0 == 5`); now the named read over the loop's group.
- `literal_returns`, `held_group_call_rows`, `call_atoms` (lend-and-hold): a scalar is called "the `const` object `K`" ("passes the address of `K` to ..."). Array texts unchanged.
- `permission` at a store through a pointer: no change needed. Record 0078 item 13 words only frozen locals (`const_object_of`); a store through a pointer to a block gets the general text (seen: `const_stat_scalar_store.c`).
`src/viper/selftest_cases106.inc` (new, `git add -N` done): `cstl_*` (19 lowering cases) and il-analyst-V's `rosg1_*` (18) and `rosg1rej_*` (26). `src/viper/selftest.cpp`: the include and two calls.

## Evidence [R: output produced this session, files in `il-analyst-l/`]
- `cerastes-vir-selftest`: 5534 lowering cases, 1743 rejection cases, 0 problems (`st2.log`).
- Silicon over the 37 `cstl_*`/`rosg1_*` files: each verifies or fails at its expected line (`sil.log`).
- Against `frozen/base/cerastes-vir-selftest`: 0 of the base's files differ; 74 new files, all `cstl`/`rosg1`.
- clang-format (pinned) on `lower.cpp` and `106.inc`; the self-test's `cstl`/`rosg1` Viper is the same before and after.
- `cerastes verify` on about 30 `tests/memory/const_stat_*` (not through `run_tests.py`; the reject_* mostly not run): as expected but the three below.

## For the orchestrator (not my files)
1. **`tests/memory/const_stat_scalar_no_atom_param.c` and its twin expect the wrong thing** (test-mutator). Got `lifetime` at line 14 (`return p != NULL;` in a callee with no atom); the twin gets that AND `check` at 20. This is the existing rule: the same callee with `&x` of a local gives the same `lifetime` on the frozen base (`p/noatom.c`). The callee needs a `reads` atom, or must not use `p`. Both are new, uncommitted files.
2. `const_stat_fn_pointer.c` (`enk_routine`, line 44) and `const_stat_scalar_header.c` are refused by the encoder: edg-backend's open items (b) and (a).
3. **Not run:** the lint over the new shapes (lint-owner's), `run_tests.py`, `check.sh`. Self-test counts grow by 37 lowering and 26 rejection (`check.sh` floors and any pin in `test_run_tests.py`).

## Limits seen (fail closed; none built)
- A loop invariant reading a read-only block through a pointer local (`const int *p = &K; ... *p == 5`) is `permission` "which this loop does not hold". A `const` array gives the same (`p/inv_arr.c`, current binary; that path is not touched).
- `group_rooted` knows the decay of an array, not a pointer local set to `&K`: record 0075 item 9's S16 older-text exemption is not reached for it [I: completeness only].
- The prologue checks the initializer of a scalar block twice (named constant and `Global::init`): the same asserts twice (`p/initdup.c`), harmless.
- `check` or a contract naming `*&K` is refused by the encoder, so the contract and loop reads above come only from VIR (self-test) in Part G1; Part G2 reaches them with `g.x` [I].
