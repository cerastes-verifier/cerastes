# il-analyst-c, report 1 (S15 session 1, 2026-12-25): a frozen OWNING pointer local

## Outcome
Built. No row of the lowering needs `write` on an owner's own cell after the freeze, so nothing stopped. [R] `cerastes-vir-selftest` 5439 lowering + 1710 rejection cases, 0 problems; the 10,734 files of `base/st`
byte-identical; il-analyst-l-b's 94 `cof_*` files byte-identical; the 25 new `cof_owned_*` cases 25/25 in Silicon (`il-analyst-c/sil`, `il-analyst-l-b/sil/check.py`: 0 mismatches); `lint_viper.py` clean on all
72 `cof_*` files; the pinned clang-format clean on my three files. NOT run: `run_tests.py`, `run_selftests.py`, any regeneration, the C programs (edg-backend-c's).

## Item 1: the rows that name an owning cell local's own cell [R: lower.cpp, and the Viper of the `cof_owned_*` files]
| row | asks | when |
|---|---|---|
| allocation at scope entry (`alloc_<t>`) | gives the whole cell | before the freeze |
| the declaration's store (`write_cell` -> `owning_write`) | `write` (row and store); value rule reads the token, sets `held_v` | before the freeze |
| the freeze | `write`, gives half up | |
| a store through a `T**` that may be `&v` (`owner_alias_rows`) | the rows read; the store's own `write` row stands before them | now omitted for a frozen owner (below) |
| after every call and `free` (`held_updates`; `gives_through`) | `perm(..) > none` and reads | after |
| `&v` lent | the callee's share (`reads`); `owns(*q)` asks `write` and fails `permission` (right: item 3) | after |
| loop: the cell place; the synthetic site `p == NULL \|\| owns_block(*&p)`; `held_v == (v != NULL)` | amounts from `perm(..)` snapshots; reads | after |
| owners' ending rows (block end, `break`, `continue`, `goto`, `return`; `return p`) | reads the value; printed before the cell's exit | after |
| the cell's scope exit | `write / 2` | after |
| reassignment rows by name; `tv_v` | none: `check_program` refuses `Assign`; no `tv_` ghost for an address-taken owner | - |

## Item 2: what changed (only my files)
- `src/vir/check.cpp` `frozen_rules`: `owning` no longer refused; text "is a ghost or a compound literal".
- `src/vir/lower.cpp` `owner_alias_rows`: an owner with `frozen_here` is left out (one condition, one comment line). Reason: with its guarded `if` between the store's `write` row and the store,
  `lint_viper.py` refused a store by name behind the freeze (`lint_freezes`: "a store into `v_p__0` behind its freeze without the row that asks `write` for it"), which a must-fail cast write of Commit 2 would be.
  The rows were unreachable (the `write` row before them fails wherever `q` is the frozen cell). Programs without a frozen owner keep their Viper.
- `src/viper/selftest_cases105.inc`: 25 `cof_owned_*` (freed, vacuity, leak, freed twice, store by name, store through the address, returned/dropped, freed in one branch or both, loop body, loop using an outer owner
  (and freeing it), switch body, `owning` parameter, callee keeping the block, lent to a reader, stores through other pointers, `owns` lend, block taken through `&p`); `cof_rej_ghost`; the expected substring of
  `cof_rej_compound_literal` follows the new text.
- `il-analyst-c-ready.md` written for edg-backend-c (the encoder's gate at encode.cpp ~42527 is his).

## For you
1. **A pre-existing false `leak`, not of `const` objects** (fail closed; reproduced on the base binary `frozen/base/cerastes`): an `owning` local declared directly in a `switch` body that has `case` labels,
   freed there, is reported "owning `p` still holds its block" (address-taken or not; `il-analyst-c/probe/sw.c` lines 14 and 26). Cause [R: lower.cpp `switch_stmt`]: `held_p := false` is emitted behind the dispatch's
   case jumps, so only the unmatched path passes it. Not fixed: it would change today's Viper of such programs (a STOP). Suggest a note for M8 (the fix is moving those assigns above the dispatch).
   My switch cases therefore use a body with `default:` alone.
2. `frozen_type` (check.cpp ~5706) accepts a structure whose pointer leaf is `owning`; record item 3 keeps such a `const` structure refused, and only the encoder's `const_struct_reason` does that. No backstop added (not asked).
3. `interface-notes.md` section 5.1 and F2 ("not `owning`") are out of date.

## Counsel calls
None. Processes left running: none (verifier runs: at most 2 at a time through `memrun`; one `cerastes verify` of the probe with the base binary).
