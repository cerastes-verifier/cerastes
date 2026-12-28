# il-analyst-l2 report 1 (M4.5e3 session 3): the reach of a `check`'s rows, the cell places, A2 prepared

Paths: W = the worktree, S = W/build/m4.5e3/s3, D = S/il-analyst-l2. Only `W/src/vir/lower.cpp` changed by me in this part (on top of il-analyst-l's F1b). Built (-Werror) into W/build; `format.sh --check`: 179 files conform. No counsel call. Nothing unsound found.

## 1. REACH REPAIRED (`fq_check_rows`, new `reach_parts`, `lowered_truth`)
A conjunct of a read's guard that reads memory is now taken apart: a conjunction into its parts, `!(a || b)` into `!a` and `!b`, through `!!` and C's `(x ? 1 : 0) != 0`; only parts that read memory are left out. A positive disjunction, `?:`, a negated conjunction or an atom that reads memory is left out whole. Done for EVERY class, scalars too.
- C needs the round-trip peel: there the guard is `!((( (!R?1:0)!=0 || (!u?1:0)!=0) ?1:0)!=0)`, not `!(!R || !u)` (seen in D/probe/before/page.c23.vpr).
- Consequence of the peel, beyond the briefing's words: a wrapped C conjunction (`a && b` as one operand) is also split, as C++'s already was by `conjuncts`. No baseline file moved.
- Baseline: self-test 11734 base files 0 differ (D/st-2: 5918 lowering / 1849 rejections, 0 problems); every test or example naming a quantifier regenerated (595 files, no prover), against S/base/vpr 1434 files 0 differ.
- Silicon, this build: page forall_struct_loop.c in the unparenthesised spelling verified (c23, c++20); its outside twin `out-of-bounds` (2 rows), unwritten twin `uninitialized`. forall_struct_check_writes.c unparenthesised: verified (both); outside `out-of-bounds`, unwritten `uninitialized`. Scalar `!R || a[k]==5 || a[k]>=0` (il-analyst-l's probe, `out-of-bounds` before): verified. Files in D/probe/.
- Rows before/after: S/il-analyst-l2-state.md. The `.v`-initialized false alarm stands.

## 2. Cell places
- Behind a loaded pointer: KEPT, tested. mutator-land's `tests/memory/forall_struct_loop_sites.c` verifies and `negative/..._sites_wrong.c` gives exactly its five expected lines (both modes, this build). Also D/cells/load.c verified, load_wrong.c `invariant-preserved`.
- Global structure's atom (not named in the briefing): same test, kept.
- `owns_block` site's cells: UNMARKED (`loop_places`: `VCell::block` -> `elem_st` null). A leaf read through a pointer needs a range over the structure in the `requires`, and an `owns_block` beside it is refused (record 0064 item 7): D/cells/block.c, block_load.c, both rejected. Nothing can test it. Record item 4 / limits list: add "cells of an `owns_block` site".

## 3. A2 prepared, NOT applied: D/a2/a2.patch (133 lines; `git apply --check` passes on today's lower.cpp; the patched copy passes -fsyntax-only with the build's flags; NOT run: checker and encoder refuse the form)
- `old_in_invariant`: accepts member steps over `ElemAddr(ForallArg, Bound)`; a pointer member stays an internal error.
- `fq_loop_read`: the entry read of a non-pointer leaf goes to `inv_entry_read` with `st`, `leaf`.
- `entry_range_places(sfx, st)`: for a leaf, the `requires` range atoms of the formals over `st` (offsets included), tested on the element's slot; no cell atom, block, array part or global (as for scalars: an entry value owned only through one is a false alarm).
- `inv_entry_read`: value and flag on the leaf receiver inside unlabeled `old`, the framing row against those places.
- What else A2 needs, not mine: check.cpp `old_in_invariant` (about L12631) takes only `Deref(ElemAddr(..))` -> member steps, `bool`/integer leaf; encode.cpp `old_element_in_quantifier` requires the operand to be a subscript node (`is_subscript_node(in)`), so `p[k].x` is refused there.
- Assigned parameter (your question): the lowering would NOT read the entry parameter's element. It reads the entry HEAP at the slot of the pointer's CURRENT value (`old(.. loc(block_of(v_a__0), q0) ..)`, D/a2/scalar_old.vpr: locals keep their value inside `old`), framed against the ranges of the formal. So the refusal in check.cpp and the encoder must stand for member reads too.

## For the others (also in my state file)
- mutator-land: parentheses in the drafts and the page are no longer needed; parenthesised programs emit the same text.
- lint-owner: a `check` row's reach may now hold `!(..)` conjuncts taken from a disjunction; it still reads no memory.
