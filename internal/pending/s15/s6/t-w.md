# S15 session 6, Part W: table T-W (il-analyst-W, 2026-12-29)

Base: `S/frozen/base` = `647a0f9f3f`. Prototype: `S/w-wt/src/vir/lower.cpp` (binary `S/w-wt/build/cerastes`).
Texts in `S/hand-w/`; outputs in `S/il-analyst-W/<batch>/<name>.out` (`r1` base, `p1`..`p7` prototype, `h1` hand).
Runner: `S/il-analyst-W/v.sh <base|proto> <outdir> files..` (memrun, 2 at a time).

| # | Program | What it tries | Base | Prototype | Row that decides |
|---|---|---|---|---|---|
| 1a | `tests/memory/negative/const_mem_loop_owns_local.c` | local, atom on the object itself | permission L20 | verified | hold row `>= write/2` (was `== write`) |
| 1b | `tests/memory/negative/const_mem_loop_owns_param.c` | `owns(*p)` | permission L19 | verified | same |
| 1c | `tests/memory/const_mem_loop_owns_block.c` | heap block owner (amount `write`) | verified | verified | amount = `perm` at entry |
| 2a | `w_two_move.c` | pointer moves between two frozen locals, `ensures r == 3` | - | verified | hold row |
| 2b | `w_two_param.c` | moves between `owns(*p)` object and a local | - | verified | hold row |
| 2c | `w_move_heap_local.c` | heap block first, then a local | - | permission: "an iteration of this loop ends without owning `c->id`" | back-edge `perm >= av` with `av = write` (fail closed; no regression, today refused) |
| 3a | `w_back_half.c` / `w_back_half_ok.c` | entry `write` (all-`const` struct), body's callee keeps the half / body writes through a cast | - | permission L18 / verified | the loop's own place row "without the permission to `p->id` that it began with" (the atom's `>= av` asks the same) |
| 3b | `w_entry_reads.c` | only `reads(*p)` at the entry | - | permission L8 at both leaves | entry `>= write/2` |
| 3c | `w_store_local.c` | `*(int *)&c->id = i` in the body | - | permission L12 | store's own row |
| 4a | `w_two_atoms.c` | two atoms, every leaf `const`, two params | - | verified | `requires` states `p != q` (item 10) |
| 4b | `w_two_atoms_same.c` | `owns(*p) && owns(*c) && c == p` | - | permission "may be one object" | written pair row |
| 4c | `w2_two_same.c` | the same over `struct w2 { const int a[3]; }` | - | permission "may overlap" | array parts' pair row |
| 5a | `w_member_local.c`, `w_member_param.c`, `w_member_block.c`, `w_member_nested.c` | `const` array member: local, `owns(*p)`, heap block (cast write), nested struct with a moving pointer | permission at entry (`c->a`, `p->a`) for local and param | verified | `WArr`: amount = `perm` of the first slot at entry, `>= write/2`, marked row at that amount |
| 5b | `w_member_reads_only.c` | only `reads(*p)` | - | permission L8 (`p->a`, `p->n`) | entry `>= write/2` |
| 5c | `w_member_store.c`, `w_member_nested_store.c` | cast store into the `const` array in the body | - | permission at the store | store's own row |
| 5d | `w2_back_half.c` | entry `write`, callee keeps the half | - | permission L18 | as 3a |
| 6a | `w_call_forget.c`, `w_call_param.c`, `w_member_call_forget.c` | call takes the half, does not restate; value asked after the loop | - | postcondition fails | `unsaid` drops the snapshot |
| 6b | `w_call_restated.c` | the callee restates `p->id == cerastes_old(p->id)` | - | verified (2 functions) | - |
| 6c | `w_call_in_inv.c` | 6a with `c->id == 1` in the invariant | - | invariant-preserved fails | the body cannot prove it: an invariant does not save a value across such a call |
| 7 | `w9_walk_local.c`, `_range.c`, `_scalar.c` | walk `c = &a[i]` with `owns(*c)`, **no `const`** | **exit 3 internal** ("insufficient permission", loop entry) | (not touched) | the walking pointer is **not Part W's**: keeps its pin |
| 7h | `h_walk_half.vpr`, `h_walk_half_sep.vpr` | the walk with halves (the shape after Part E over an all-`const` element) | - | still "insufficient permission" at loop entry; with a separation assert it fails there first | no half+half: the amount taken is all that is held |

## Why no half plus half (checked because `written_notauto_v` looks at cell places only)
The atom's amount `av` is `perm(q)` at the entry, so all that the function holds. The invariant exhales the loop's
places first (their amounts `m`) and then `av`, so it needs `m + av = m + total <= total`: only `m = 0` passes. A back
edge asks the same `av` of whatever `q` then is; the row itself is satisfied by the place's own half, and it is the invariant's own `exhale` that fails there (exit 3; counsel's correction).
So no row has to be added for soundness. `h_walk_half.vpr` is the hand form of it.
A separation row (`permission` with a message, in place of exit 3 for a `const` element) was written and removed
(`S/il-analyst-W/proto.py`, `written_const_apart`): optional, the orchestrator's choice.

## Rows of §3 (Part W): all hold as written
Two things to say in the record or on the page:
- "the value: kept, unless a call of the loop took the half and did not restate it": an invariant cannot keep it (6c).
- For a `const` array member the value after a loop that writes the element's type is lost already on the base
  **without any loop clause** (`w_member_value_{local,param}_noclause.c`: postcondition fails); the value row of
  an array place is Part E's (il-analyst-L, `lower.cpp` 36036). The written atom's own row keeps it under
  `av < write`, but that row is reached only where no place of the loop holds the array.

## Item 8: programs whose Viper changes (final patch)
Exactly three programs, five `.vpr` and their five `.map`; no doc example, no other test (checked: whole-tree regeneration with the first patch,
and these three again with the final one, `S/il-analyst-W/vpr2` against `S/base/vpr`; what the fixes below add stands only under `is_const`):
1. `tests/memory/const_mem_loop_owns_block.c.c23.vpr`
2. `tests/memory/negative/const_mem_loop_owns_local.c.c23.vpr`
3. `tests/memory/negative/const_mem_loop_owns_local.c.c++20.vpr`
4. `tests/memory/negative/const_mem_loop_owns_param.c.c23.vpr`
5. `tests/memory/negative/const_mem_loop_owns_param.c.c++20.vpr`
Per `.vpr`, against the base: 6 lines replaced (`aw_v`, `aw_d` := `perm(..)`; the entry's two `== write` become `>= (write / 2)`; the place's two
`hold` rows the same) and 2 lines added (the back edge's `perm(..) >= (write / 2)` for value and flag). Block stays `verified`; the two pins
become `verified` (the flips). Every map's line numbers move with the added rows.
Not compared: the 25 files of the `vlibc_source_fixture` tests, which only a binary built in the checkout that is regenerated can write (no loop
clause over a `const` member there; Commit 11's proof covers them).
Self-test files: every base file (12402) is byte-identical; 14 new cases `const_mem_written_*` (`selftest_cases118.inc`).

## Fixes to the first patch (found against the filed record; probes `S/il-analyst-W/n2/`, `n3/`)
| Program | First patch | Base | Final |
|---|---|---|---|
| `reads_guard.c`, `reads_guard_mixed.c`: `i == 0 \|\| owns(*c)`, held by `reads` | exit 3 internal (hold row) | permission at the back edge | permission at the back edge |
| `null_arr.c`: `c == NULL \|\| owns(*c)`, `const` array member, null moved onto a local | exit 3 `not.wellformed` | permission | permission at the back edge |
| `null_local.c`: the same over a `const` scalar leaf | verified | permission | verified (the local's place holds the half) |

## N2 and S5 (advisor), run with the final patch (`S/il-analyst-W/n2/`)
- Clause in a loop inside a loop: `nested.c`, `nested_two.c`, `nested_heap.c` verified; `nested_bad.c` fails at its `check`.
- `c == NULL \|\| owns(*c)`, null at entry, moved onto a local: `null_local.c` verified, `null_local_bad.c` fails at its `check`; onto the heap block
  the function owns: `null_heap.c` verified (base too).
- `break` behind `c = &b`: `break.c` verified, `break_bad.c` fails at its `check`, `break_store.c` (write of `c->id` after) permission.
- `owns(c->id)`, `owns(c->tag)`: the same outcome on base and patch (local: permission at entry; heap block: verified).
- `owns(c->inner)`, `inner` a `const` structure member whose type has a `const` member (`member_inner.c`): permission on the base, **verified** with
  the patch; the contract form `owns(p->inner)` is verified on the base already (`member_inner_contract.c`).
- `unsaid` through an inner loop (`S/il-analyst-W/n3/n3_inner.c`): postcondition fails (value forgotten), no exit 3; a call by a function pointer
  must restate the member (the contract-that-nothing-checks rule), and `n3_ptr.c` with that clause is verified.
