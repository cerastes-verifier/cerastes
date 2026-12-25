# Part F: the emitted form of K2 (il-analyst-l, first real text; 2026-12-25)

Full texts with their maps: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s2/part-f-rows/{b1_count,b2_push_all}.{c,vpr,vpr.map}` (emitted by the current tree's `build/cerastes`; both programs VERIFY: 4 s and 5 s).
Below: every line of the K2 pieces of each, with its line number, and the map rows of those lines (`line id category message [note]`; paths shortened).

Notes for readers:
- One difference from the target texts: in the loop, behind the wand invariant, each ghost's OWN obligations stand as invariant lines (as a user invariant's do) before `invariant w_g<k> == <expr>` (needed for well-definedness, e.g. a divisor).
- `pgw_` functions carry an empty `decreases` line (the emitter's, for every function) and no `// cerastes:result` tag; they stand among the functions, before the getters. `PW_` stands behind the last predicate, without a comment.
- Script `fold acc(P(w_p))` has two map rows on one line: `fold.failed[assertion.false]` (fold) and `fold.failed[insufficient.permission]` (leak).
- At a jump (`break`, `return`), the step is the same text; its rows are at the jump, the clause in the note.
- The `else { if (...) package }` stands only when the clause has a ghost.
- K2 jump steps have no fold on demand and no held rows before them.
- (added 14:40Z) In an obligation conjunct a negated ghost of the guard is written as a disjunct (`!g ==> c` as `g || c`): Silicon refuses a bound variable of a `forperm` wand that does not stand by itself. b1/b2 have no such conjunct.

## b1_count
```
L41   predicate PW_nodes__1(x: Ref) {
L42     acc(P_nodes__1(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))
L43   }
  ...
L45   function pgw_nodes_count__0(x: Ref): Int
L46     requires acc(PW_nodes__1(x), wildcard)
L47     decreases
L48   {
L49     unfolding acc(PW_nodes__1(x), wildcard) in pg_nodes_count__0(x)
L50   }
  ...
L56     decreases P_nodes__1(p_n__0)
  ...
L66     decreases
  ...
L77     decreases
  ...
L83     var w_h_0: Ref
L84     var w_p_0: Ref
L85     var w_c_0: Ref
L86     var w_r_0: Bool
L87     var w_g0_0: Int
L88     var w_n0_0: Int
L89     var w_g1_0: Int
L90     var w_n1_0: Int
  ...
L94     w_h_0 := null
L95     w_p_0 := null
L96     w_c_0 := null
L97     w_r_0 := false
L98     w_g0_0 := 0
L99     w_n0_0 := 0
L100    w_g1_0 := 0
L101    w_n1_0 := 0
  ...
L118    w_h_0 := v_n__2
L119    w_r_0 := true
  ...
L121    w_g0_0 := 2147483647 - v_i__3
L122    w_g1_0 := v_i__3
L123    package (acc(PW_nodes__1(v_n__2), write) && (((pgw_nodes_count__0(v_n__2) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))) ? 1 : 0) != 0)))
L124    while (true)
L125      invariant ((-2147483648) <= v_i__3) && (v_i__3 <= 2147483647)
L126      invariant ((v_n__2 == null) || (((v_n__2 == loc(block_of(v_n__2), offset_of(v_n__2))) && (0 <= offset_of(v_n__2))) && (offset_of(v_n__2) <= len(block_of(v_n__2))))) && (((v_n__2 != null) && (offset_of(v_n__2) < len(block_of(v_n__2)))) ==> ((len(member(v_n__2, 0)) == 1) && (len(member(v_n__2, 1)) == 1)))
L127      invariant acc(P_nodes__1(v_n__2), write) && ((v_n__2 != null) ==> acc(lvloc(block_of(v_n__2)).lv, write))
L128      invariant (((0 <= v_i__3) ? 1 : 0) != 0) ==> (!(((2147483647 - ((v_n__2 == v_n__2) ? pg_nodes_count__0(v_n__2) : 0)) < (-2147483648)) || (2147483647 < (2147483647 - ((v_n__2 == v_n__2) ? pg_nodes_count__0(v_n__2) : 0)))))
L129      invariant ((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= (2147483647 - ((v_n__2 == v_n__2) ? pg_nodes_count__0(v_n__2) : 0))) ? 1 : 0) != 0)) ==> (!(((v_i__3 + ((v_n__2 == v_n__2) ? pg_nodes_count__0(v_n__2) : 0)) < (-2147483648)) || (2147483647 < (v_i__3 + ((v_n__2 == v_n__2) ? pg_nodes_count__0(v_n__2) : 0)))))
L130      invariant ((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= (2147483647 - ((v_n__2 == v_n__2) ? pg_nodes_count__0(v_n__2) : 0))) ? 1 : 0) != 0)) && ((((v_i__3 + ((v_n__2 == v_n__2) ? pg_nodes_count__0(v_n__2) : 0)) == old((p_s__0 == p_s__0) ? pg_stack_count__2(p_s__0) : 0)) ? 1 : 0) != 0)
L131      invariant (acc(PW_nodes__1(v_n__2), write) && (((pgw_nodes_count__0(v_n__2) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))) ? 1 : 0) != 0)))
L132      invariant !(((2147483647 - v_i__3) < (-2147483648)) || (2147483647 < (2147483647 - v_i__3)))
L133      invariant w_g0_0 == (2147483647 - v_i__3)
L134      invariant w_g1_0 == v_i__3
L135      decreases (v_n__2 == v_n__2) ? pg_nodes_count__0(v_n__2) : 0
  ...
L137      w_p_0 := v_n__2
  ...
L140        goto l_brk__1
  ...
L158      w_n0_0 := 2147483647 - v_i__3
L159      w_n1_0 := v_i__3
L160      if (v_n__2 != w_p_0) {
L161        assert (w_p_0 != null) && ((perm(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node) > none) ==> (v_n__2 == loc(member(w_p_0, 0), 0).v_ptr_struct_0_node))
L162        package (acc(PW_nodes__1(v_n__2), write) && (((pgw_nodes_count__0(v_n__2) <= w_n0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__2))) < (-2147483648)) || (2147483647 < (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))))) && (((pgw_nodes_count__0(w_h_0) == (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))) ? 1 : 0) != 0))) {
L163          unfold acc(PW_nodes__1(v_n__2), write)
L164          fold acc(P_nodes__1(w_p_0), write)
L165          fold acc(PW_nodes__1(w_p_0), write)
L166          apply (acc(PW_nodes__1(w_p_0), write) && (((pgw_nodes_count__0(w_p_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0)))) ? 1 : 0) != 0)))
L167        }
L168      } else {
L169        if ((w_n0_0 != w_g0_0) || (w_n1_0 != w_g1_0)) {
L170          package (acc(PW_nodes__1(v_n__2), write) && (((pgw_nodes_count__0(v_n__2) <= w_n0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__2))) < (-2147483648)) || (2147483647 < (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))))) && (((pgw_nodes_count__0(w_h_0) == (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))) ? 1 : 0) != 0))) {
L171            apply (acc(PW_nodes__1(v_n__2), write) && (((pgw_nodes_count__0(v_n__2) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__2)))) ? 1 : 0) != 0)))
L172          }
L173        }
L174      }
L175      w_g0_0 := w_n0_0
L176      w_g1_0 := w_n1_0
  ...
L181      assert forperm a: Ref, b: Ref, e0: Int, e1: Int [(acc(PW_nodes__1(a), write) && (((pgw_nodes_count__0(a) <= e0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(b), write) && ((!(((e1 + old[lhs](pgw_nodes_count__0(a))) < (-2147483648)) || (2147483647 < (e1 + old[lhs](pgw_nodes_count__0(a)))))) && (((pgw_nodes_count__0(b) == (e1 + old[lhs](pgw_nodes_count__0(a)))) ? 1 : 0) != 0)))] :: (((a == v_n__2) && (b == w_h_0)) && (e0 == w_g0_0)) && (e1 == w_g1_0)
L182      assert forperm x: Ref [PW_nodes__1(x)] :: false
  ...
L184    label l_brk__1
L185    w_c_0 := v_n__2
L186    if ((w_r_0 && (perm((acc(PW_nodes__1(w_c_0), write) && (((pgw_nodes_count__0(w_c_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))) ? 1 : 0) != 0)))) > none)) && (perm(P_nodes__1(w_c_0)) >= write)) {
L187      assert (w_c_0 != null) ==> (perm(lvloc(block_of(w_c_0)).lv) == write)
L188      assert ((pg_nodes_count__0(w_c_0) <= w_g0_0) ? 1 : 0) != 0
L189      fold acc(PW_nodes__1(w_c_0), write)
L190      apply (acc(PW_nodes__1(w_c_0), write) && (((pgw_nodes_count__0(w_c_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))) ? 1 : 0) != 0)))
L191      unfold acc(PW_nodes__1(w_h_0), write)
L192    }
  ...
L212    goto l_end
  ...
L214    label l_end
  ...
L218    assert w_r_0 ==> (perm((acc(PW_nodes__1(w_c_0), write) && (((pgw_nodes_count__0(w_c_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))) ? 1 : 0) != 0)))) == none)
L219    assert forperm a: Ref, b: Ref, e0: Int, e1: Int [(acc(PW_nodes__1(a), write) && (((pgw_nodes_count__0(a) <= e0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(b), write) && ((!(((e1 + old[lhs](pgw_nodes_count__0(a))) < (-2147483648)) || (2147483647 < (e1 + old[lhs](pgw_nodes_count__0(a)))))) && (((pgw_nodes_count__0(b) == (e1 + old[lhs](pgw_nodes_count__0(a)))) ? 1 : 0) != 0)))] :: false
L220    assert forperm x: Ref [PW_nodes__1(x)] :: false
  ...
L236    decreases
  ...
L254    decreases
  ...
L271    decreases
```

Map rows of these lines:
```
L46   not.wellformed	internal	b1_count.c	16	19	internal check: well-formedness of the contract of `nodes_count`
L56   termination.failed	termination	b1_count.c	21	3	the measure of `nodes_count` may not decrease at a recursive call, or may not be bounded below by zero
L123  package.failed	invariant-entry	b1_count.c	51	3	the fact of this loop's `CERASTES_KEEPS` may not hold when the loop begins
L125  invariant.not.established	internal	b1_count.c	52	3	internal check: automatic range invariant of `i`
L125  invariant.not.preserved	internal	b1_count.c	52	3	internal check: automatic range invariant of `i`
L126  invariant.not.established	internal	b1_count.c	52	3	internal check: the loop keeps `n` well-formed
L126  invariant.not.preserved	internal	b1_count.c	52	3	internal check: the loop keeps `n` well-formed
L127  invariant.not.established	internal	b1_count.c	49	27	internal check: the unit of `nodes(n)` in this loop invariant
L127  invariant.not.preserved	internal	b1_count.c	49	27	internal check: the unit of `nodes(n)` in this loop invariant
L128  invariant.not.established	overflow	b1_count.c	49	57	signed `int` subtraction may overflow
L128  invariant.not.preserved	overflow	b1_count.c	49	57	signed `int` subtraction may overflow
L129  invariant.not.established	overflow	b1_count.c	49	79	signed `int` addition may overflow
L129  invariant.not.preserved	overflow	b1_count.c	49	79	signed `int` addition may overflow
L130  invariant.not.established	invariant-entry	b1_count.c	49	3	this loop invariant may not hold on entry
L130  invariant.not.preserved	invariant-preserved	b1_count.c	49	3	this loop invariant may not be preserved by an iteration
L131  invariant.not.established	internal	b1_count.c	49	27	internal check: the kept part of this loop's walk
L131  invariant.not.preserved	internal	b1_count.c	49	27	internal check: the kept part of this loop's walk
L132  invariant.not.established	overflow	b1_count.c	51	44	signed `int` subtraction may overflow
L132  invariant.not.preserved	overflow	b1_count.c	51	44	signed `int` subtraction may overflow
L133  invariant.not.established	internal	b1_count.c	51	3	internal check: a ghost of this loop's `CERASTES_KEEPS`
L133  invariant.not.preserved	internal	b1_count.c	51	3	internal check: a ghost of this loop's `CERASTES_KEEPS`
L134  invariant.not.established	internal	b1_count.c	51	3	internal check: a ghost of this loop's `CERASTES_KEEPS`
L134  invariant.not.preserved	internal	b1_count.c	51	3	internal check: a ghost of this loop's `CERASTES_KEEPS`
L135  termination.failed	termination	b1_count.c	50	3	the measure of this loop may not decrease, or may not be bounded below by zero
L161  assert.failed	leak	b1_count.c	56	3	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: a kept walk passes one node an iteration, and that node must still point to the next	b1_count.c:49:this is the loop invariant
L162  package.failed	invariant-preserved	b1_count.c	51	3	the fact of this loop's `CERASTES_KEEPS` may not hold when an iteration ends
L163  unfold.failed	internal	b1_count.c	56	3	internal check: Viper's own unfold of the list the walk has left
L164  fold.failed[assertion.false]	fold	b1_count.c	51	3	an iteration may leave a node behind for which `nodes_count(n->next) < 2147483647` may not hold: the condition of `CERASTES_KEEPS` must imply it
L164  fold.failed[insufficient.permission]	leak	b1_count.c	56	3	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: the node this iteration passed cannot be closed	b1_count.c:49:this is the loop invariant
L165  fold.failed	internal	b1_count.c	56	3	internal check: Viper's own fold of the list from the node the walk passed
L166  apply.failed	invariant-preserved	b1_count.c	51	3	the condition of this loop's `CERASTES_KEEPS` may not hold for the list one node back
L170  package.failed	invariant-preserved	b1_count.c	51	3	the fact of this loop's `CERASTES_KEEPS` may not hold when an iteration ends
L171  apply.failed	invariant-preserved	b1_count.c	51	3	the condition of this loop's `CERASTES_KEEPS` may not hold for the list one node back
L181  assert.failed	leak	b1_count.c	56	3	an iteration of this loop may end while it still holds the part of a list a walk has passed, which the loop does not carry to the next iteration
L182  assert.failed	leak	b1_count.c	56	3	an iteration of this loop may end while it still holds the part of a list a walk has passed, which the loop does not carry to the next iteration
L187  assert.failed	permission	b1_count.c	56	3	cannot put the list back together after the loop at line 52: this function does not hold the whole liveness cell of the allocation the walk stopped at
L188  assert.failed	fold	b1_count.c	56	3	the list this loop keeps (line 52) cannot be given back here: the first condition of its `CERASTES_KEEPS` may not hold	b1_count.c:51:this is the loop's `CERASTES_KEEPS`
L189  fold.failed	internal	b1_count.c	56	3	internal check: Viper's own fold of the list the walk has left
L190  apply.failed	internal	b1_count.c	56	3	internal check: Viper's own apply of the kept part
L191  unfold.failed	internal	b1_count.c	56	3	internal check: Viper's own unfold of the whole list
L218  assert.failed	leak	b1_count.c	56	3	`stack_get_count` may return while it still owns the list `n` that this loop walks, which it has not put back
L219  assert.failed	leak	b1_count.c	59	1	`stack_get_count` may return while it still holds the part of a list a walk has passed, which it has not put back
L220  assert.failed	leak	b1_count.c	59	1	`stack_get_count` may return while it still holds the part of a list a walk has passed, which it has not put back
```

## b2_push_all
```
L41   predicate PW_nodes__1(x: Ref) {
L42     acc(P_nodes__1(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write))
L43   }
  ...
L45   function pgw_nodes_count__0(x: Ref): Int
L46     requires acc(PW_nodes__1(x), wildcard)
L47     decreases
L48   {
L49     unfolding acc(PW_nodes__1(x), wildcard) in pg_nodes_count__0(x)
L50   }
  ...
L56     decreases P_nodes__1(p_n__0)
  ...
L66     decreases
  ...
L77     decreases
  ...
L85     var w_h_0: Ref
L86     var w_p_0: Ref
L87     var w_c_0: Ref
L88     var w_r_0: Bool
L89     var w_g0_0: Int
L90     var w_n0_0: Int
L91     var w_g1_0: Int
L92     var w_n1_0: Int
  ...
L100    w_h_0 := null
L101    w_p_0 := null
L102    w_c_0 := null
L103    w_r_0 := false
L104    w_g0_0 := 0
L105    w_n0_0 := 0
L106    w_g1_0 := 0
L107    w_n1_0 := 0
  ...
L138      w_h_0 := v_n__3
L139      w_r_0 := true
  ...
L141      w_g0_0 := 2147483647 - v_k__4
L142      w_g1_0 := v_k__4
L143      package (acc(PW_nodes__1(v_n__3), write) && (((pgw_nodes_count__0(v_n__3) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))) ? 1 : 0) != 0)))
L144      while (true)
L145        invariant ((-2147483648) <= v_k__4) && (v_k__4 <= 2147483647)
L146        invariant ((v_n__3 == null) || (((v_n__3 == loc(block_of(v_n__3), offset_of(v_n__3))) && (0 <= offset_of(v_n__3))) && (offset_of(v_n__3) <= len(block_of(v_n__3))))) && (((v_n__3 != null) && (offset_of(v_n__3) < len(block_of(v_n__3)))) ==> ((len(member(v_n__3, 0)) == 1) && (len(member(v_n__3, 1)) == 1)))
L147        invariant acc(P_nodes__1(v_n__3), write) && ((v_n__3 != null) ==> acc(lvloc(block_of(v_n__3)).lv, write))
L148        invariant ((((v_n__3 != null) ? 1 : 0) != 0) && (((0 <= v_k__4) ? 1 : 0) != 0)) ==> (!(((2147483647 - ((v_n__3 == v_n__3) ? pg_nodes_count__0(v_n__3) : 0)) < (-2147483648)) || (2147483647 < (2147483647 - ((v_n__3 == v_n__3) ? pg_nodes_count__0(v_n__3) : 0)))))
L149        invariant (((((v_n__3 != null) ? 1 : 0) != 0) && (((0 <= v_k__4) ? 1 : 0) != 0)) && (((v_k__4 <= (2147483647 - ((v_n__3 == v_n__3) ? pg_nodes_count__0(v_n__3) : 0))) ? 1 : 0) != 0)) ==> (!(((v_k__4 + ((v_n__3 == v_n__3) ? pg_nodes_count__0(v_n__3) : 0)) < (-2147483648)) || (2147483647 < (v_k__4 + ((v_n__3 == v_n__3) ? pg_nodes_count__0(v_n__3) : 0)))))
L150        invariant (((((v_n__3 != null) ? 1 : 0) != 0) && (((0 <= v_k__4) ? 1 : 0) != 0)) && (((v_k__4 <= (2147483647 - ((v_n__3 == v_n__3) ? pg_nodes_count__0(v_n__3) : 0))) ? 1 : 0) != 0)) && ((((v_k__4 + ((v_n__3 == v_n__3) ? pg_nodes_count__0(v_n__3) : 0)) == old(((p_other__1 == p_s__0) || (p_other__1 == p_other__1)) ? pg_stack_count__2(p_other__1) : 0)) ? 1 : 0) != 0)
L151        invariant (acc(PW_nodes__1(v_n__3), write) && (((pgw_nodes_count__0(v_n__3) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))) ? 1 : 0) != 0)))
L152        invariant !(((2147483647 - v_k__4) < (-2147483648)) || (2147483647 < (2147483647 - v_k__4)))
L153        invariant w_g0_0 == (2147483647 - v_k__4)
L154        invariant w_g1_0 == v_k__4
L155        decreases (v_n__3 == v_n__3) ? pg_nodes_count__0(v_n__3) : 0
  ...
L157        w_p_0 := v_n__3
  ...
L171          w_n0_0 := 2147483647 - v_k__4
L172          w_n1_0 := v_k__4
L173          if (v_n__3 != w_p_0) {
L174            assert (w_p_0 != null) && ((perm(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node) > none) ==> (v_n__3 == loc(member(w_p_0, 0), 0).v_ptr_struct_0_node))
L175            package (acc(PW_nodes__1(v_n__3), write) && (((pgw_nodes_count__0(v_n__3) <= w_n0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3))) < (-2147483648)) || (2147483647 < (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))))) && (((pgw_nodes_count__0(w_h_0) == (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))) ? 1 : 0) != 0))) {
L176              unfold acc(PW_nodes__1(v_n__3), write)
L177              fold acc(P_nodes__1(w_p_0), write)
L178              fold acc(PW_nodes__1(w_p_0), write)
L179              apply (acc(PW_nodes__1(w_p_0), write) && (((pgw_nodes_count__0(w_p_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0)))) ? 1 : 0) != 0)))
L180            }
L181          } else {
L182            if ((w_n0_0 != w_g0_0) || (w_n1_0 != w_g1_0)) {
L183              package (acc(PW_nodes__1(v_n__3), write) && (((pgw_nodes_count__0(v_n__3) <= w_n0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3))) < (-2147483648)) || (2147483647 < (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))))) && (((pgw_nodes_count__0(w_h_0) == (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))) ? 1 : 0) != 0))) {
L184                apply (acc(PW_nodes__1(v_n__3), write) && (((pgw_nodes_count__0(v_n__3) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))) ? 1 : 0) != 0)))
L185              }
L186            }
L187          }
L188          w_g0_0 := w_n0_0
L189          w_g1_0 := w_n1_0
L190          w_c_0 := v_n__3
L191          goto l_brk__1
  ...
L203        w_n0_0 := 2147483647 - v_k__4
L204        w_n1_0 := v_k__4
L205        if (v_n__3 != w_p_0) {
L206          assert (w_p_0 != null) && ((perm(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node) > none) ==> (v_n__3 == loc(member(w_p_0, 0), 0).v_ptr_struct_0_node))
L207          package (acc(PW_nodes__1(v_n__3), write) && (((pgw_nodes_count__0(v_n__3) <= w_n0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3))) < (-2147483648)) || (2147483647 < (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))))) && (((pgw_nodes_count__0(w_h_0) == (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))) ? 1 : 0) != 0))) {
L208            unfold acc(PW_nodes__1(v_n__3), write)
L209            fold acc(P_nodes__1(w_p_0), write)
L210            fold acc(PW_nodes__1(w_p_0), write)
L211            apply (acc(PW_nodes__1(w_p_0), write) && (((pgw_nodes_count__0(w_p_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_p_0)))) ? 1 : 0) != 0)))
L212          }
L213        } else {
L214          if ((w_n0_0 != w_g0_0) || (w_n1_0 != w_g1_0)) {
L215            package (acc(PW_nodes__1(v_n__3), write) && (((pgw_nodes_count__0(v_n__3) <= w_n0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3))) < (-2147483648)) || (2147483647 < (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))))) && (((pgw_nodes_count__0(w_h_0) == (w_n1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))) ? 1 : 0) != 0))) {
L216              apply (acc(PW_nodes__1(v_n__3), write) && (((pgw_nodes_count__0(v_n__3) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(v_n__3)))) ? 1 : 0) != 0)))
L217            }
L218          }
L219        }
L220        w_g0_0 := w_n0_0
L221        w_g1_0 := w_n1_0
  ...
L226        assert forperm a: Ref, b: Ref, e0: Int, e1: Int [(acc(PW_nodes__1(a), write) && (((pgw_nodes_count__0(a) <= e0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(b), write) && ((!(((e1 + old[lhs](pgw_nodes_count__0(a))) < (-2147483648)) || (2147483647 < (e1 + old[lhs](pgw_nodes_count__0(a)))))) && (((pgw_nodes_count__0(b) == (e1 + old[lhs](pgw_nodes_count__0(a)))) ? 1 : 0) != 0)))] :: (((a == v_n__3) && (b == w_h_0)) && (e0 == w_g0_0)) && (e1 == w_g1_0)
L227        assert forperm x: Ref [PW_nodes__1(x)] :: false
  ...
L229      label l_brk__1
L230      w_c_0 := v_n__3
  ...
L256      if ((w_r_0 && (perm((acc(PW_nodes__1(w_c_0), write) && (((pgw_nodes_count__0(w_c_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))) ? 1 : 0) != 0)))) > none)) && (perm(P_nodes__1(w_c_0)) >= write)) {
L257        assert (w_c_0 != null) ==> (perm(lvloc(block_of(w_c_0)).lv) == write)
L258        assert ((pg_nodes_count__0(w_c_0) <= w_g0_0) ? 1 : 0) != 0
L259        fold acc(PW_nodes__1(w_c_0), write)
L260        apply (acc(PW_nodes__1(w_c_0), write) && (((pgw_nodes_count__0(w_c_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))) ? 1 : 0) != 0)))
L261        unfold acc(PW_nodes__1(w_h_0), write)
L262      }
  ...
L290    label l_end
  ...
L294    assert w_r_0 ==> (perm((acc(PW_nodes__1(w_c_0), write) && (((pgw_nodes_count__0(w_c_0) <= w_g0_0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(w_h_0), write) && ((!(((w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0))) < (-2147483648)) || (2147483647 < (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))))) && (((pgw_nodes_count__0(w_h_0) == (w_g1_0 + old[lhs](pgw_nodes_count__0(w_c_0)))) ? 1 : 0) != 0)))) == none)
L295    assert forperm a: Ref, b: Ref, e0: Int, e1: Int [(acc(PW_nodes__1(a), write) && (((pgw_nodes_count__0(a) <= e0) ? 1 : 0) != 0)) --* (acc(PW_nodes__1(b), write) && ((!(((e1 + old[lhs](pgw_nodes_count__0(a))) < (-2147483648)) || (2147483647 < (e1 + old[lhs](pgw_nodes_count__0(a)))))) && (((pgw_nodes_count__0(b) == (e1 + old[lhs](pgw_nodes_count__0(a)))) ? 1 : 0) != 0)))] :: false
L296    assert forperm x: Ref [PW_nodes__1(x)] :: false
  ...
L304    decreases _
  ...
L319    decreases
  ...
L337    decreases
  ...
L355    decreases
  ...
L369    decreases
```

Map rows of these lines:
```
L46   not.wellformed	internal	b2_push_all.c	16	19	internal check: well-formedness of the contract of `nodes_count`
L56   termination.failed	termination	b2_push_all.c	21	3	the measure of `nodes_count` may not decrease at a recursive call, or may not be bounded below by zero
L143  package.failed	invariant-entry	b2_push_all.c	54	5	the fact of this loop's `CERASTES_KEEPS` may not hold when the loop begins
L145  invariant.not.established	internal	b2_push_all.c	55	5	internal check: automatic range invariant of `k`
L145  invariant.not.preserved	internal	b2_push_all.c	55	5	internal check: automatic range invariant of `k`
L146  invariant.not.established	internal	b2_push_all.c	55	5	internal check: the loop keeps `n` well-formed
L146  invariant.not.preserved	internal	b2_push_all.c	55	5	internal check: the loop keeps `n` well-formed
L147  invariant.not.established	internal	b2_push_all.c	52	29	internal check: the unit of `nodes(n)` in this loop invariant
L147  invariant.not.preserved	internal	b2_push_all.c	52	29	internal check: the unit of `nodes(n)` in this loop invariant
L148  invariant.not.established	overflow	b2_push_all.c	52	72	signed `int` subtraction may overflow
L148  invariant.not.preserved	overflow	b2_push_all.c	52	72	signed `int` subtraction may overflow
L149  invariant.not.established	overflow	b2_push_all.c	52	94	signed `int` addition may overflow
L149  invariant.not.preserved	overflow	b2_push_all.c	52	94	signed `int` addition may overflow
L150  invariant.not.established	invariant-entry	b2_push_all.c	52	5	this loop invariant may not hold on entry
L150  invariant.not.preserved	invariant-preserved	b2_push_all.c	52	5	this loop invariant may not be preserved by an iteration
L151  invariant.not.established	internal	b2_push_all.c	52	29	internal check: the kept part of this loop's walk
L151  invariant.not.preserved	internal	b2_push_all.c	52	29	internal check: the kept part of this loop's walk
L152  invariant.not.established	overflow	b2_push_all.c	54	46	signed `int` subtraction may overflow
L152  invariant.not.preserved	overflow	b2_push_all.c	54	46	signed `int` subtraction may overflow
L153  invariant.not.established	internal	b2_push_all.c	54	5	internal check: a ghost of this loop's `CERASTES_KEEPS`
L153  invariant.not.preserved	internal	b2_push_all.c	54	5	internal check: a ghost of this loop's `CERASTES_KEEPS`
L154  invariant.not.established	internal	b2_push_all.c	54	5	internal check: a ghost of this loop's `CERASTES_KEEPS`
L154  invariant.not.preserved	internal	b2_push_all.c	54	5	internal check: a ghost of this loop's `CERASTES_KEEPS`
L155  termination.failed	termination	b2_push_all.c	53	5	the measure of this loop may not decrease, or may not be bounded below by zero
L174  assert.failed	leak	b2_push_all.c	60	9	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: a kept walk passes one node an iteration, and that node must still point to the next	b2_push_all.c:52:this is the loop invariant
L175  package.failed	invariant-preserved	b2_push_all.c	60	9	the fact of this loop's `CERASTES_KEEPS` may not hold when an iteration ends	b2_push_all.c:54:this is the loop's `CERASTES_KEEPS`
L176  unfold.failed	internal	b2_push_all.c	60	9	internal check: Viper's own unfold of the list the walk has left
L177  fold.failed[assertion.false]	fold	b2_push_all.c	60	9	an iteration may leave a node behind for which `nodes_count(n->next) < 2147483647` may not hold: the condition of `CERASTES_KEEPS` must imply it	b2_push_all.c:54:this is the loop's `CERASTES_KEEPS`
L177  fold.failed[insufficient.permission]	leak	b2_push_all.c	60	9	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: the node this iteration passed cannot be closed	b2_push_all.c:52:this is the loop invariant
L178  fold.failed	internal	b2_push_all.c	60	9	internal check: Viper's own fold of the list from the node the walk passed
L179  apply.failed	invariant-preserved	b2_push_all.c	60	9	the condition of this loop's `CERASTES_KEEPS` may not hold for the list one node back	b2_push_all.c:54:this is the loop's `CERASTES_KEEPS`
L183  package.failed	invariant-preserved	b2_push_all.c	60	9	the fact of this loop's `CERASTES_KEEPS` may not hold when an iteration ends	b2_push_all.c:54:this is the loop's `CERASTES_KEEPS`
L184  apply.failed	invariant-preserved	b2_push_all.c	60	9	the condition of this loop's `CERASTES_KEEPS` may not hold for the list one node back	b2_push_all.c:54:this is the loop's `CERASTES_KEEPS`
L206  assert.failed	leak	b2_push_all.c	64	5	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: a kept walk passes one node an iteration, and that node must still point to the next	b2_push_all.c:52:this is the loop invariant
L207  package.failed	invariant-preserved	b2_push_all.c	54	5	the fact of this loop's `CERASTES_KEEPS` may not hold when an iteration ends
L208  unfold.failed	internal	b2_push_all.c	64	5	internal check: Viper's own unfold of the list the walk has left
L209  fold.failed[assertion.false]	fold	b2_push_all.c	54	5	an iteration may leave a node behind for which `nodes_count(n->next) < 2147483647` may not hold: the condition of `CERASTES_KEEPS` must imply it
L209  fold.failed[insufficient.permission]	leak	b2_push_all.c	64	5	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: the node this iteration passed cannot be closed	b2_push_all.c:52:this is the loop invariant
L210  fold.failed	internal	b2_push_all.c	64	5	internal check: Viper's own fold of the list from the node the walk passed
L211  apply.failed	invariant-preserved	b2_push_all.c	54	5	the condition of this loop's `CERASTES_KEEPS` may not hold for the list one node back
L215  package.failed	invariant-preserved	b2_push_all.c	54	5	the fact of this loop's `CERASTES_KEEPS` may not hold when an iteration ends
L216  apply.failed	invariant-preserved	b2_push_all.c	54	5	the condition of this loop's `CERASTES_KEEPS` may not hold for the list one node back
L226  assert.failed	leak	b2_push_all.c	64	5	an iteration of this loop may end while it still holds the part of a list a walk has passed, which the loop does not carry to the next iteration
L227  assert.failed	leak	b2_push_all.c	64	5	an iteration of this loop may end while it still holds the part of a list a walk has passed, which the loop does not carry to the next iteration
L257  assert.failed	permission	b2_push_all.c	66	28	cannot put the list back together after the loop at line 55: this function does not hold the whole liveness cell of the allocation the walk stopped at
L258  assert.failed	fold	b2_push_all.c	66	28	the list this loop keeps (line 55) cannot be given back here: the first condition of its `CERASTES_KEEPS` may not hold	b2_push_all.c:54:this is the loop's `CERASTES_KEEPS`
L259  fold.failed	internal	b2_push_all.c	66	28	internal check: Viper's own fold of the list the walk has left
L260  apply.failed	internal	b2_push_all.c	66	28	internal check: Viper's own apply of the kept part
L261  unfold.failed	internal	b2_push_all.c	66	28	internal check: Viper's own unfold of the whole list
L294  assert.failed	leak	b2_push_all.c	64	5	`stack_push_all` may return while it still owns the list `n` that this loop walks, which it has not put back
L295  assert.failed	leak	b2_push_all.c	72	1	`stack_push_all` may return while it still holds the part of a list a walk has passed, which it has not put back
L296  assert.failed	leak	b2_push_all.c	72	1	`stack_push_all` may return while it still holds the part of a list a walk has passed, which it has not put back
```
