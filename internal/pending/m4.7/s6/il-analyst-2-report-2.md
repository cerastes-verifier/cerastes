# il-analyst-2 report 2 (M4.7 s6): spike S63, predicate loops over a list held by reference (item 23)

**Outcome: S63 passes for B1, B2 and (c), with returns inside the loop.** Every right fixture verifies, every wrong twin
fails at its row, every `assert false` probe in a right fixture fails. [R] No new kind of Viper row, no `inhale`, no
axiom: the rows are today's cell carry, predicate-loop rows and item 16's rows with the cell's text as the argument.
Two calls for you: (1) B2 must refuse a function that assigns `n`; (2) whether B1 writes the separation row at the loop
(item 23 names it for B2; I put it in both and recommend both).

Paths: A = build/m4.7/s6/il-analyst-2/s63 (base.c, base.vpr, gen.py, gen2.py, gen3.py, sep.py, read.c, noinst.c, fix/);
logs in A/../logs/.

## Method [R]
- Emission: the merged frozen base (`frozen/base`, a263fab538; copy in `il-analyst-2/bin-merged/`), `silicon_timeout`
  hook, from `A/base.c` (functions today's build accepts: a by-reference `push` over an address-taken local, a predicate
  loop over a plain local, loops carrying a cell and a `*n` place, `owns(*n) && nodes(*n)` without a loop, returns in
  loops). The rows of the six methods I composed from are identical to session 5's build.
- The generators compose new methods from those lines with names substituted (lines written by hand: the separation and
  instance rows over the cell text, the twins' wrong statements, the count clauses of the return fixtures).
- Silicon `--exhaleMode=2`, 16 provers, `memrun`, at most 2 at a time.

## The rows, per form
`c` = the cell, `a` = the value its cell holds (`c.v_ptr_struct_0_node`, read in each row, never a temporary).
"Today" = lowering writes it now; "new" = it does not.

| Where | B1 (item-17 local `head`) | B2 (`*n`, the atom's cell) | Today / new |
|---|---|---|---|
| before the `while` | cell snapshot `kl, kv, kd, vs, ds` | place snapshot and the `aw_*` rows of the user's `owns(*n)` | today (any loop carrying a cell; 0038 item 3) |
| | separation `a != null ==> lvloc(block_of(a)) != lvloc(block_of(c))` | same | new at a loop (today at calls and returns) |
| | held `perm(P(a)) >= write`; `a != null ==> perm(lvloc(block_of(a)).lv) == write`; `perm(P(a)) > none` | same | today over a local; new: `a` is a cell read |
| invariant, in this order | the cell's `acc` and preservation lines; the unit `acc(P(a)) && (a != null ==> acc(lvloc(block_of(a)).lv))`; the user's pure conjuncts | the place lines; the unit; the pure conjuncts (`old(count(p_n.v)) + i`) | unit: today's text, new argument; the carrier beside it is what 0070 item 11 and item 17 forbid today |
| head of the body | nothing of its own (the call rows of `push` follow) | same | today |
| back edge | cell perm row; separation; held; liveness; framing; `forperm t [t.tok] :: false`; `perm(P(a)) <= write`; `forperm x [P(x)] :: x == a` | place rows; then the same | cell/place rows today; leak rows are 0070 item 11's with `a`; separation new at a loop |
| exit | scope end of `c`, the leak rows | the `ensures` rows (separation, held, liveness, `exm_P1__0`, clauses), the leak rows | today |
| `return` in the loop | value read in place, `goto l_ret__k`; the landing has `c`'s scope exit, then the result's rows | the landing has the `ensures` rows | today (S12) |

(c): no row at all. A loop that does not name `head` leaves the cell and the instance framed. Only the refusals go.

## Runs [R] (file: time; failing row per method)
| Fixture | Result |
|---|---|
| `b1_pos.vpr` 13 s: `b1_pos` (build k, count in the invariant, `check` after, dispose by reference), `c_pos` (a second list built in the loop beside `head`) | verified; 7 of 7 probes fail |
| `b1_check.vpr` 8 s: `check(count == i + 1)` inside the body | verified; the `+ 2` twin fails there |
| `b2_pos.vpr` 16 s: `b2_pos` (`fill`, count `== old + k`), `b2_ret_pos` (early `return`, `<= old + k`), `b1ret_handback` (the list returned from inside the loop), `b1ret_dispose` (dispose, then `return`) | verified; 10 of 10 probes fail |
| `t_noinst` (invariant without the instance) | separation and held rows of the `push` call, and of the `dispose_ref` after the loop (`permission`) |
| `t_leak_list` / `t_leak_token` | `forperm x [P(x)] :: x == a` / `forperm t [t.tok] :: false` at the back edge |
| `t_count_entry` / `t_count_back` / `t_count_post` | invariant on entry / invariant not preserved / the `check` |
| `t_null_dropped` (`head = NULL; fold(nodes(NULL))`) / `t_null_nofold` | `forperm x .. :: x == a` (leak) / held row at the back edge |
| `t_stale` (`old = head; push; nodes_dispose(old)`) | held row of `old` (then a follow-on held row of `a` at the back edge) |
| `t_c_push_head_unnamed` (push to `head` inside a loop over another list) | separation and held rows of the `push` (then follow-on rows) |
| `t_c_no_dispose` | `forperm x [P(x)] :: false` at the end |
| `t2_dangling` (dispose `*n`, leave it) / `t2_dispose_ref` | held row at the back edge |
| `t2_store_unowned` (`*n = q`) | separation and held rows at the back edge (and a shape row, an artefact of my unconstrained `q`) |
| `t2_assign_n` (`n = q` in the body) | fails at the `n` rows (`perm(v_n.v) >= aw_v0__0`, held, ...) |
| `t2_leak_list` / `t2_count_post` | back-edge leak row / the clause |
| `t2_ret_dangling` (dispose, then `return` in the loop) | the landing's held row |
| `t1_ret_leak` / `t1_ret_leak_void` / `t1_ret_count` | `forperm x .. :: x == res` / `:: false` / the clause |

`b1_twins.vpr` 16 s, `b2_twins.vpr` 28 s. No twin verifies, and none fails only elsewhere.

**The separation row, isolated** (`sep.py`, `logs/sep.log`, 9 s): an impossible state where the list's head is the
cell's own block. With the row: it alone fails. Without it, with a full cell share: every instance row passes and only
the exhale (written by hand, standing for the invariant's) fails ("insufficient permission", `internal`). Without it, with the honest share `amt_0`: the liveness
row fails (`permission`). So it is for the category, as at calls. No C program reaches it alone: dropping it from the
loop will survive `viper_mutate`; a hand state (a VIR self-test case) is the only pin.

## Points for the builder and the auditor
- **B2 and an assigned `n`.** Refuse a loop of this kind in a function that assigns `n` or takes `&n` (positive test:
  neither). [I] If the unit were written over `p_n` while `n` may move, the invariant's `*n` would name another cell than
  the one checked; written over `v_n` (as here) the twin fails, but at rows that say nothing about the assignment.
- **The argument is re-read from the cell in every row.** The head of the loop havocs a written cell (`kv == write`),
  so nothing stale survives; only the unit re-ties the value (`t_stale`, `t_null_*`).
- **(c), a loop that only reads `head`:** today's carry keeps the value (`kv > none ==> c.v == vs`; `read.c` verifies in
  today's build). With the instance framed that is enough. A *predicate* loop that reads `head` without `P(head)` in its
  invariant was not spiked: it meets 0070 item 11's holder rule, which the encoder must answer for.
- **Two messages for a missing instance** (`t_noinst`): today's build already reports, for the accepted program
  `A/noinst.c` (a plain invariant), both "...`head` may point to the object that holds it, or `nodes(head)` is not held
  here" and "...which this function does not hold" at each call [R, a real `cerastes verify`]. A test lists both.
- **Lint** (`lint_viper.py` of the base tree on spliced files: its map messages are artefacts of a stale map): it
  refuses a predicate name and a getter application over a cell read in a loop invariant and in the back-edge leak rows
  (`fix/lint_b1.vpr` lines 376, 377, 404, 405). New shapes for the lint-owner. [I] The separation row at a loop too.
- **Refusals that must go** (from record 0076 item 17 and 0070 item 11; not read in the code this session): the
  encoder's `settle_predicate_loops*` and `check.cpp`'s predicate-loop rule, for exactly these two carriers.

## Tests to write (c23 and c++20)
`tests/memory/pred_addr_loop_*.c` (B1, (c)): build and count; `check` in the body; a loop beside the local; return
hands the list back; dispose then return. Twins: the rows of `t_noinst` to `t_c_no_dispose` and `t1_ret_*` above.
`tests/memory/pred_place_loop_*.c` (B2): `fill`; `fill` with an early return. Twins: the `t2_*` rows; `t2_assign_n` as a
rejection. `A/base.c` has the functions; the loops are only in the generators (today's build refuses them).

Not run: C++20; the real encoder, `check.cpp` and lowering; two loops in one function or nested loops; `break`,
`continue`; a `do` loop; a sequence getter; `filter` through a function pointer in the loop; a driver run of any twin
(categories are by the rows' existing kinds [I]). Processes: none of mine left.
