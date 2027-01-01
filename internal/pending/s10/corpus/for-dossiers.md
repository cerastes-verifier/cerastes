# Safe C holes worth knowing for A1 and A4 (full list: safe-c-index.md)

Paths under `build/s10/corpora/safe-c/clang/utils/safe-c/holes/`, `.c`. Errors read from the source, not run.

## Pointers and lifetimes (A1)

1. **A borrow of a field kept across a callee that frees the owner:** `fields/f07` (a loop re-aims the field
   pointer), `fields/h12` (pointer taken one turn, freed the next), `fields/g09` (cursor moved under an `if` in a
   loop), `fields/f14` (two parameters name one box), `fields/h09` (`?:` picks which box).
2. **Callee frees or returns what `*p` owns, the old borrow lives:** `frees/oo1`, `oo3` (arguments alias),
   `oo4` (`two(&x,&x)`), `oo5` (result comes from `*p`), `oo7` (null after the call, tested before it).
3. **Dangling stack:** `frees/m4`, `m5` (alloca leaves through `char **` / a struct out parameter), `frees/m6`,
   `round13/macro-view`, `macro-view-shadow` (address of an inner block's local kept in a struct).
4. **Arithmetic past the end through a member or a call's result:** `round7/e039`, `h013`, `h020`
   (`(p + two())->arr`), `blind3/group-base-reassigned`, `group-index-ignored` (length kept for the wrong object).
5. **One expression, unordered effects:** `fields/h01`, `h02` (a later argument frees what an earlier one reads),
   `runs/order-w07` (`&tbl[*q][(free(q), 1)]`), `blind3/bidi_field_assign_order*`, `ptr_plus_index_order*`
   (`*` = variadic call in it).

## Heap and aggregates (A4)

1. **A structure copy duplicates an owner, then both freed:** `blind2/p/u2_desig` (initializer), `u2_ret`
   (compound literal result), `u_assign_val` (`y = x = mk()`), `u_assign_arg`, `o_tern_move`
   (`(c ? &a : &b)->p = t`).
2. **One pointer in two cells or members:** `blind2/p/p_movefree_arr`, `p_param_loop`, `p_dblmove_h`,
   `p_local_clr`, `dfree`.
3. **`free` of an interior or non-heap address:** `frees/f6` (`&s->b`), `f10` (callee returns `p + 1`),
   `f7` (through a member after `p += 2`), `f5`, `juliet/j_h5` (from an array element).
4. **A string's last NUL overwritten, then read:** `blind3/terminator-later-argument`,
   `terminator-noescape-alias`, `terminator-returned-into-buffer`, `terminator-incremented`,
   `terminated-array-bytes`.
5. **Bytes written over a pointer member, then followed:** `void/w05` (loop over `(char *)&a`), `w06`, `v02`,
   `v04`, `v01` (`void *` cast back to another struct).
