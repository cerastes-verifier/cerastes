# Table T-P: rows of src/vir/lower.cpp that state a local's (or parameter copy's) permission (il-analyst-l, 2026-12-25; lower.cpp = cac04e8c37)

[R] = read in the code or in output of this session; [I] = inferred. Line numbers: lower.cpp at cac04e8c37 (unchanged in the worktree).

## A. Rows that need the const share after the freeze (all [R])

| Lines | Function | What it states | Before its declaration? | Change |
|---|---|---|---|---|
| 6492-6501 | scope_exit, scalar | `may_write(r,t,true)`: perm(v),perm(d),perm(lv) == write; exhale acc v, d (bare), lv | yes: ret, leave_to, block end, switch end | v,d at write/2 (row and exhale); lv stays |
| 6399-6412, 6458-6489 | scope_exit, structure | per cell leaf `may_write(..,false)`; exhale of acc v,d per leaf; live == write; exhale lv | yes | per leaf at write/2 |
| 6413-6455 | scope_exit, array member of a structure | marked rows `range_perm(tr,..)` (scalar element 6450-6453); row_perm 6427, elem_leaf_perm 6442 | yes | 6450-6453 amount write/2; 6427 and 6442: internal error for a frozen var (frozen_rules refuses those shapes: interface-notes 5.2) |
| 6367-6381 | array_scope_exit, scalar elements | marked range_perm ×2; live == write; exhale ×2 + lv | yes | amount write/2 (the E lo/hi overload of range_perm) |
| 6276-6366 | array_scope_exit, structure / matrix / row elements | elem_*_perm, mat_perm, row_perm | yes | internal error for a frozen var (out of Part L) |
| 26736-26749 | ap_perm | the array place's whole extent with no amount (write) | yes: a loop before the declaration carries the cell (allocated at block entry) | amount write/2 when ap.var is in the lowered set; mat_perm / leaf_perm branches: internal error for a frozen ap.var |

ap_perm's users, all in loop() (S14's function: not edited, the helper is enough): 30945-30946 (entry), 30986-30987 (invariant), 31773-31774 (back edge).
`range_perm` itself needs no change (it has the amount parameter). No row inside loop() or ret() states `write` for a local by itself.

## B. Rows that take their amount from perm(..) or only test it: unchanged [R]

- Loop places of scalar and structure cells: snapshots `kl/kv/kd := perm(..)` (30808-30840), invariants `acc(.., kv)` (30858-30870), back edge `perm < kv` (31690-31720). Value kept under `0 < kv < write` when reached, `kv > none` when not: a frozen cell keeps its value.
  `place_cell_snapshot`/`own_cell_perm` (14420-14449) subtract only read-only groups, and only for parameter places (place_beside_groups: never a local cell).
- Lends (call_atoms, 19089 on): amounts = least of perm(value), perm(flag), perm(liveness), caller's amounts, divided by n+1. `reads`/`reads_range` lends of a frozen local work (spike cl_frozen.vpr). An `owns` lend asks write and fails: wanted.
- Array copy (8000-8075): the source at `rd = min(perm v, perm d)`; only the destination is asked whole. Struct copy (7836, 17597), struct param copy (35811, internal): destination writability, before the freeze for an initializer.
- write_cell (7366), store (8227, 17750): `may_write` of the destination. After the freeze these must fail: that is the point. (Message: see D.2.)
- split_candidates / result_splits / given_result_splits: case splits only. held_updates (4620), owner_rows (34462-34473), block_rows (9781), wblock/owner invariants: heap blocks and tokens, never a local cell.
- written_amounts (29324): a loop clause `owns` asks write (fails for a frozen local: wanted).
- alloc methods give write (alloc_cell 6014); zero_fill (zero_arr_) needs write and stands before the freeze.
- entry_snapshots, entry_checks, block_entry_checks, global_owner_entry, recursion measures, function-type dispatchers, main's program_start and amt_0: contract places, globals and values; no local's permission.
- liveness rows (`lv == write`, `kl`): unchanged (the liveness cell stays whole).

## C. Which paths reach an exit (rows of A run by the lowered-freeze set at the point of the jump)

| Path | Where the rows are printed | Set | Right? |
|---|---|---|---|
| block end | at the closing brace | text | yes |
| break / continue (loop) | inline before the goto (leave_to 23595-23607; loop jump_depth 29538: the body block is above the depth) | at the jump | yes |
| goto out | inline before the goto (23489); the label prints nothing | at the jump | yes: probe jumps.vpr lines 114 (before the declaration, write) and 165 (after) both before `goto l_user_out__2` |
| return outside loops | inline (ret 24023-24026) | at the jump | yes |
| return inside a loop | generated at the return, then moved into a landing (24071-24078), printed after `goto l_end` (35951-35965) | at the jump (generation time) | yes. The landing holds the exits of every open scope, loop body first, parameters last. PRINTED after the freeze even when the return stands before the declaration: jumps.vpr 173-175 (l_ret__1, write) after v_k's write at 119 |
| switch body, `break` or unmatched value with no `default` | ONE exit, after `label l_brk__n` (23902-23906) | **mixed** | **NO**, see D.1 |

A switch body's cells are allocated BEFORE the dispatch (23835-23838), the dispatch without a default is `goto l_brk__n` (23886), and `break` does not run the body's exit (jump_depth 23884 is above the body scope). `continue`, `return` and `goto` leaving the body run their own exits with the set at the jump: right.
A label with incoming gotos from before and after the declaration, leaving the block: each goto prints its own exits; the label none.

## D. Open points for the orchestrator

1. **The switch exit is a join (false `lifetime` on programs that verify today).** Probes probes/sw_nodefault.c, probes/sw_break.c (both `verified` on today's build). Their Viper with the freeze as item 2 states it (probes/*_naive.vpr): `Assert might fail ... perm(v_k__1.v_int) != write / 2 ...` at the body's exit, both.
   Only scalar and structure-scalar leaves fail (exact `==`); an array's rows `acc(.., write/2)` pass with write held. Only locals declared DIRECTLY in the switch body (a braced case block is its own scope and is right). The case/default rule does not close it (`break` before the declaration, and no matching label, need no label behind it).
   - **B, recommended: freeze on the edge.** Before each `goto l_brk__n` whose local's freeze has not been lowered (a `break` of this switch textually before the declaration; the dispatch without a default), lower item 2's freeze rows for that local; the set is not changed. Every path to the exit then has frozen, so the exit rows stay the record's `== write/2` and "Which exits" holds as written.
     Probes `*_edges.vpr`: verified (2 of 2); with an eighth of the value cell held back before the exit (`sw_break_edges_fail_kept.vpr`): 1 error at the exit. unfreeze.py removes these rows by the same shape. Changes: item 2 (the freeze also stands on these edges), frozen_rules unchanged, the lint "once per frozen local" becomes "once per path".
   - A: the switch-body exit states `perm >= write/2` (`!(perm(v) < write/2 || ...)`) and exhales the half. Probes `*_atleast.vpr` verified; `sw_break_atleast_fail_kept.vpr`: 1 error. Sound (a frozen path holds at most the half, so `>=` is `==` there; an unfrozen path never had the object's address taken), but it is a second exit rule and leaves permission to a dead cell.
   - C: refuse a frozen local declared directly in a switch body: newly refuses programs accepted today (a stop rule).
2. Item 13's "writes to the `const` object `x`" is a message of lower.cpp's store rows; unreachable in Part L by source text (the cast is refused); in Commit 2 the plan gives il-analyst-L nothing. I would build it in Step 2 (root: `s.addr` is `&x` of a frozen x, under `ElemAddr`/`MemberAddr`) with a self-test case (interface-notes 5.5 allows building the store).
3. **Lint wording (item 13, "after the freeze in the text ... before it"):** a landing breaks text order (C, `return` inside a loop): l_ret__K printed behind the freeze states `write` when its `goto` stands before the declaration. lint_freezes must judge a landing at its `goto`. For the lint-owner.
4. **Structure leaves out of Part L:** an array member of structures or of rows in a `const` structure must be refused by the encoder's gate (interface-notes 5.2 says frozen_rules refuses it); the lowering makes it an internal error.
