# M4.5f3 planning spike: magic wands for a walk that keeps its structure (2026-12-10)

**Where the files are now:** the generators (`gen.py` to `gen7.py`, run from that directory), the three bases and the
working forms `p_main.vpr`, `e_two.vpr`, `g_tree_wand.vpr`, `h_count.vpr` are in `spikes/wand/`; every other variant is
rebuilt by its generator. This report is S14's input (`internal/notes/s14.md`), not M4.5f3's.

Run by the planning session itself (the spike agents would not write under plan mode), on the pinned Silicon
(`6b540aa4`), with cerastes's command line (`--exhaleMode=2`, one verifier), one run at a time. Bases: the Viper
cerastes emits today for `tests/memory/negative/own_list_loop_walk_keeps.c` (135 lines) and for an iterative
`tree_contains` written for the spike (`g_tree.c`, 206 lines of Viper), hand-edited by the generators `gen*.py`.
Every file and its Silicon output are in this directory. [ran] unless marked.

## Results

| Spike | File | Verdict | Time |
|---|---|---|---|
| (a) kept list walk, instance measure `decreases PL_node__0(v_n__0)` kept, the list in `requires` and `ensures` | `a_main.vpr` (wand sides written out), `a_pkg_before_move.vpr` | verifies | 3.5 s |
| (a) the same with the wand's sides wrapped in a predicate `PW` (below) and the wand leak rows | `p_main.vpr` | verifies | 5.0 s |
| (a1) no final `apply` | `a1_no_apply.vpr` | fails: postcondition, no permission to `PL_node__0(p_n__0)` | |
| (a2) no back-edge `package` | `a2_no_backedge_pkg.vpr`, `p_no_backedge.vpr` | fails: today's token row `forperm t [t.tok] :: false` at the back edge | |
| (a4) proof script without its `fold` | `a4_no_fold.vpr` | fails: "Applying wand might fail", and the token row | |
| the wand without the liveness permission in its sides | `a_no_lv.vpr` | fails: invariant not preserved (`lv`), postcondition | |
| (b) a write into each node of the kept walk | `p_write.vpr` | verifies (the instance measure holds) | 3.8 s |
| (c) the C test as written (no `ensures` of the list), final `apply` kept | `c1_drop_list.vpr` | fails: `forperm x [PL_node__0(x)] :: x == null` at the end (the leak moves from the back edge to the function's end) | |
| (c) no `ensures`, no final `apply`, today's leak rows only | `c2_drop_no_apply.vpr` | **VERIFIES: an un-applied wand hides the leak from both of today's rows** | 3.8 s |
| (c) the same with a wand leak row | `p_no_apply_noens.vpr` | fails at `forperm a: Ref, b: Ref [acc(PW(a)) --* acc(PW(b))] :: false` | |
| (c) a `forperm` over the wand with its sides written out (`acc(PL(a)) && (a != null ==> acc(lvloc(block_of(a)).lv))`) | `a1b_*`, `c2w_*`, `aw_*`, `a2w_*` | refused by Silicon: "Quantified arguments can only be used directly" | |
| (d) `unfold`/`fold` inside a `package` script, in a loop with an instance measure | `p_main.vpr` (its script unfolds `PW` and folds `PL` and `PW`) | verifies; no consistency error | |
| (e) two lists held, one walked | `e_two.vpr` | verifies | 5.0 s |
| (g) iterative tree descent that keeps its tree (one `package` after the `if`/`else`) | `g_tree_wand.vpr` | verifies | 10.6 s |
| (g) the same with `--moreJoins=2` | `g_tree_wand_mj.vpr` | FAILS ("Accessing predicate instance might fail" at the loop's measure; a liveness row) | |
| (g) script without the fold of the passed node | `g_tree_nofold.vpr` | fails: folding `PW`, and the token row | |
| (h) a count carried through the wand: right side `acc(PW(h0)) && cntW(h0) == w_k + old[lhs](cntW(cur))`, `ensures res == cnt(p) && cnt(p) == old(cnt(p))` | `h_count.vpr` | verifies, no helper assert | 3.9 s |

Not run: D5's consuming shape with a wand (inferred: no help, the refold of the measured instance itself changes
its snapshot); a Seq-valued fact through the wand; `forperm` over the value-carrying wand; non-determinism over
repeated runs (each file ran once or twice with the same verdict).

## What an encoder rule would emit (the form of `p_main.vpr`)

- Per node predicate `PL_<s>` walked by a kept loop, one wrapper predicate (no recursion, never a measure):
  `predicate PW_<s>(x: Ref) { acc(PL_<s>(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write)) }`.
  It is needed because Silicon accepts a `forperm` over a wand only when the bound variables are used directly as
  arguments, and the liveness permission must be inside the wand's sides.
- Ghost locals per loop: `w_h0` (the cursor at entry), `w_prev` (the cursor at the top of the iteration).
- Before the loop (after today's entry fold on demand): `w_h0 := cur; package acc(PW(cur)) --* acc(PW(w_h0))`.
- Loop: `invariant acc(PW(cur)) --* acc(PW(w_h0))`; today's instance row and `decreases PL(cur)` unchanged.
- Top of the body, after the exit test: `w_prev := cur`.
- Back edge, after today's fold on demand and instance rows, before the leak rows:
  `package acc(PW(cur)) --* acc(PW(w_h0)) { unfold acc(PW(cur)); fold acc(PL(w_prev)); fold acc(PW(w_prev)); apply acc(PW(w_prev)) --* acc(PW(w_h0)) }`.
- Back-edge leak row: `assert forperm a: Ref, b: Ref [acc(PW(a)) --* acc(PW(b))] :: (a == cur) && (b == w_h0)`.
- After the loop: `fold acc(PW(cur)); apply acc(PW(cur)) --* acc(PW(w_h0)); unfold acc(PW(w_h0))`.
- Function end: `assert forperm a: Ref, b: Ref [acc(PW(a)) --* acc(PW(b))] :: false` and
  `assert forperm x: Ref [PW(x)] :: false`.
- Do not pass `--moreJoins`.

## Added after the advisor's review (the same day)

| Check | File | Verdict |
|---|---|---|
| a kept loop that does not advance (the body after the exit test removed) | `t_noadvance.vpr` | fails: "Loop might not terminate" at the measure: the instance measure is not vacuous |
| `assert false` after the back-edge `package` | `t_vacuity.vpr` | fails: the body is not vacuous |
| the value-carrying wand of (h), no `ensures`, no final `apply`, today's leak rows only | `hv_noapply_norow.vpr` | VERIFIES (the leak is missed, as for the plain wand) |
| the same with `forperm a: Ref, b: Ref, k: Int [acc(PW(a)) --* (acc(PW(b)) && cntW(b) == k + old[lhs](cntW(a)))] :: false` | `hv_noapply_row3.vpr` | fails at the row (the leak is caught) |
| the same with `assert perm(<the wand over cur, w_h0, w_k>) == none` | `hv_noapply_rowperm.vpr` | fails at the row |

So every wand shape needs its own leak row (a `forperm` whose bound variables are the wand's holes, or a `perm(...) ==
none` of the one wand the encoder packaged), or a structural rule that only the encoder writes `package` and `apply`.
Not spiked: the three termination limits the row inherits (a subtree written or borrowed before a recursive call; a
call into a recursion cycle from a loop; D5's consuming loop). None is a kept walk and no wand reaches them.
