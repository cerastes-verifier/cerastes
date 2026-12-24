# Part B rows (il-analyst-b): a predicate loop over a list held by a local's address, as emitted (B1)

The source of this text is the VIR self-test case `ref_local_push_loop` (`src/viper/selftest_cases95.inc`), emitted by the b-dev build. `head` is a cell local (`v_head__1`), the loop is `for (...) invariant(nodes(head) && 0 <= i && i <= 3 && nodes_count(head) == i) { push(&head); i++; }`.

Shape, in order:
1. Before the loop: the cell's snapshots (kl, kv, kd, ds, vs: today's cell carry); **the framing row** `assert perm(c.v) > none`; **the separation row** `assert (c.v != null) ==> (lvloc(block_of(c.v)) != lvloc(block_of(c)))`; held `perm(P(c.v)) >= write`; liveness `(c.v != null) ==> perm(lvloc(block_of(c.v)).lv) == write` (nullable predicate); the user clauses' framings (existing rows, over the guarded chain).
2. Invariant: cell acc lines; flag lines; **the unit over the bare cell read** `acc(P(c.v), write) && (c.v != null ==> acc(lvloc(block_of(c.v)).lv, write))`; the user clauses (a getter over `head` is written over the guarded chain `kv > none ? c.v : null`, as before).
3. Back edge: cell perm row; framing; separation; held; liveness; user framings; `forperm t [t.tok] :: false`; `perm(P(c.v)) <= write`; `forperm x [P(x)] :: x == c.v`; `forperm x [Q(x)] :: false` per other predicate.
4. With `nodes(cur)` beside it: the counted row of 0074 item 10 (ref_local_push_loop_beside_holder) and the separation row for `cur`'s instance too: `(v_cur != null) ==> lvloc(block_of(v_cur)) != lvloc(block_of(c))`.
The separation rows come from `place_separation_rows`, message "this loop's invariant needs ..., but `x` may point to the object that holds it, or ... is not held here when the loop begins / when an iteration ends"; the framing row's message is "this loop's invariant reads `head`, which this function does not hold when the loop begins". Both are category `permission`; at the back edge at the body's closing brace with a note at the conjunct.
Hand-made state: `tests/viper-smoke/loop_cell_separation_fail.vpr` + `loop_cell_separation.vpr` (without the row, Silicon reports `invariant-entry:insufficient.permission`: checked).

## The emitted lines (before the loop, the loop)
```
  kl_v_head__1__0 := perm(lvloc(block_of(v_head__1)).lv)
  kv_v_head__1__0 := perm(v_head__1.v_ptr_struct_0_node)
  kd_v_head__1__0 := perm(v_head__1.d_ptr_struct_0_node)
  ds_v_head__1__0 := false
  if (kd_v_head__1__0 > none) {
    ds_v_head__1__0 := v_head__1.d_ptr_struct_0_node
  }
  if (kv_v_head__1__0 > none) {
    vs_v_head__1__0 := v_head__1.v_ptr_struct_0_node
  }
  assert perm(v_head__1.v_ptr_struct_0_node) > none
  assert (v_head__1.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_head__1.v_ptr_struct_0_node)) != lvloc(block_of(v_head__1)))
  assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) >= write
  assert (v_head__1.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_head__1.v_ptr_struct_0_node)).lv) == write)
  assert ((0 <= v_i__0) && (v_i__0 <= 3)) ==> (kv_v_head__1__0 > none)
  assert kv_v_head__1__0 > none
  assert ((0 <= v_i__0) && (v_i__0 <= 3)) ==> (perm(P_nodes__0((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null)) > none)
  while (v_i__0 < 3)
    invariant ((-2147483648) <= v_i__0) && (v_i__0 <= 2147483647)
    invariant acc(v_head__1.v_ptr_struct_0_node, kv_v_head__1__0) && acc(v_head__1.d_ptr_struct_0_node, kd_v_head__1__0)
    invariant acc(lvloc(block_of(v_head__1)).lv, kl_v_head__1__0)
    invariant ((none < kv_v_head__1__0) && (kv_v_head__1__0 < write)) ==> (v_head__1.v_ptr_struct_0_node == vs_v_head__1__0)
    invariant (((kv_v_head__1__0 > none) && (kd_v_head__1__0 > none)) && v_head__1.d_ptr_struct_0_node) ==> (((v_head__1.v_ptr_struct_0_node == null) || (((v_head__1.v_ptr_struct_0_node == loc(block_of(v_head__1.v_ptr_struct_0_node), offset_of(v_head__1.v_ptr_struct_0_node))) && (0 <= offset_of(v_head__1.v_ptr_struct_0_node))) && (offset_of(v_head__1.v_ptr_struct_0_node) <= len(block_of(v_head__1.v_ptr_struct_0_node))))) && (((v_head__1.v_ptr_struct_0_node != null) && (offset_of(v_head__1.v_ptr_struct_0_node) < len(block_of(v_head__1.v_ptr_struct_0_node)))) ==> ((len(member(v_head__1.v_ptr_struct_0_node, 0)) == 1) && (len(member(v_head__1.v_ptr_struct_0_node, 1)) == 1))))
    invariant ((kd_v_head__1__0 > none) && ds_v_head__1__0) ==> v_head__1.d_ptr_struct_0_node
    invariant (kd_v_head__1__0 > none) ? v_head__1.d_ptr_struct_0_node : false
    invariant acc(P_nodes__0(v_head__1.v_ptr_struct_0_node), write) && ((v_head__1.v_ptr_struct_0_node != null) ==> acc(lvloc(block_of(v_head__1.v_ptr_struct_0_node)).lv, write))
    invariant ((0 <= v_i__0) && (v_i__0 <= 3)) ==> ((kd_v_head__1__0 > none) ? v_head__1.d_ptr_struct_0_node : false)
    invariant ((0 <= v_i__0) && (v_i__0 <= 3)) && (((((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) == ((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null)) ? pg_nodes_count__2((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) : 0) == v_i__0)
    invariant (((0 <= v_i__0) && (v_i__0 <= 3)) && (((((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) == ((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null)) ? pg_nodes_count__2((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) : 0) == v_i__0)) ==> (!(((3 - v_i__0) < (-2147483648)) || (2147483647 < (3 - v_i__0))))
    decreases 3 - v_i__0
  {
    assert v_head__1 != null
    assert (v_head__1 == null) || (((v_head__1 == loc(block_of(v_head__1), offset_of(v_head__1))) && (0 <= offset_of(v_head__1))) && (offset_of(v_head__1) <= len(block_of(v_head__1))))
    assert offset_of(v_head__1) < len(block_of(v_head__1))
    assert perm(v_head__1.v_ptr_struct_0_node) == write
    assert perm(v_head__1.d_ptr_struct_0_node) == write
    assert v_head__1.d_ptr_struct_0_node
    assert ((v_head__1.v_ptr_struct_0_node == null) || (((v_head__1.v_ptr_struct_0_node == loc(block_of(v_head__1.v_ptr_struct_0_node), offset_of(v_head__1.v_ptr_struct_0_node))) && (0 <= offset_of(v_head__1.v_ptr_struct_0_node))) && (offset_of(v_head__1.v_ptr_struct_0_node) <= len(block_of(v_head__1.v_ptr_struct_0_node))))) && (((v_head__1.v_ptr_struct_0_node != null) && (offset_of(v_head__1.v_ptr_struct_0_node) < len(block_of(v_head__1.v_ptr_struct_0_node)))) ==> ((len(member(v_head__1.v_ptr_struct_0_node, 0)) == 1) && (len(member(v_head__1.v_ptr_struct_0_node, 1)) == 1)))
    assert perm(lvloc(block_of(v_head__1)).lv) > none
    assert none < (perm(lvloc(block_of(v_head__1)).lv) / 2)
    assert (perm(lvloc(block_of(v_head__1)).lv) / 2) < write
    assert perm(lvloc(block_of(v_head__1)).lv) >= (perm(lvloc(block_of(v_head__1)).lv) / 2)
    assert (v_head__1.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_head__1.v_ptr_struct_0_node)) != lvloc(block_of(v_head__1)))
    assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) >= write
    assert (v_head__1.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_head__1.v_ptr_struct_0_node)).lv) == write)
    assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) > none
    assert ((v_head__1.v_ptr_struct_0_node == v_head__1.v_ptr_struct_0_node) ? pg_nodes_count__2(v_head__1.v_ptr_struct_0_node) : 0) < 100
    f_push__9(v_head__1, perm(lvloc(block_of(v_head__1)).lv) / 2)
    assert !(((v_i__0 + 1) < (-2147483648)) || (2147483647 < (v_i__0 + 1)))
    v_i__0 := v_i__0 + 1
    assert !(((perm(v_head__1.v_ptr_struct_0_node) < kv_v_head__1__0) || (perm(v_head__1.d_ptr_struct_0_node) < kd_v_head__1__0)) || (perm(lvloc(block_of(v_head__1)).lv) < kl_v_head__1__0))
    assert perm(v_head__1.v_ptr_struct_0_node) > none
    assert (v_head__1.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_head__1.v_ptr_struct_0_node)) != lvloc(block_of(v_head__1)))
    assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) >= write
    assert (v_head__1.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_head__1.v_ptr_struct_0_node)).lv) == write)
    assert ((0 <= v_i__0) && (v_i__0 <= 3)) ==> (kv_v_head__1__0 > none)
    assert kv_v_head__1__0 > none
    assert ((0 <= v_i__0) && (v_i__0 <= 3)) ==> (perm(P_nodes__0((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null)) > none)
    assert forperm t: Ref [t.tok] :: false
    assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) <= write
    assert forperm x: Ref [P_nodes__0(x)] :: x == v_head__1.v_ptr_struct_0_node
    assert forperm x: Ref [P_stack__1(x)] :: false
  }
```

## Beside a holder (`nodes(head) && nodes(cur)`), the loop only
```
  kl_v_head__1__0 := perm(lvloc(block_of(v_head__1)).lv)
  kv_v_head__1__0 := perm(v_head__1.v_ptr_struct_0_node)
  kd_v_head__1__0 := perm(v_head__1.d_ptr_struct_0_node)
  ds_v_head__1__0 := false
  if (kd_v_head__1__0 > none) {
    ds_v_head__1__0 := v_head__1.d_ptr_struct_0_node
  }
  if (kv_v_head__1__0 > none) {
    vs_v_head__1__0 := v_head__1.v_ptr_struct_0_node
  }
  assert perm(v_head__1.v_ptr_struct_0_node) > none
  assert (v_head__1.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_head__1.v_ptr_struct_0_node)) != lvloc(block_of(v_head__1)))
  assert (v_cur__3 != null) ==> (lvloc(block_of(v_cur__3)) != lvloc(block_of(v_head__1)))
  assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) >= write
  assert (v_head__1.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_head__1.v_ptr_struct_0_node)).lv) == write)
  assert ((v_head__1.v_ptr_struct_0_node != v_cur__3) || (v_head__1.v_ptr_struct_0_node == null)) && (perm(P_nodes__0(v_cur__3)) >= ((v_head__1.v_ptr_struct_0_node == v_cur__3) ? (2 * write) : write))
  assert (v_cur__3 != null) ==> (perm(lvloc(block_of(v_cur__3)).lv) == write)
  assert ((0 <= v_i__0) && (v_i__0 <= 3)) ==> (kv_v_head__1__0 > none)
  assert kv_v_head__1__0 > none
  assert ((0 <= v_i__0) && (v_i__0 <= 3)) ==> (perm(P_nodes__0((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null)) > none)
  while (v_i__0 < 3)
    invariant ((-2147483648) <= v_i__0) && (v_i__0 <= 2147483647)
    invariant acc(v_head__1.v_ptr_struct_0_node, kv_v_head__1__0) && acc(v_head__1.d_ptr_struct_0_node, kd_v_head__1__0)
    invariant acc(lvloc(block_of(v_head__1)).lv, kl_v_head__1__0)
    invariant ((none < kv_v_head__1__0) && (kv_v_head__1__0 < write)) ==> (v_head__1.v_ptr_struct_0_node == vs_v_head__1__0)
    invariant (((kv_v_head__1__0 > none) && (kd_v_head__1__0 > none)) && v_head__1.d_ptr_struct_0_node) ==> (((v_head__1.v_ptr_struct_0_node == null) || (((v_head__1.v_ptr_struct_0_node == loc(block_of(v_head__1.v_ptr_struct_0_node), offset_of(v_head__1.v_ptr_struct_0_node))) && (0 <= offset_of(v_head__1.v_ptr_struct_0_node))) && (offset_of(v_head__1.v_ptr_struct_0_node) <= len(block_of(v_head__1.v_ptr_struct_0_node))))) && (((v_head__1.v_ptr_struct_0_node != null) && (offset_of(v_head__1.v_ptr_struct_0_node) < len(block_of(v_head__1.v_ptr_struct_0_node)))) ==> ((len(member(v_head__1.v_ptr_struct_0_node, 0)) == 1) && (len(member(v_head__1.v_ptr_struct_0_node, 1)) == 1))))
    invariant ((kd_v_head__1__0 > none) && ds_v_head__1__0) ==> v_head__1.d_ptr_struct_0_node
    invariant (kd_v_head__1__0 > none) ? v_head__1.d_ptr_struct_0_node : false
    invariant acc(P_nodes__0(v_head__1.v_ptr_struct_0_node), write) && ((v_head__1.v_ptr_struct_0_node != null) ==> acc(lvloc(block_of(v_head__1.v_ptr_struct_0_node)).lv, write))
    invariant acc(P_nodes__0(v_cur__3), write) && ((v_cur__3 != null) ==> acc(lvloc(block_of(v_cur__3)).lv, write))
    invariant ((0 <= v_i__0) && (v_i__0 <= 3)) ==> ((kd_v_head__1__0 > none) ? v_head__1.d_ptr_struct_0_node : false)
    invariant ((0 <= v_i__0) && (v_i__0 <= 3)) && ((((((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) == ((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null)) || (((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) == v_cur__3)) ? pg_nodes_count__2((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) : 0) == v_i__0)
    invariant (((0 <= v_i__0) && (v_i__0 <= 3)) && ((((((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) == ((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null)) || (((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) == v_cur__3)) ? pg_nodes_count__2((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null) : 0) == v_i__0)) ==> (!(((3 - v_i__0) < (-2147483648)) || (2147483647 < (3 - v_i__0))))
    decreases 3 - v_i__0
  {
    assert v_head__1 != null
    assert (v_head__1 == null) || (((v_head__1 == loc(block_of(v_head__1), offset_of(v_head__1))) && (0 <= offset_of(v_head__1))) && (offset_of(v_head__1) <= len(block_of(v_head__1))))
    assert offset_of(v_head__1) < len(block_of(v_head__1))
    assert perm(v_head__1.v_ptr_struct_0_node) == write
    assert perm(v_head__1.d_ptr_struct_0_node) == write
    assert v_head__1.d_ptr_struct_0_node
    assert ((v_head__1.v_ptr_struct_0_node == null) || (((v_head__1.v_ptr_struct_0_node == loc(block_of(v_head__1.v_ptr_struct_0_node), offset_of(v_head__1.v_ptr_struct_0_node))) && (0 <= offset_of(v_head__1.v_ptr_struct_0_node))) && (offset_of(v_head__1.v_ptr_struct_0_node) <= len(block_of(v_head__1.v_ptr_struct_0_node))))) && (((v_head__1.v_ptr_struct_0_node != null) && (offset_of(v_head__1.v_ptr_struct_0_node) < len(block_of(v_head__1.v_ptr_struct_0_node)))) ==> ((len(member(v_head__1.v_ptr_struct_0_node, 0)) == 1) && (len(member(v_head__1.v_ptr_struct_0_node, 1)) == 1)))
    assert perm(lvloc(block_of(v_head__1)).lv) > none
    assert none < (perm(lvloc(block_of(v_head__1)).lv) / 2)
    assert (perm(lvloc(block_of(v_head__1)).lv) / 2) < write
    assert perm(lvloc(block_of(v_head__1)).lv) >= (perm(lvloc(block_of(v_head__1)).lv) / 2)
    assert (v_head__1.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_head__1.v_ptr_struct_0_node)) != lvloc(block_of(v_head__1)))
    assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) >= write
    assert (v_head__1.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_head__1.v_ptr_struct_0_node)).lv) == write)
    assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) > none
    assert ((v_head__1.v_ptr_struct_0_node == v_head__1.v_ptr_struct_0_node) ? pg_nodes_count__2(v_head__1.v_ptr_struct_0_node) : 0) < 100
    f_push__9(v_head__1, perm(lvloc(block_of(v_head__1)).lv) / 2)
    assert !(((v_i__0 + 1) < (-2147483648)) || (2147483647 < (v_i__0 + 1)))
    v_i__0 := v_i__0 + 1
    assert !(((perm(v_head__1.v_ptr_struct_0_node) < kv_v_head__1__0) || (perm(v_head__1.d_ptr_struct_0_node) < kd_v_head__1__0)) || (perm(lvloc(block_of(v_head__1)).lv) < kl_v_head__1__0))
    assert perm(v_head__1.v_ptr_struct_0_node) > none
    assert (v_head__1.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_head__1.v_ptr_struct_0_node)) != lvloc(block_of(v_head__1)))
    assert (v_cur__3 != null) ==> (lvloc(block_of(v_cur__3)) != lvloc(block_of(v_head__1)))
    assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) >= write
    assert (v_head__1.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_head__1.v_ptr_struct_0_node)).lv) == write)
    assert ((v_head__1.v_ptr_struct_0_node != v_cur__3) || (v_head__1.v_ptr_struct_0_node == null)) && (perm(P_nodes__0(v_cur__3)) >= ((v_head__1.v_ptr_struct_0_node == v_cur__3) ? (2 * write) : write))
    assert (v_cur__3 != null) ==> (perm(lvloc(block_of(v_cur__3)).lv) == write)
    assert ((0 <= v_i__0) && (v_i__0 <= 3)) ==> (kv_v_head__1__0 > none)
    assert kv_v_head__1__0 > none
    assert ((0 <= v_i__0) && (v_i__0 <= 3)) ==> (perm(P_nodes__0((kv_v_head__1__0 > none) ? v_head__1.v_ptr_struct_0_node : null)) > none)
    assert forperm t: Ref [t.tok] :: false
    assert perm(P_nodes__0(v_head__1.v_ptr_struct_0_node)) <= ((v_head__1.v_ptr_struct_0_node == v_cur__3) ? (2 * write) : write)
    assert perm(P_nodes__0(v_cur__3)) <= ((v_head__1.v_ptr_struct_0_node == v_cur__3) ? (2 * write) : write)
    assert forperm x: Ref [P_nodes__0(x)] :: (x == v_head__1.v_ptr_struct_0_node) || (x == v_cur__3)
    assert forperm x: Ref [P_stack__1(x)] :: false
  }
```

## The same rows from the real encoder
`$S/il-analyst-b/build.vpr` (+ `.vpr.map`), method `f_fill__5`: test-mutator's `pred_addr_loop_build.c`, C23. Same shape as above; the scope end of `head`, then `forperm t [t.tok] :: false` and `forperm x [P_nodes(x)] :: false` at `l_end`.
The whole B1 self-test set is `$S/il-analyst-b/st/ref_*.vpr` (17 files).

# Part B2 rows (il-analyst-c): a predicate loop in a function that holds `owns(*n) && nodes(*n)`, as emitted

Sources: the VIR self-test cases `ref_place_push_loop` and `ref_place_framed_by_loop*` (`src/viper/selftest_cases96.inc`), and the C program `test-mutator/B2/tests/memory/pred_place_loop_fill.c` through the reader (`il-analyst-c/emit/fill.vpr`, method `f_fill__5`).

`p_n` is the formal, `v_n` its copy (the cell is `v_n.v_ptr_struct_0_node`); the place of the `requires` atom stays an automatic place of the loop (`p_n`), the written `owns(*n)` is a written atom (`aw_*` snapshots, NOTAUTO, vacuous where `v_n == p_n`).

Order:
1. Before the loop: the place's snapshots (kl, kv, kd, ds, vs) and the written atom's (`aw_v`, `aw_d`, `aw_l`, `aw_s`); **the framing row** `assert perm(v_n.v) > none`; **the written atom's rows** (non-null, WF, in-block, `perm(v_n.v) == write`, flag, the shape row, the NOTAUTO row, liveness); **the separation row** `(v_n.v != null) ==> (lvloc(block_of(v_n.v)) != lvloc(block_of(v_n)))`; held; liveness; the user clauses' framings.
2. Invariant: the place's lines; the written atom's lines; **the unit over the bare read** `acc(P(v_n.v), write) && (v_n.v != null ==> acc(lvloc(block_of(v_n.v)).lv, write))`; the user clauses (`cerastes_old_value(g(*n))` is `old(.. pg(p_n.v) ..)`, the read bare: NOT the guarded chain).
3. Back edge: the place's permission rows; framing; the written atom's rows (`>= aw_v`, ..); separation; held; liveness; user framings; then the leak rows only: `forperm t [t.tok] :: false`, `perm(P(v_n.v)) <= write`, `forperm x [P(x)] :: x == v_n.v`, `forperm x [Q(x)] :: false` per other predicate.
4. A loop that does not name `n`: **no row at all** for `n`: no place, no snapshot, no framing, no separation; the instance and the cell stay in the frame.

## The emitted lines of `f_fill__5` (before the loop, the invariant, the body's end)
```
  v_i__2 := 0
  if (v_n__0 == p_n__0) { }
  if (lvloc(block_of(v_n__0)) == lvloc(block_of(p_n__0))) { }
  kl_p_n__0__0 := perm(lvloc(block_of(p_n__0)).lv)
  kv_p_n__0__0 := perm(p_n__0.v_ptr_struct_0_node)
  kd_p_n__0__0 := perm(p_n__0.d_ptr_struct_0_node)
  ds_p_n__0__0 := false
  if (kd_p_n__0__0 > none) {
    ds_p_n__0__0 := p_n__0.d_ptr_struct_0_node
  }
  if (kv_p_n__0__0 > none) {
    vs_p_n__0__0 := p_n__0.v_ptr_struct_0_node
  }
  aw_v0__0 := write
  aw_d0__0 := write
  aw_l0__0 := perm(lvloc(block_of(v_n__0)).lv)
  if (((p_n__0 != null) ==> (v_n__0 != p_n__0)) && (perm(v_n__0.v_ptr_struct_0_node) > none)) {
    aw_s0__0 := v_n__0.v_ptr_struct_0_node
  }
  assert perm(v_n__0.v_ptr_struct_0_node) > none
  assert v_n__0 != null
  assert (v_n__0 == null) || (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offset_of(v_n__0) <= len(block_of(v_n__0))))
  assert offset_of(v_n__0) < len(block_of(v_n__0))
  assert perm(v_n__0.v_ptr_struct_0_node) == write
  assert perm(v_n__0.d_ptr_struct_0_node) == write
  assert v_n__0.d_ptr_struct_0_node
  assert ((v_n__0.v_ptr_struct_0_node == null) || (((v_n__0.v_ptr_struct_0_node == loc(block_of(v_n__0.v_ptr_struct_0_node), offset_of(v_n__0.v_ptr_struct_0_node))) && (0 <= offset_of(v_n__0.v_ptr_struct_0_node))) && (offset_of(v_n__0.v_ptr_struct_0_node) <= len(block_of(v_n__0.v_ptr_struct_0_node))))) && (((v_n__0.v_ptr_struct_0_node != null) && (offset_of(v_n__0.v_ptr_struct_0_node) < len(block_of(v_n__0.v_ptr_struct_0_node)))) ==> ((len(member(v_n__0.v_ptr_struct_0_node, 0)) == 1) && (len(member(v_n__0.v_ptr_struct_0_node, 1)) == 1)))
  assert ((p_n__0 != null) ==> (v_n__0 != p_n__0)) ==> ((aw_v0__0 > none) && (aw_d0__0 > none))
  assert perm(lvloc(block_of(v_n__0)).lv) > none
  assert ((p_n__0 != null) ==> (lvloc(block_of(v_n__0)) != lvloc(block_of(p_n__0)))) ==> (aw_l0__0 > none)
  assert (v_n__0.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_n__0.v_ptr_struct_0_node)) != lvloc(block_of(v_n__0)))
  assert perm(P_nodes__1(v_n__0.v_ptr_struct_0_node)) >= write
  assert (v_n__0.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_n__0.v_ptr_struct_0_node)).lv) == write)
  assert ((true && (((0 <= v_i__2) ? 1 : 0) != 0)) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ==> (((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) || ((v_n__0 == v_n__0) && (aw_v0__0 > none)))
  assert ((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) || ((v_n__0 == v_n__0) && (aw_v0__0 > none))
  assert ((true && (((0 <= v_i__2) ? 1 : 0) != 0)) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ==> (perm(P_nodes__1(((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) ? v_n__0.v_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_v0__0 > none)) ? v_n__0.v_ptr_struct_0_node : null))) > none)
  while (((v_i__2 < v_k__1) ? 1 : 0) != 0)
    invariant ((-2147483648) <= v_i__2) && (v_i__2 <= 2147483647)
    invariant (p_n__0 != null) ==> (acc(p_n__0.v_ptr_struct_0_node, kv_p_n__0__0) && acc(p_n__0.d_ptr_struct_0_node, kd_p_n__0__0))
    invariant (p_n__0 != null) ==> acc(lvloc(block_of(p_n__0)).lv, kl_p_n__0__0)
    invariant ((p_n__0 != null) && ((none < kv_p_n__0__0) && (kv_p_n__0__0 < write))) ==> (p_n__0.v_ptr_struct_0_node == vs_p_n__0__0)
    invariant ((p_n__0 != null) && (((kv_p_n__0__0 > none) && (kd_p_n__0__0 > none)) && p_n__0.d_ptr_struct_0_node)) ==> (((p_n__0.v_ptr_struct_0_node == null) || (((p_n__0.v_ptr_struct_0_node == loc(block_of(p_n__0.v_ptr_struct_0_node), offset_of(p_n__0.v_ptr_struct_0_node))) && (0 <= offset_of(p_n__0.v_ptr_struct_0_node))) && (offset_of(p_n__0.v_ptr_struct_0_node) <= len(block_of(p_n__0.v_ptr_struct_0_node))))) && (((p_n__0.v_ptr_struct_0_node != null) && (offset_of(p_n__0.v_ptr_struct_0_node) < len(block_of(p_n__0.v_ptr_struct_0_node)))) ==> ((len(member(p_n__0.v_ptr_struct_0_node, 0)) == 1
    invariant ((p_n__0 != null) && ((kd_p_n__0__0 > none) && ds_p_n__0__0)) ==> p_n__0.d_ptr_struct_0_node
    invariant ((v_n__0 != null) && ((v_n__0 == null) || (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offset_of(v_n__0) <= len(block_of(v_n__0)))))) && (offset_of(v_n__0) < len(block_of(v_n__0)))
    invariant ((p_n__0 != null) ==> (v_n__0 != p_n__0)) ==> ((aw_v0__0 > none) && (aw_d0__0 > none))
    invariant ((p_n__0 != null) ==> (v_n__0 != p_n__0)) ==> (((acc(v_n__0.v_ptr_struct_0_node, aw_v0__0) && acc(v_n__0.d_ptr_struct_0_node, aw_d0__0)) && v_n__0.d_ptr_struct_0_node) && (((v_n__0.v_ptr_struct_0_node == null) || (((v_n__0.v_ptr_struct_0_node == loc(block_of(v_n__0.v_ptr_struct_0_node), offset_of(v_n__0.v_ptr_struct_0_node))) && (0 <= offset_of(v_n__0.v_ptr_struct_0_node))) && (offset_of(v_n__0.v_ptr_struct_0_node) <= len(block_of(v_n__0.v_ptr_struct_0_node))))) && (((v_n__0.v_ptr_struct_0_node != null) && (offset_of(v_n__0.v_ptr_struct_0_node) < len(block_of(v_n__0.v_ptr_struct_
    invariant (((p_n__0 != null) ==> (v_n__0 != p_n__0)) && (aw_v0__0 < write)) ==> (v_n__0.v_ptr_struct_0_node == aw_s0__0)
    invariant ((p_n__0 != null) && (v_n__0 == p_n__0)) ==> ((kv_p_n__0__0 == write) && (kd_p_n__0__0 == write))
    invariant ((p_n__0 != null) ==> (lvloc(block_of(v_n__0)) != lvloc(block_of(p_n__0)))) ==> (aw_l0__0 > none)
    invariant ((p_n__0 != null) ==> (lvloc(block_of(v_n__0)) != lvloc(block_of(p_n__0)))) ==> acc(lvloc(block_of(v_n__0)).lv, aw_l0__0)
    invariant ((p_n__0 != null) && (v_n__0 == p_n__0)) ==> (kl_p_n__0__0 > none)
    invariant ((v_n__0 == p_n__0) && (kd_p_n__0__0 > none)) ? v_n__0.d_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_d0__0 > none)) ? v_n__0.d_ptr_struct_0_node : false)
    invariant acc(P_nodes__1(v_n__0.v_ptr_struct_0_node), write) && ((v_n__0.v_ptr_struct_0_node != null) ==> acc(lvloc(block_of(v_n__0.v_ptr_struct_0_node)).lv, write))
    invariant ((true && (((0 <= v_i__2) ? 1 : 0) != 0)) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ==> (((v_n__0 == p_n__0) && (kd_p_n__0__0 > none)) ? v_n__0.d_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_d0__0 > none)) ? v_n__0.d_ptr_struct_0_node : false))
    invariant ((true && (((0 <= v_i__2) ? 1 : 0) != 0)) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ==> (!(((old((p_n__0.v_ptr_struct_0_node == p_n__0.v_ptr_struct_0_node) ? pg_nodes_count__0(p_n__0.v_ptr_struct_0_node) : 0) + v_i__2) < (-2147483648)) || (2147483647 < (old((p_n__0.v_ptr_struct_0_node == p_n__0.v_ptr_struct_0_node) ? pg_nodes_count__0(p_n__0.v_ptr_struct_0_node) : 0) + v_i__2))))
    invariant ((true && (((0 <= v_i__2) ? 1 : 0) != 0)) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) && ((((((((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) ? v_n__0.v_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_v0__0 > none)) ? v_n__0.v_ptr_struct_0_node : null)) == (((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) ? v_n__0.v_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_v0__0 > none)) ? v_n__0.v_ptr_struct_0_node : null))) ? pg_nodes_count__0(((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) ? v_n__0.v_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_v0__0 > none)) ? v_n__0.v_ptr_struct_0_node : nul
    invariant (((true && (((0 <= v_i__2) ? 1 : 0) != 0)) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) && ((((((((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) ? v_n__0.v_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_v0__0 > none)) ? v_n__0.v_ptr_struct_0_node : null)) == (((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) ? v_n__0.v_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_v0__0 > none)) ? v_n__0.v_ptr_struct_0_node : null))) ? pg_nodes_count__0(((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) ? v_n__0.v_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_v0__0 > none)) ? v_n__0.v_ptr_struct_0_node : nu
    decreases v_k__1 - v_i__2
  {
    if (v_n__0 == p_n__0) { }
    if (lvloc(block_of(v_n__0)) == lvloc(block_of(p_n__0))) { }
    assert v_n__0 != null
    assert (v_n__0 == null) || (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offset_of(v_n__0) <= len(block_of(v_n__0))))
    assert offset_of(v_n__0) < len(block_of(v_n__0))
    assert perm(v_n__0.v_ptr_struct_0_node) == write
    assert perm(v_n__0.d_ptr_struct_0_node) == write
    assert v_n__0.d_ptr_struct_0_node
    assert ((v_n__0.v_ptr_struct_0_node == null) || (((v_n__0.v_ptr_struct_0_node == loc(block_of(v_n__0.v_ptr_struct_0_node), offset_of(v_n__0.v_ptr_struct_0_node))) && (0 <= offset_of(v_n__0.v_ptr_struct_0_node))) && (offset_of(v_n__0.v_ptr_struct_0_node) <= len(block_of(v_n__0.v_ptr_struct_0_node))))) && (((v_n__0.v_ptr_struct_0_node != null) && (offset_of(v_n__0.v_ptr_struct_0_node) < len(block_of(v_n__0.v_ptr_struct_0_node)))) ==> ((len(member(v_n__0.v_ptr_struct_0_node, 0)) == 1) && (len(member(v_n__0.v_ptr_struct_0_node, 1)) == 1)))
    assert perm(lvloc(block_of(v_n__0)).lv) > none
    assert none < (perm(lvloc(block_of(v_n__0)).lv) / 2)
    assert (perm(lvloc(block_of(v_n__0)).lv) / 2) < write
    assert perm(lvloc(block_of(v_n__0)).lv) >= (perm(lvloc(block_of(v_n__0)).lv) / 2)
    assert (v_n__0.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_n__0.v_ptr_struct_0_node)) != lvloc(block_of(v_n__0)))
    assert perm(P_nodes__1(v_n__0.v_ptr_struct_0_node)) >= write
    assert (v_n__0.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_n__0.v_ptr_struct_0_node)).lv) == write)
    assert (v_n__0 != null) ==> (perm(lvloc(block_of(v_n__0)).lv) > none)
    assert perm(P_nodes__1(v_n__0.v_ptr_struct_0_node)) > none
    assert ((v_n__0.v_ptr_struct_0_node == v_n__0.v_ptr_struct_0_node) ? pg_nodes_count__0(v_n__0.v_ptr_struct_0_node) : 0) < 2147483647
    f_push__2(v_n__0, v_i__2, perm(lvloc(block_of(v_n__0)).lv) / 2)
    assert !(((v_i__2 + 1) < (-2147483648)) || (2147483647 < (v_i__2 + 1)))
    v_i__2 := v_i__2 + 1
    assert (p_n__0 != null) ==> (!((perm(p_n__0.v_ptr_struct_0_node) < kv_p_n__0__0) || (perm(p_n__0.d_ptr_struct_0_node) < kd_p_n__0__0)))
    assert (p_n__0 != null) ==> (!(perm(lvloc(block_of(p_n__0)).lv) < kl_p_n__0__0))
    assert perm(v_n__0.v_ptr_struct_0_node) > none
    assert v_n__0 != null
    assert (v_n__0 == null) || (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offset_of(v_n__0) <= len(block_of(v_n__0))))
    assert offset_of(v_n__0) < len(block_of(v_n__0))
    assert perm(v_n__0.v_ptr_struct_0_node) >= aw_v0__0
    assert perm(v_n__0.d_ptr_struct_0_node) >= aw_d0__0
    assert v_n__0.d_ptr_struct_0_node
    assert ((v_n__0.v_ptr_struct_0_node == null) || (((v_n__0.v_ptr_struct_0_node == loc(block_of(v_n__0.v_ptr_struct_0_node), offset_of(v_n__0.v_ptr_struct_0_node))) && (0 <= offset_of(v_n__0.v_ptr_struct_0_node))) && (offset_of(v_n__0.v_ptr_struct_0_node) <= len(block_of(v_n__0.v_ptr_struct_0_node))))) && (((v_n__0.v_ptr_struct_0_node != null) && (offset_of(v_n__0.v_ptr_struct_0_node) < len(block_of(v_n__0.v_ptr_struct_0_node)))) ==> ((len(member(v_n__0.v_ptr_struct_0_node, 0)) == 1) && (len(member(v_n__0.v_ptr_struct_0_node, 1)) == 1)))
    assert ((p_n__0 != null) ==> (v_n__0 != p_n__0)) ==> ((aw_v0__0 > none) && (aw_d0__0 > none))
    assert perm(lvloc(block_of(v_n__0)).lv) >= aw_l0__0
    assert ((p_n__0 != null) ==> (lvloc(block_of(v_n__0)) != lvloc(block_of(p_n__0)))) ==> (aw_l0__0 > none)
    assert (v_n__0.v_ptr_struct_0_node != null) ==> (lvloc(block_of(v_n__0.v_ptr_struct_0_node)) != lvloc(block_of(v_n__0)))
    assert perm(P_nodes__1(v_n__0.v_ptr_struct_0_node)) >= write
    assert (v_n__0.v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(v_n__0.v_ptr_struct_0_node)).lv) == write)
    assert ((true && (((0 <= v_i__2) ? 1 : 0) != 0)) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ==> (((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) || ((v_n__0 == v_n__0) && (aw_v0__0 > none)))
    assert ((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) || ((v_n__0 == v_n__0) && (aw_v0__0 > none))
    assert ((true && (((0 <= v_i__2) ? 1 : 0) != 0)) && (((v_i__2 <= v_k__1) ? 1 : 0) != 0)) ==> (perm(P_nodes__1(((v_n__0 == p_n__0) && (kv_p_n__0__0 > none)) ? v_n__0.v_ptr_struct_0_node : (((v_n__0 == v_n__0) && (aw_v0__0 > none)) ? v_n__0.v_ptr_struct_0_node : null))) > none)
    assert forperm t: Ref [t.tok] :: false
    assert perm(P_nodes__1(v_n__0.v_ptr_struct_0_node)) <= write
    assert forperm x: Ref [P_nodes__1(x)] :: x == v_n__0.v_ptr_struct_0_node
```

For the lint-owner (14:54Z, `il-analyst-c/lint.log`, the lint as it stood in b-dev): 84 problems over 23 B2 files, three classes: (a) a predicate name in the unit's shapes over the bare read `v_n.v` and in the leak rows `forperm x [P(x)] :: x == v_n.v`; (b) a getter application and (c) its framing row `perm(P(chain)) > none` in a loop invariant, where B2's guarded chain has TWO arms: `(v_n == p_n && kv_p_n > none) ? v_n.v : ((v_n == v_n && aw_v > none) ? v_n.v : null)` (the automatic place, then the written atom: an ordinary user read of `*n` beside `owns(*n)`).  Under `cerastes_old_value` the read is bare `p_n.v` inside `old(..)`.
