# il-analyst-L, briefing 1: the lowering of read-only scalars and structures (role name `il-analyst-l`)

Read `$S/briefings/common.md` first. **Your files:** `src/vir/lower.cpp`, `src/viper/selftest_cases106.inc` (new) and its include line. **Share:** 2 verifier runs.

Record 0078 item 6 is your list; `$S/interface-notes.md` (il-analyst-V) the input; il-analyst-P's timings (`$S/row-shapes.md`) fix the text of the rows before you write them. Search by name:
- `program_start_method`: **its structure and scalar branches test `read_only` first** (today they would hand out `write`: an unsound program if the encoder's gate opens before this stands, so this lands first in the tree).
- `read_only_group_rows`: a scalar's one cell and a structure's leaves, each permission at `write / 2`, flag, value, then ONE liveness row per block; it stays the one builder for `program_start`, a holder's `requires` and `ensures`, a loop's invariants, a `return` and a call. For Part G2 `array_leaf_start_rows` (and, for session 3, the two aggregate builders) take a share; `agg_array_start_rows` and `matrix_start_rows` are not reached in this session: an internal error if they are.
- `HeldGroup`, `held_groups`: one entry per leaf, and the liveness term subtracted **once per block** (`own_live_perm`); `own_cell_perm` for a cell leaf.
- `literal_returns` and `held_group_call_rows`: every leaf's rows (today `rows[0]` and `rows[1]` are taken as "the permissions").
- the contract read's framing (near 16766) and the agreement of `requires` and `ensures` (near 39751): cells beside elements.
- `held_keys` and the entry's loop places (near 28890 and 31149): no cell place for a read-only block, else its share is counted twice.
- `permission`'s text at a store through a pointer: as record 0078 item 13 (Commit 1's `block_call_rows` and `text_of`).
**Before any code:** list with file:line every place that reads `*g.type.element` or assumes an array of a read-only global, and what a scalar does there. **Default deny:** a shape the builder does not know is an `internal_error`, never a silent skip.
Part G1 first (a scalar), then hand back; Part G2 after Commit 3, by a second briefing. Self-test: positives and, per row of the group, a variant that must fail. No `inhale`, no new axiom.
