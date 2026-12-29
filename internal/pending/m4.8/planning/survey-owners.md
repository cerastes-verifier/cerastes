# F3, F4 and F5, loops over structures with owning fields (Opus, read-only)

Kept from the planning of M4.8 (2026-12-29); the agent's final report, unedited. Lines are of `6a648313a2`; nothing was built or run.

Lines are at 6a648313a2; L = `src/vir/lower.cpp`. Counts come from the full Viper dump in the cxx-library worktree (`build/cxx-library/s3/edg-backend/vpr-before2`, a later branch) plus a source scan, so treat them as close, not exact. Nothing was run.

## F3: places test

**Pins**
- `null_owner` (L33-40): `while (i<3) { if (a.b != NULL) { free(a.b->x); free(a.b); a.b = NULL; } i++; }`, with invariant `i == 0 || a.b == NULL`. Expects `invalid-free` @35 ×3 and @36.
- `cell_write` (long tier, L47-55): frees and refills `a.b->x`, plus `z = i` with `&z` taken earlier. Expects ten errors (@48, 55, 56, 57).
- Cause: the site `a.b` gets no cell places, so the closure site `a.b->x` has no framed pointer and its block is not carried.

| Code | Lines |
|---|---|
| `site_pointer_written`: true if the loop writes the pointer's type, or **any** by-name address-taken local (`!w.cells.empty()`) | L38717 |
| Places test, `epb_`/`eob_`/`vsb_` ghosts | L38579-38613, in `resolve_blocks` L38443 |
| Second user, `apg_moves` (record 0064) | L38616, 39121 |
| Pre-read order, `wblock_dependent` (needs `epg`) | L38700; used at 36415, 39010, 39262 |
| `w.cells` filled | L32365-32505 |
| Old live-guard places | removed by 006e742d69 (guard `kv > none && a.b != null`, no value clause) |

**Change**
- (A) Count a by-name write only if that variable's cell type is the type of a pointer loaded on the site's path. This fixes `cell_write`.
- (B) Where the pointer may be written, add the cells as places under the live `on`, with no `epb`/`eob`/`vsb`. `wblock_dependent` must accept them. This fixes `null_owner`.
- (A) alone is a valid cut.

**Existing Viper:** changes only where a site with an owning-struct pointee fails today's test and a later site, invariant or measure reads its cells. That is the 2 pins (inferred). The 18 programs with `eob_` stay the same.

**Traps**
- Test every pointer on the path, not just the last. Otherwise `v = NULL` with a site `v->b` gets a false `eob` row.
- Keep `apg_moves` on the old test, or 3 `struct_array_loop_owner_global_reassign*` programs may change (inferred).
- A `vsb` value on a live place is stale.
- A pre-read before the earlier site's rows is exit 3 (0056 audit round 1 S1; round 2 B1, question 211).
- A closure across a non-null replacement: 0055 final audit S1.
- Nested live guards made the Viper 2.5 times larger (0056 item 6), so time chain3.

**Size:** (A) small edit; (B) new rule with tests.

## F4: `stores_type`

**Pin** (L27-34): `struct buf t = {NULL,0}; t.data = malloc(..); free(s.data); s = t; t.data = NULL;`. Expects `uninitialized` @34. The twin `owning_field_loop_struct_copy.c` has no `int n` and verifies.

**Cause:** the copy and the initializer expand to by-name `int` stores. `stores_type` matches the stored value's type and never looks at the address, so `wef` defaults to true.

| Code | Lines |
|---|---|
| `stores_type` (statements only, not `StoreE`) | L37746 |
| `wef_` default; `wea_` default | L5580; L5602 |
| Back-edge row, `flags_kept` | L5644 |
| `callee_takes_owner`; `loop_may_fill` | L5422; L5529 |

**Change:** count a store only if its address goes through a pointer value. Skip member or element chains over `AddrOf`/`GlobalAddr`: a named object is never the site's heap block. Add a route, "a callee gives a plain block of this type".

**Existing Viper:** changes only for a loop that may fill a scalar-pointee site and whose only stores of that type are by name. Of 82 programs with `wef := true`, only the pin. `marked_leaf_loop.c` and `owning_field_loop_type{,_drop}.c` store by name but cannot fill, so they stay true.

**Traps**
- `wef` guards a checked invariant, so a wrong default cannot verify a wrong program. The risk is lost proofs: `s = make();` is true today only through `s.n`, hence the extra route.
- Change the invariant and its row together (0054 audit round 2 on Part C, S2).
- Keep `owning_field_loop_struct_copy_unwritten.c` failing at the read.

**Size:** small edit plus about 4 tests.

## F5: written site on an address-taken owner

**Pin** (L24-40): `pv = &v; while (i<3) { if (v && i==0) free(v->data); if (v) free(v); *pv = malloc(..); if (v) v->n = i; i++; }`. Expects `invalid-free` @30 ×3, `lifetime` @32, `uninitialized` @40.

| Code | Lines |
|---|---|
| Encoder **accepts** `v->data` | `src/backend/encode.cpp` 51078-51092 |
| Checker **refuses**: an invariant root `Local` must not be address-taken | `src/vir/check.cpp` 11624-11639, "an `owns_block` atom of something other than a pointer parameter, ..." |
| Becomes `unsupported_expression` | `encode.cpp` 67086-67099 |
| `(*pv)->data` is `permission`: `v`'s block cells are not places (F3's test) | L38579 |

**Already there** (0054 item 6): the synthetic site `*&v` with token, cells, liveness, exemption, `held_v` rows and guarded stores (`owner_loop_sites` L37807; L5684-5704).

**Change:** the recorded fix is not enough. It takes four parts:
1. The checker admits an address-taken `owning` root with a load.
2. `v`'s synthetic site resolves before the user's site (today the user's come first, L34759-34762).
3. F3 (B) gives `v`'s cells live places.
4. No `wef_` on `v`'s site when the user writes a site through it. `calloc` sets the entry flag, the `malloc`'d block has no value, and that is the @40 error. A plain owner's carrier keeps no flags either.

Admit `v->data` only. The pin has no invariant, so it stays a must-fail and gains a verifying `_written` twin (0056 item 8).

**Existing Viper:** none, if parts 2 and 4 key on such a user site (refused today).

**Traps**
- Double free: the user's site and a closure on one block (`named_through` prevents it; keep the pair rows).
- Leak when `*pv = ...` drops a block: keep the `forperm` row (0054 audit round 2 on Part B, B1).
- Non-owning address-taken locals stay refused.

**Size:** new rule with tests, after F3 (B).

## Lint and self-test

- `scripts/lint_viper.py` never names `wef_`, `wfc_`, `epb_`, `eob_` or `vsb_`. Related functions:
  - `lint_ghost_refs` 3796 (`ab_q`), `lint_abp_ghosts` 4232, `lint_carrier_clauses` 4288
  - `lint_leaf_carry` 4542, `lint_carried_exemptions` 5772
  - `lint_leak_row_placement` 8088, `lint_loop_row_presence` 8248
  - `wea_snapshots` 22498: its text allows only `true` or a quantifier, but it is consulted only on `forall` lines, so `wea_ := false` passes (6 files today).
- Self-test:
  - `selftest_cases25.inc`: 191-262 flags, 324-390 global closure, 391-494 chain3, 643-705 fill routes and entry order
  - `selftest_cases24.inc` 391 on: leaf and owner loops
  - `selftest_cases22.inc` 888: written sites
  - `selftest_cases17.inc` 1473: global loop

## Shared machinery and the six replace pins

- **F3 and F5 share one design:** live places plus the dependent order. Build F3, then F5.
- **F4 is separate**, but it edits the same function as F5's part 4 (`flags_kept_entry`, L5557), so give both to one agent.
- **F1:** no logical dependency, but both read `LoopWrites` (L32072), so expect merge conflicts. A per-leaf F1 would also change which `vsb_` ghosts appear.
- **Six replace pins:** their cause is elsewhere, `may_replace_global` (L38212) and `global_callee_may_replace` (L38337), called from `owner_loop_sites`. Their sites do pass through `site_pointer_written`.
  - F4 cannot change them: their sites point to structures.
  - F3 (A): no by-name address-taken write, so no change.
  - F3 (B): their invariants read only `i` and they have no closure, so no change (inferred). Put all six on the `vprdiff` must-not-differ list.

### Critical Files for Implementation
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/lower.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/vir/check.cpp
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/src/viper/selftest_cases25.inc
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/scripts/lint_viper.py
- /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.8/internal/decisions/0056-loop-limits-of-owning-fields.md
