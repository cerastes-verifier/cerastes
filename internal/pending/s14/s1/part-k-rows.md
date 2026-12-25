# Part K: the emitted form (il-analyst-l-b), from the side tree `il-analyst-l-b-wt` (iface, Part C's vir patch, placement, my lower.cpp)

`W(a, b)` = `acc(PW_p(a), write) --* acc(PW_p(b), write)`. Ghosts `w_h_N`, `w_p_N`, `w_c_N` (N = `KeptWalk::number`), declared after the older snapshot locals, reset to `null` as the
last statements before the body (method start) and at the top of the body of every loop around the walk (right after the walk loop's own `w_p_N := v`, which comes first).

| Piece | Shape |
|---|---|
| wrapper | `predicate PW_p(x: Ref) { acc(PL_p(x), write) && ((x != null) ==> acc(lvloc(block_of(x)).lv, write)) }`, no comment line, after all `PL_`/`P_` predicates |
| entry | after the loop-entry rows, before `array_label`: `w_h_N := v`, `package W(v, w_h_N)` (no braces) |
| invariant | `invariant W(v, w_h_N)`, the last invariant before `decreases` |
| step | `if (v != w_p_N) { <root block rows of fold P(w_p_N)> ; assert (w_p_N != null) && (v == <link(w_p_N)>)` (two links: `((v == a) \|\| (v == b))`) `; <item 17 nested blocks over every link of w_p_N> ; <held rows per link, sibling rows, payload rows> ; assert (w_p_N != null) ==> (perm(<lv of w_p_N's block>) == write) ; package W(v, w_h_N) { unfold acc(PW(v), write); fold acc(PL(w_p_N), write)
| jump-step (`break`, `return`, a landing) | fold on demand over `v` (`if (perm(PL(v)) < write) {...}`), the held and liveness rows of the instance (as at the back edge), the step, `w_c_N := v` |
| exit | `w_c_N := v` after `label l_brk__k` and its splits |
| give-back | `if (perm(W(w_c_N, w_h_N)) > none) { <fold on demand over w_c_N> ; assert perm(PL(w_c_N)) >= write ; assert (w_c_N != null) ==> (perm(lv) == write) ; fold acc(PW(w_c_N), write) ; apply W(w_c_N, w_h_N) ; unfold acc(PW(w_h_N), write) }` |
| back edge of the walk | token row, list rows, `forperm a, b [W] :: (a == v) && (b == w_h_N)`, `forperm x: Ref [PW_p(x)] :: false` |
| back edge of a loop around walks | K1 row (for walks whose innermost enclosing loop it is) before the list `forperm`; per predicate of {own walk} and enclosed walks: the wand row (own cursor form for the own predicate, `:: false` else); then the wrapper rows |
| function end | K1 rows (walks in no loop) before the list `forperm`; then per predicate `forperm a, b [W] :: false`, then per predicate `forperm x [PW_p(x)] :: false` |
| K1 row | `assert ((w_h_N != null) && (w_h_N != e1) && ...) ==> (perm(PL_p(w_h_N)) < write)` (`e_i` = the pointers the list row beside it exempts, as `and` of `!=`) |

Map: every row of the step is `leak` at the walk's closing brace (a jump: at the jump), rows of the give-back are `permission` at the give-back statement, the link row is `leak`; the wrapper's and script's own lines
(`package.failed`, `apply.failed`, `fold.failed`, `unfold.failed`) and the wand invariant line (`invariant.not.established`/`.preserved`) are `internal`. `kept` lines carry a note at the invariant ("this is the loop invariant") on the step rows.
Below: actual text with runs of fold rows collapsed (`<N rows, categories ...>`; their text is the fold on demand's, over the pointer named).


## list walk with `break` (planning a4_break.c)

`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/il-analyst-l-b/spike/a4_break.vpr`

```
  L46  decreases
  L51  var w_h_0: Ref
  L52  var w_p_0: Ref
  L53  var w_c_0: Ref
  L57  w_h_0 := null
  L58  w_p_0 := null
  L59  w_c_0 := null
  L61  if (perm(PL_node__0(v_n__0)) < write) {
    L62-72  <11 rows, categories internal,permission,uninitialized>
    L73  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node == null)) {
      L74  fold acc(PL_node__0(null), write)
    L75  }
    L76  if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
      L77-87  <11 rows, categories internal,permission,uninitialized>
      L88  if (((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_n__0, 0 ...
        L89  fold acc(PL_node__0(null), write)
      L90  }
      L91-92  <2 rows, categories permission>
      L93  fold acc(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node), write)
    L94  }
    L95-96  <2 rows, categories permission>
    L97  fold acc(PL_node__0(v_n__0), write)
  L98  }
  L99  assert perm(PL_node__0(v_n__0)) >= write
  L100-100  <1 rows, categories permission>
  L101  w_h_0 := v_n__0
  L102  package acc(PW_node__0(v_n__0), write) --* acc(PW_node__0(w_h_0), write)
  L103  while (true)
    L104  invariant ((v_n__0 == null) || (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offset_of(v_n__0) <= len(block_of(v_n__0))))) && (((v_n__0 != null) && (offset_of ...
    L105  invariant acc(PL_node__0(v_n__0), write) && ((v_n__0 != null) ==> acc(lvloc(block_of(v_n__0)).lv, write))
    L106  invariant acc(PW_node__0(v_n__0), write) --* acc(PW_node__0(w_h_0), write)
    L107  decreases PL_node__0(v_n__0)
    L109  w_p_0 := v_n__0
    L110-110  <1 rows, categories lifetime>
    L111  if (!(((v_n__0 != null) ? 1 : 0) != 0)) {
      L112  goto l_brk__1
    L113  }
    L114  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_n__0)) >= write)) {
      L115  unfold acc(PL_node__0(v_n__0), write)
    L116  }
    L117  assert v_n__0 != null
    L118  assert perm(loc(member(v_n__0, 1), 0).v_int) > none
    L119  assert loc(member(v_n__0, 1), 0).d_int
    L120  if (((loc(member(v_n__0, 1), 0).v_int == v_key__1) ? 1 : 0) != 0) {
      L122  if (perm(PL_node__0(v_n__0)) < write) {
        L123-133  <11 rows, categories internal,permission,uninitialized>
        L134  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node == null)) {
          L135  fold acc(PL_node__0(null), write)
        L136  }
        L137  if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
          L138-148  <11 rows, categories internal,permission,uninitialized>
          L149  if (((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_n__0, 0 ...
            L150  fold acc(PL_node__0(null), write)
          L151  }
          L152-153  <2 rows, categories permission>
          L154  fold acc(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node), write)
        L155  }
        L156-157  <2 rows, categories permission>
        L158  fold acc(PL_node__0(v_n__0), write)
      L159  }
      L160  assert perm(PL_node__0(v_n__0)) >= write
      L161-161  <1 rows, categories permission>
      L162  if (v_n__0 != w_p_0) {
        L163-173  <11 rows, categories leak>
        L174  assert (w_p_0 != null) && (v_n__0 == loc(member(w_p_0, 0), 0).v_ptr_struct_0_node)
        L175  if (((((w_p_0 != null) && (perm(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_p_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
          L176-186  <11 rows, categories leak>
          L187  if (((loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_p_0, 0),  ...
            L188  fold acc(PL_node__0(null), write)
          L189  }
          L190-191  <2 rows, categories leak>
          L192  fold acc(PL_node__0(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node), write)
        L193  }
        L194-196  <3 rows, categories leak>
        L197  package acc(PW_node__0(v_n__0), write) --* acc(PW_node__0(w_h_0), write) {
          L198  unfold acc(PW_node__0(v_n__0), write)
          L199  fold acc(PL_node__0(w_p_0), write)
          L200  fold acc(PW_node__0(w_p_0), write)
          L201  apply acc(PW_node__0(w_p_0), write) --* acc(PW_node__0(w_h_0), write)
        L202  }
      L203  }
      L204  w_c_0 := v_n__0
      L205  goto l_brk__1
    L206  }
    L207  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_n__0)) >= write)) {
      L208  unfold acc(PL_node__0(v_n__0), write)
    L209  }
    L210  assert v_n__0 != null
    L211  assert perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none
    L212  assert loc(member(v_n__0, 0), 0).d_ptr_struct_0_node
    L214-214  <1 rows, categories lifetime>
    L216  if (perm(PL_node__0(v_n__0)) < write) {
      L217-227  <11 rows, categories internal,permission,uninitialized>
      L228  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node == null)) {
        L229  fold acc(PL_node__0(null), write)
      L230  }
      L231  if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
        L232-242  <11 rows, categories internal,permission,uninitialized>
        L243  if (((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_n__0, 0 ...
          L244  fold acc(PL_node__0(null), write)
        L245  }
        L246-247  <2 rows, categories permission>
        L248  fold acc(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node), write)
      L249  }
      L250-251  <2 rows, categories permission>
      L252  fold acc(PL_node__0(v_n__0), write)
    L253  }
    L254  assert perm(PL_node__0(v_n__0)) >= write
    L255-255  <1 rows, categories permission>
    L256  if (v_n__0 != w_p_0) {
      L257-267  <11 rows, categories leak>
      L268  assert (w_p_0 != null) && (v_n__0 == loc(member(w_p_0, 0), 0).v_ptr_struct_0_node)
      L269  if (((((w_p_0 != null) && (perm(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_p_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
        L270-280  <11 rows, categories leak>
        L281  if (((loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_p_0, 0),  ...
          L282  fold acc(PL_node__0(null), write)
        L283  }
        L284-285  <2 rows, categories leak>
        L286  fold acc(PL_node__0(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node), write)
      L287  }
      L288-290  <3 rows, categories leak>
      L291  package acc(PW_node__0(v_n__0), write) --* acc(PW_node__0(w_h_0), write) {
        L292  unfold acc(PW_node__0(v_n__0), write)
        L293  fold acc(PL_node__0(w_p_0), write)
        L294  fold acc(PW_node__0(w_p_0), write)
        L295  apply acc(PW_node__0(w_p_0), write) --* acc(PW_node__0(w_h_0), write)
      L296  }
    L297  }
    L298  assert forperm t: Ref [t.tok] :: false
    L299  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == v_n__0)
    L300  assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: (a == v_n__0) && (b == w_h_0)
    L301  assert forperm x: Ref [PW_node__0(x)] :: false
  L302  }
  L303  label l_brk__1
  L304  w_c_0 := v_n__0
  L305  if (perm(acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)) > none) {
    L306  if (perm(PL_node__0(w_c_0)) < write) {
      L307-317  <11 rows, categories permission>
      L318  if (((w_c_0 != null) && (perm(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(w_c_0, 0), 0).v_ptr_struct_0_node == null)) {
        L319  fold acc(PL_node__0(null), write)
      L320  }
      L321  if (((((w_c_0 != null) && (perm(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_c_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_c_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
        L322-332  <11 rows, categories permission>
        L333  if (((loc(member(w_c_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_c_0, 0),  ...
          L334  fold acc(PL_node__0(null), write)
        L335  }
        L336-337  <2 rows, categories permission>
        L338  fold acc(PL_node__0(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node), write)
      L339  }
      L340-341  <2 rows, categories permission>
      L342  fold acc(PL_node__0(w_c_0), write)
    L343  }
    L344  assert perm(PL_node__0(w_c_0)) >= write
    L345-345  <1 rows, categories permission>
    L346  fold acc(PW_node__0(w_c_0), write)
    L347  apply acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)
    L348  unfold acc(PW_node__0(w_h_0), write)
  L349  }
  L351  if (perm(PL_node__0(p_n__0)) < write) {
    L352-362  <11 rows, categories internal,permission,uninitialized>
    L363  if (((p_n__0 != null) && (perm(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(p_n__0, 0), 0).v_ptr_struct_0_node == null)) {
      L364  fold acc(PL_node__0(null), write)
    L365  }
    L366  if (((((p_n__0 != null) && (perm(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(p_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(p_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
      L367-377  <11 rows, categories internal,permission,uninitialized>
      L378  if (((loc(member(p_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(p_n__0, 0 ...
        L379  fold acc(PL_node__0(null), write)
      L380  }
      L381-382  <2 rows, categories permission>
      L383  fold acc(PL_node__0(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node), write)
    L384  }
    L385-386  <2 rows, categories permission>
    L387  fold acc(PL_node__0(p_n__0), write)
  L388  }
  L389  assert perm(PL_node__0(p_n__0)) >= write
  L390-390  <1 rows, categories permission>
  L391  goto l_end
  L392  assert false
  L393  label l_end
  L394  assert forperm t: Ref [t.tok] :: false
  L395  assert ((w_h_0 != null) && (w_h_0 != p_n__0)) ==> (perm(PL_node__0(w_h_0)) < write)
  L396  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == p_n__0)
  L397  assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: false
  L398  assert forperm x: Ref [PW_node__0(x)] :: false
```

Map entries of the new lines (vpr line, id, category, source line, message):
```
L102	package.failed	internal	18	internal check: the kept part of this loop's walk
L106	invariant.not.established	internal	18	internal check: the kept part of this loop's walk
L106	invariant.not.preserved	internal	18	internal check: the kept part of this loop's walk
L174	assert.failed	leak	22	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: a kept walk passes one node an iteration, and that node must still point to the next
L192	fold.failed	internal	22	internal check: Viper's own fold of the list `n->next` owns
L198	unfold.failed	internal	22	internal check: Viper's own unfold of the list the walk has left
L199	fold.failed	internal	22	internal check: Viper's own fold of the node the walk passed
L200	fold.failed	internal	22	internal check: Viper's own fold of the list from the node the walk passed
L201	apply.failed	internal	22	internal check: Viper's own apply of the kept part
L300	assert.failed	leak	25	an iteration of this loop may end while it still holds the part of a list a walk has passed, which the loop does not carry to the next iteration
L342	fold.failed	internal	25	internal check: Viper's own fold of the list `n` owns
L344	assert.failed	permission	25	cannot put the list back together after the loop at line 19: this function does not hold the list `n` owns
L346	fold.failed	internal	25	internal check: Viper's own fold of the list the walk has left
L348	unfold.failed	internal	25	internal check: Viper's own unfold of the whole list
L395	assert.failed	leak	25	`nodes_has` may return while it still owns the list `n` that this loop walks, which its `ensures` does not hand back
L397	assert.failed	leak	27	`nodes_has` may return while it still holds the part of a list a walk has passed, which it has not put back
```

## `return` from an inner ordinary loop (own_walk_return_inner_loop.c): the landing

`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/il-analyst-l-b/k/own_walk_return_inner_loop.vpr`

```
  L46  decreases
  L52  var w_h_0: Ref
  L53  var w_p_0: Ref
  L54  var w_c_0: Ref
  L58  w_h_0 := null
  L59  w_p_0 := null
  L60  w_c_0 := null
  L61  if (perm(PL_node__0(v_n__0)) < write) {
    L62-72  <11 rows, categories internal,permission,uninitialized>
    L73  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node == null)) {
      L74  fold acc(PL_node__0(null), write)
    L75  }
    L76  if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
      L77-87  <11 rows, categories internal,permission,uninitialized>
      L88  if (((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_n__0, 0 ...
        L89  fold acc(PL_node__0(null), write)
      L90  }
      L91-92  <2 rows, categories permission>
      L93  fold acc(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node), write)
    L94  }
    L95-96  <2 rows, categories permission>
    L97  fold acc(PL_node__0(v_n__0), write)
  L98  }
  L99  assert perm(PL_node__0(v_n__0)) >= write
  L100-100  <1 rows, categories permission>
  L101  w_h_0 := v_n__0
  L102  package acc(PW_node__0(v_n__0), write) --* acc(PW_node__0(w_h_0), write)
  L103  while (true)
    L104  invariant ((v_n__0 == null) || (((v_n__0 == loc(block_of(v_n__0), offset_of(v_n__0))) && (0 <= offset_of(v_n__0))) && (offset_of(v_n__0) <= len(block_of(v_n__0))))) && (((v_n__0 != null) && (offset_of ...
    L105  invariant acc(PL_node__0(v_n__0), write) && ((v_n__0 != null) ==> acc(lvloc(block_of(v_n__0)).lv, write))
    L106  invariant acc(PW_node__0(v_n__0), write) --* acc(PW_node__0(w_h_0), write)
    L107  decreases PL_node__0(v_n__0)
    L109  w_p_0 := v_n__0
    L110-110  <1 rows, categories lifetime>
    L111  if (!(((v_n__0 != null) ? 1 : 0) != 0)) {
      L112  goto l_brk__1
    L113  }
    L114  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_n__0)) >= write)) {
      L115  unfold acc(PL_node__0(v_n__0), write)
    L116  }
    L117  assert v_n__0 != null
    L118  assert perm(loc(member(v_n__0, 1), 0).v_int) > none
    L119  assert loc(member(v_n__0, 1), 0).d_int
      L123  invariant ((-2147483648) <= v_i__3) && (v_i__3 <= 2147483647)
      L124  invariant (((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0
      L125  invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_k__1) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (!(((v_k__1 - v_i__3) < (-2147483648)) || (2147483647 < (v_k__1 - v_i__3))))
      L126  decreases v_k__1 - v_i__3
      L128  if (((v_v__2 == v_i__3) ? 1 : 0) != 0) {
        L130  goto l_ret__1
      L131  }
      L132  assert !(((v_i__3 + 1) < (-2147483648)) || (2147483647 < (v_i__3 + 1)))
    L134  }
    L135  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_n__0)) >= write)) {
      L136  unfold acc(PL_node__0(v_n__0), write)
    L137  }
    L138  assert v_n__0 != null
    L139  assert perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none
    L140  assert loc(member(v_n__0, 0), 0).d_ptr_struct_0_node
    L142-142  <1 rows, categories lifetime>
    L144  if (perm(PL_node__0(v_n__0)) < write) {
      L145-155  <11 rows, categories internal,permission,uninitialized>
      L156  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node == null)) {
        L157  fold acc(PL_node__0(null), write)
      L158  }
      L159  if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
        L160-170  <11 rows, categories internal,permission,uninitialized>
        L171  if (((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_n__0, 0 ...
          L172  fold acc(PL_node__0(null), write)
        L173  }
        L174-175  <2 rows, categories permission>
        L176  fold acc(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node), write)
      L177  }
      L178-179  <2 rows, categories permission>
      L180  fold acc(PL_node__0(v_n__0), write)
    L181  }
    L182  assert perm(PL_node__0(v_n__0)) >= write
    L183-183  <1 rows, categories permission>
    L184  if (v_n__0 != w_p_0) {
      L185-195  <11 rows, categories leak>
      L196  assert (w_p_0 != null) && (v_n__0 == loc(member(w_p_0, 0), 0).v_ptr_struct_0_node)
      L197  if (((((w_p_0 != null) && (perm(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_p_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
        L198-208  <11 rows, categories leak>
        L209  if (((loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_p_0, 0),  ...
          L210  fold acc(PL_node__0(null), write)
        L211  }
        L212-213  <2 rows, categories leak>
        L214  fold acc(PL_node__0(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node), write)
      L215  }
      L216-218  <3 rows, categories leak>
      L219  package acc(PW_node__0(v_n__0), write) --* acc(PW_node__0(w_h_0), write) {
        L220  unfold acc(PW_node__0(v_n__0), write)
        L221  fold acc(PL_node__0(w_p_0), write)
        L222  fold acc(PW_node__0(w_p_0), write)
        L223  apply acc(PW_node__0(w_p_0), write) --* acc(PW_node__0(w_h_0), write)
      L224  }
    L225  }
    L226  assert forperm t: Ref [t.tok] :: false
    L227  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == v_n__0)
    L228  assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: (a == v_n__0) && (b == w_h_0)
    L229  assert forperm x: Ref [PW_node__0(x)] :: false
  L230  }
  L231  label l_brk__1
  L232  w_c_0 := v_n__0
  L233  if (perm(acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)) > none) {
    L234  if (perm(PL_node__0(w_c_0)) < write) {
      L235-245  <11 rows, categories permission>
      L246  if (((w_c_0 != null) && (perm(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(w_c_0, 0), 0).v_ptr_struct_0_node == null)) {
        L247  fold acc(PL_node__0(null), write)
      L248  }
      L249  if (((((w_c_0 != null) && (perm(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_c_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_c_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
        L250-260  <11 rows, categories permission>
        L261  if (((loc(member(w_c_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_c_0, 0),  ...
          L262  fold acc(PL_node__0(null), write)
        L263  }
        L264-265  <2 rows, categories permission>
        L266  fold acc(PL_node__0(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node), write)
      L267  }
      L268-269  <2 rows, categories permission>
      L270  fold acc(PL_node__0(w_c_0), write)
    L271  }
    L272  assert perm(PL_node__0(w_c_0)) >= write
    L273-273  <1 rows, categories permission>
    L274  fold acc(PW_node__0(w_c_0), write)
    L275  apply acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)
    L276  unfold acc(PW_node__0(w_h_0), write)
  L277  }
  L279  if (perm(PL_node__0(p_n__0)) < write) {
    L280-290  <11 rows, categories internal,permission,uninitialized>
    L291  if (((p_n__0 != null) && (perm(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(p_n__0, 0), 0).v_ptr_struct_0_node == null)) {
      L292  fold acc(PL_node__0(null), write)
    L293  }
    L294  if (((((p_n__0 != null) && (perm(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(p_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(p_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
      L295-305  <11 rows, categories internal,permission,uninitialized>
      L306  if (((loc(member(p_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(p_n__0, 0 ...
        L307  fold acc(PL_node__0(null), write)
      L308  }
      L309-310  <2 rows, categories permission>
      L311  fold acc(PL_node__0(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node), write)
    L312  }
    L313-314  <2 rows, categories permission>
    L315  fold acc(PL_node__0(p_n__0), write)
  L316  }
  L317  assert perm(PL_node__0(p_n__0)) >= write
  L318-318  <1 rows, categories permission>
  L319  goto l_end
  L320  assert false
  L321  goto l_end
  L322  label l_ret__1
  L323  if (perm(PL_node__0(v_n__0)) < write) {
    L324-334  <11 rows, categories internal,permission,uninitialized>
    L335  if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node == null)) {
      L336  fold acc(PL_node__0(null), write)
    L337  }
    L338  if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
      L339-349  <11 rows, categories internal,permission,uninitialized>
      L350  if (((loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_n__0, 0 ...
        L351  fold acc(PL_node__0(null), write)
      L352  }
      L353-354  <2 rows, categories permission>
      L355  fold acc(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node), write)
    L356  }
    L357-358  <2 rows, categories permission>
    L359  fold acc(PL_node__0(v_n__0), write)
  L360  }
  L361  assert perm(PL_node__0(v_n__0)) >= write
  L362-362  <1 rows, categories permission>
  L363  if (v_n__0 != w_p_0) {
    L364-374  <11 rows, categories leak>
    L375  assert (w_p_0 != null) && (v_n__0 == loc(member(w_p_0, 0), 0).v_ptr_struct_0_node)
    L376  if (((((w_p_0 != null) && (perm(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_p_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
      L377-387  <11 rows, categories leak>
      L388  if (((loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_p_0, 0),  ...
        L389  fold acc(PL_node__0(null), write)
      L390  }
      L391-392  <2 rows, categories leak>
      L393  fold acc(PL_node__0(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node), write)
    L394  }
    L395-397  <3 rows, categories leak>
    L398  package acc(PW_node__0(v_n__0), write) --* acc(PW_node__0(w_h_0), write) {
      L399  unfold acc(PW_node__0(v_n__0), write)
      L400  fold acc(PL_node__0(w_p_0), write)
      L401  fold acc(PW_node__0(w_p_0), write)
      L402  apply acc(PW_node__0(w_p_0), write) --* acc(PW_node__0(w_h_0), write)
    L403  }
  L404  }
  L405  w_c_0 := v_n__0
  L406  if (perm(acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)) > none) {
    L407  if (perm(PL_node__0(w_c_0)) < write) {
      L408-418  <11 rows, categories permission>
      L419  if (((w_c_0 != null) && (perm(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(w_c_0, 0), 0).v_ptr_struct_0_node == null)) {
        L420  fold acc(PL_node__0(null), write)
      L421  }
      L422  if (((((w_c_0 != null) && (perm(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_c_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_c_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
        L423-433  <11 rows, categories permission>
        L434  if (((loc(member(w_c_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_c_0, 0),  ...
          L435  fold acc(PL_node__0(null), write)
        L436  }
        L437-438  <2 rows, categories permission>
        L439  fold acc(PL_node__0(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node), write)
      L440  }
      L441-442  <2 rows, categories permission>
      L443  fold acc(PL_node__0(w_c_0), write)
    L444  }
    L445  assert perm(PL_node__0(w_c_0)) >= write
    L446-446  <1 rows, categories permission>
    L447  fold acc(PW_node__0(w_c_0), write)
    L448  apply acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)
    L449  unfold acc(PW_node__0(w_h_0), write)
  L450  }
  L451  if (perm(PL_node__0(p_n__0)) < write) {
    L452-462  <11 rows, categories internal,permission,uninitialized>
    L463  if (((p_n__0 != null) && (perm(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(p_n__0, 0), 0).v_ptr_struct_0_node == null)) {
      L464  fold acc(PL_node__0(null), write)
    L465  }
    L466  if (((((p_n__0 != null) && (perm(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(p_n__0, 0), 0).d_ptr_struct_0_node) && (loc(member(p_n__0, 0), 0).v_ptr_struct_0_node != null)) & ...
      L467-477  <11 rows, categories internal,permission,uninitialized>
      L478  if (((loc(member(p_n__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(p_n__0, 0 ...
        L479  fold acc(PL_node__0(null), write)
      L480  }
      L481-482  <2 rows, categories permission>
      L483  fold acc(PL_node__0(loc(member(p_n__0, 0), 0).v_ptr_struct_0_node), write)
    L484  }
    L485-486  <2 rows, categories permission>
    L487  fold acc(PL_node__0(p_n__0), write)
  L488  }
  L489  assert perm(PL_node__0(p_n__0)) >= write
  L490-490  <1 rows, categories permission>
  L491  goto l_end
  L492  label l_end
  L493  assert forperm t: Ref [t.tok] :: false
  L494  assert ((w_h_0 != null) && (w_h_0 != p_n__0)) ==> (perm(PL_node__0(w_h_0)) < write)
  L495  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == p_n__0)
  L496  assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: false
  L497  assert forperm x: Ref [PW_node__0(x)] :: false
```

Map entries of the new lines (vpr line, id, category, source line, message):
```
L102	package.failed	internal	18	internal check: the kept part of this loop's walk
L106	invariant.not.established	internal	18	internal check: the kept part of this loop's walk
L106	invariant.not.preserved	internal	18	internal check: the kept part of this loop's walk
L196	assert.failed	leak	31	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: a kept walk passes one node an iteration, and that node must still point to the next
L214	fold.failed	internal	31	internal check: Viper's own fold of the list `n->next` owns
L220	unfold.failed	internal	31	internal check: Viper's own unfold of the list the walk has left
L221	fold.failed	internal	31	internal check: Viper's own fold of the node the walk passed
L222	fold.failed	internal	31	internal check: Viper's own fold of the list from the node the walk passed
L223	apply.failed	internal	31	internal check: Viper's own apply of the kept part
L228	assert.failed	leak	31	an iteration of this loop may end while it still holds the part of a list a walk has passed, which the loop does not carry to the next iteration
L270	fold.failed	internal	31	internal check: Viper's own fold of the list `n` owns
L272	assert.failed	permission	31	cannot put the list back together after the loop at line 19: this function does not hold the list `n` owns
L274	fold.failed	internal	31	internal check: Viper's own fold of the list the walk has left
L276	unfold.failed	internal	31	internal check: Viper's own unfold of the whole list
L494	assert.failed	leak	31	`nodes_any_below` may return while it still owns the list `n` that this loop walks, which its `ensures` does not hand back
L496	assert.failed	leak	33	`nodes_any_below` may return while it still holds the part of a list a walk has passed, which it has not put back
```

## walk inside a loop (own_walk_nested.c)

`/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/il-analyst-l-b/k/own_walk_nested.vpr`

```
  L47  decreases
  L55  var w_h_0: Ref
  L56  var w_p_0: Ref
  L57  var w_c_0: Ref
  L61  w_h_0 := null
  L62  w_p_0 := null
  L63  w_c_0 := null
  L66  if (perm(PL_node__0(v_h__0)) < write) {
    L67-77  <11 rows, categories internal,permission,uninitialized>
    L78  if (((v_h__0 != null) && (perm(loc(member(v_h__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_h__0, 0), 0).v_ptr_struct_0_node == null)) {
      L79  fold acc(PL_node__0(null), write)
    L80  }
    L81  if (((((v_h__0 != null) && (perm(loc(member(v_h__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_h__0, 0), 0).d_ptr_struct_0_node) && (loc(member(v_h__0, 0), 0).v_ptr_struct_0_node != null)) & ...
      L82-92  <11 rows, categories internal,permission,uninitialized>
      L93  if (((loc(member(v_h__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_h__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_h__0, 0 ...
        L94  fold acc(PL_node__0(null), write)
      L95  }
      L96-97  <2 rows, categories permission>
      L98  fold acc(PL_node__0(loc(member(v_h__0, 0), 0).v_ptr_struct_0_node), write)
    L99  }
    L100-101  <2 rows, categories permission>
    L102  fold acc(PL_node__0(v_h__0), write)
  L103  }
  L104  assert perm(PL_node__0(v_h__0)) >= write
  L105-105  <1 rows, categories permission>
    L107  invariant ((-2147483648) <= v_total__2) && (v_total__2 <= 2147483647)
    L108  invariant ((-2147483648) <= v_i__3) && (v_i__3 <= 2147483647)
    L109  invariant acc(PL_node__0(v_h__0), write) && ((v_h__0 != null) ==> acc(lvloc(block_of(v_h__0)).lv, write))
    L110  invariant (((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_k__1) ? 1 : 0) != 0)) && (((0 <= v_total__2) ? 1 : 0) != 0)) && (((v_total__2 <= v_i__3) ? 1 : 0) != 0)
    L111  invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= v_k__1) ? 1 : 0) != 0)) && (((0 <= v_total__2) ? 1 : 0) != 0)) && (((v_total__2 <= v_i__3) ? 1 : 0) != 0)) ==> (!(((v_k__1 - v_i__3) < (-214 ...
    L112  decreases v_k__1 - v_i__3
    L114  w_h_0 := null
    L115  w_p_0 := null
    L116  w_c_0 := null
    L118-118  <1 rows, categories lifetime>
    L120  if (perm(PL_node__0(v_n__5)) < write) {
      L121-131  <11 rows, categories internal,permission,uninitialized>
      L132  if (((v_n__5 != null) && (perm(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__5, 0), 0).v_ptr_struct_0_node == null)) {
        L133  fold acc(PL_node__0(null), write)
      L134  }
      L135  if (((((v_n__5 != null) && (perm(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_n__5, 0), 0).d_ptr_struct_0_node) && (loc(member(v_n__5, 0), 0).v_ptr_struct_0_node != null)) & ...
        L136-146  <11 rows, categories internal,permission,uninitialized>
        L147  if (((loc(member(v_n__5, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_n__5, 0 ...
          L148  fold acc(PL_node__0(null), write)
        L149  }
        L150-151  <2 rows, categories permission>
        L152  fold acc(PL_node__0(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node), write)
      L153  }
      L154-155  <2 rows, categories permission>
      L156  fold acc(PL_node__0(v_n__5), write)
    L157  }
    L158  assert perm(PL_node__0(v_n__5)) >= write
    L159-159  <1 rows, categories permission>
    L160  w_h_0 := v_n__5
    L161  package acc(PW_node__0(v_n__5), write) --* acc(PW_node__0(w_h_0), write)
    L162  while (true)
      L163  invariant ((v_n__5 == null) || (((v_n__5 == loc(block_of(v_n__5), offset_of(v_n__5))) && (0 <= offset_of(v_n__5))) && (offset_of(v_n__5) <= len(block_of(v_n__5))))) && (((v_n__5 != null) && (offset_of ...
      L164  invariant acc(PL_node__0(v_n__5), write) && ((v_n__5 != null) ==> acc(lvloc(block_of(v_n__5)).lv, write))
      L165  invariant acc(PW_node__0(v_n__5), write) --* acc(PW_node__0(w_h_0), write)
      L166  decreases PL_node__0(v_n__5)
      L168  w_p_0 := v_n__5
      L169-169  <1 rows, categories lifetime>
      L170  if (!(((v_n__5 != null) ? 1 : 0) != 0)) {
        L171  goto l_brk__2
      L172  }
      L173  if (((v_n__5 != null) && (perm(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_n__5)) >= write)) {
        L174  unfold acc(PL_node__0(v_n__5), write)
      L175  }
      L176  assert v_n__5 != null
      L177  assert perm(loc(member(v_n__5, 1), 0).v_int) > none
      L178  assert loc(member(v_n__5, 1), 0).d_int
      L179  if (((loc(member(v_n__5, 1), 0).v_int == v_i__3) ? 1 : 0) != 0) {
      L181  }
      L182  if (((v_n__5 != null) && (perm(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_n__5)) >= write)) {
        L183  unfold acc(PL_node__0(v_n__5), write)
      L184  }
      L185  assert v_n__5 != null
      L186  assert perm(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node) > none
      L187  assert loc(member(v_n__5, 0), 0).d_ptr_struct_0_node
      L189-189  <1 rows, categories lifetime>
      L191  if (perm(PL_node__0(v_n__5)) < write) {
        L192-202  <11 rows, categories internal,permission,uninitialized>
        L203  if (((v_n__5 != null) && (perm(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__5, 0), 0).v_ptr_struct_0_node == null)) {
          L204  fold acc(PL_node__0(null), write)
        L205  }
        L206  if (((((v_n__5 != null) && (perm(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_n__5, 0), 0).d_ptr_struct_0_node) && (loc(member(v_n__5, 0), 0).v_ptr_struct_0_node != null)) & ...
          L207-217  <11 rows, categories internal,permission,uninitialized>
          L218  if (((loc(member(v_n__5, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_n__5, 0 ...
            L219  fold acc(PL_node__0(null), write)
          L220  }
          L221-222  <2 rows, categories permission>
          L223  fold acc(PL_node__0(loc(member(v_n__5, 0), 0).v_ptr_struct_0_node), write)
        L224  }
        L225-226  <2 rows, categories permission>
        L227  fold acc(PL_node__0(v_n__5), write)
      L228  }
      L229  assert perm(PL_node__0(v_n__5)) >= write
      L230-230  <1 rows, categories permission>
      L231  if (v_n__5 != w_p_0) {
        L232-242  <11 rows, categories leak>
        L243  assert (w_p_0 != null) && (v_n__5 == loc(member(w_p_0, 0), 0).v_ptr_struct_0_node)
        L244  if (((((w_p_0 != null) && (perm(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_p_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
          L245-255  <11 rows, categories leak>
          L256  if (((loc(member(w_p_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_p_0, 0),  ...
            L257  fold acc(PL_node__0(null), write)
          L258  }
          L259-260  <2 rows, categories leak>
          L261  fold acc(PL_node__0(loc(member(w_p_0, 0), 0).v_ptr_struct_0_node), write)
        L262  }
        L263-265  <3 rows, categories leak>
        L266  package acc(PW_node__0(v_n__5), write) --* acc(PW_node__0(w_h_0), write) {
          L267  unfold acc(PW_node__0(v_n__5), write)
          L268  fold acc(PL_node__0(w_p_0), write)
          L269  fold acc(PW_node__0(w_p_0), write)
          L270  apply acc(PW_node__0(w_p_0), write) --* acc(PW_node__0(w_h_0), write)
        L271  }
      L272  }
      L273  assert forperm t: Ref [t.tok] :: false
      L274  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == v_n__5)
      L275  assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: (a == v_n__5) && (b == w_h_0)
      L276  assert forperm x: Ref [PW_node__0(x)] :: false
    L277  }
    L278  label l_brk__2
    L279  w_c_0 := v_n__5
    L280  if (perm(acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)) > none) {
      L281  if (perm(PL_node__0(w_c_0)) < write) {
        L282-292  <11 rows, categories permission>
        L293  if (((w_c_0 != null) && (perm(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(w_c_0, 0), 0).v_ptr_struct_0_node == null)) {
          L294  fold acc(PL_node__0(null), write)
        L295  }
        L296  if (((((w_c_0 != null) && (perm(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(w_c_0, 0), 0).d_ptr_struct_0_node) && (loc(member(w_c_0, 0), 0).v_ptr_struct_0_node != null)) && (p ...
          L297-307  <11 rows, categories permission>
          L308  if (((loc(member(w_c_0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(w_c_0, 0),  ...
            L309  fold acc(PL_node__0(null), write)
          L310  }
          L311-312  <2 rows, categories permission>
          L313  fold acc(PL_node__0(loc(member(w_c_0, 0), 0).v_ptr_struct_0_node), write)
        L314  }
        L315-316  <2 rows, categories permission>
        L317  fold acc(PL_node__0(w_c_0), write)
      L318  }
      L319  assert perm(PL_node__0(w_c_0)) >= write
      L320-320  <1 rows, categories permission>
      L321  fold acc(PW_node__0(w_c_0), write)
      L322  apply acc(PW_node__0(w_c_0), write) --* acc(PW_node__0(w_h_0), write)
      L323  unfold acc(PW_node__0(w_h_0), write)
    L324  }
    L325  if (v_hit__4) {
      L326  assert !(((v_total__2 + 1) < (-2147483648)) || (2147483647 < (v_total__2 + 1)))
    L328  }
    L329  assert !(((v_i__3 + 1) < (-2147483648)) || (2147483647 < (v_i__3 + 1)))
    L331  if (perm(PL_node__0(v_h__0)) < write) {
      L332-342  <11 rows, categories internal,permission,uninitialized>
      L343  if (((v_h__0 != null) && (perm(loc(member(v_h__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_h__0, 0), 0).v_ptr_struct_0_node == null)) {
        L344  fold acc(PL_node__0(null), write)
      L345  }
      L346  if (((((v_h__0 != null) && (perm(loc(member(v_h__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(v_h__0, 0), 0).d_ptr_struct_0_node) && (loc(member(v_h__0, 0), 0).v_ptr_struct_0_node != null)) & ...
        L347-357  <11 rows, categories internal,permission,uninitialized>
        L358  if (((loc(member(v_h__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(v_h__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_h__0, 0 ...
          L359  fold acc(PL_node__0(null), write)
        L360  }
        L361-362  <2 rows, categories permission>
        L363  fold acc(PL_node__0(loc(member(v_h__0, 0), 0).v_ptr_struct_0_node), write)
      L364  }
      L365-366  <2 rows, categories permission>
      L367  fold acc(PL_node__0(v_h__0), write)
    L368  }
    L369  assert perm(PL_node__0(v_h__0)) >= write
    L370-370  <1 rows, categories permission>
    L371  assert forperm t: Ref [t.tok] :: false
    L372  assert ((w_h_0 != null) && (w_h_0 != v_h__0)) ==> (perm(PL_node__0(w_h_0)) < write)
    L373  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == v_h__0)
    L374  assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: false
    L375  assert forperm x: Ref [PW_node__0(x)] :: false
  L376  }
  L378  if (perm(PL_node__0(p_h__0)) < write) {
    L379-389  <11 rows, categories internal,permission,uninitialized>
    L390  if (((p_h__0 != null) && (perm(loc(member(p_h__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(p_h__0, 0), 0).v_ptr_struct_0_node == null)) {
      L391  fold acc(PL_node__0(null), write)
    L392  }
    L393  if (((((p_h__0 != null) && (perm(loc(member(p_h__0, 0), 0).v_ptr_struct_0_node) > none)) && loc(member(p_h__0, 0), 0).d_ptr_struct_0_node) && (loc(member(p_h__0, 0), 0).v_ptr_struct_0_node != null)) & ...
      L394-404  <11 rows, categories internal,permission,uninitialized>
      L405  if (((loc(member(p_h__0, 0), 0).v_ptr_struct_0_node != null) && (perm(loc(member(loc(member(p_h__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(p_h__0, 0 ...
        L406  fold acc(PL_node__0(null), write)
      L407  }
      L408-409  <2 rows, categories permission>
      L410  fold acc(PL_node__0(loc(member(p_h__0, 0), 0).v_ptr_struct_0_node), write)
    L411  }
    L412-413  <2 rows, categories permission>
    L414  fold acc(PL_node__0(p_h__0), write)
  L415  }
  L416  assert perm(PL_node__0(p_h__0)) >= write
  L417-417  <1 rows, categories permission>
  L418  goto l_end
  L419  assert false
  L420  label l_end
  L421  assert forperm t: Ref [t.tok] :: false
  L422  assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == p_h__0)
  L423  assert forperm a: Ref, b: Ref [acc(PW_node__0(a), write) --* acc(PW_node__0(b), write)] :: false
  L424  assert forperm x: Ref [PW_node__0(x)] :: false
```

Map entries of the new lines (vpr line, id, category, source line, message):
```
L161	package.failed	internal	25	internal check: the kept part of this loop's walk
L165	invariant.not.established	internal	25	internal check: the kept part of this loop's walk
L165	invariant.not.preserved	internal	25	internal check: the kept part of this loop's walk
L243	assert.failed	leak	31	an iteration of this loop may end while it still owns an allocation that the loop does not carry to the next iteration: a kept walk passes one node an iteration, and that node must still point to the next
L261	fold.failed	internal	31	internal check: Viper's own fold of the list `n->next` owns
L267	unfold.failed	internal	31	internal check: Viper's own unfold of the list the walk has left
L268	fold.failed	internal	31	internal check: Viper's own fold of the node the walk passed
L269	fold.failed	internal	31	internal check: Viper's own fold of the list from the node the walk passed
L270	apply.failed	internal	31	internal check: Viper's own apply of the kept part
L275	assert.failed	leak	31	an iteration of this loop may end while it still holds the part of a list a walk has passed, which the loop does not carry to the next iteration
L317	fold.failed	internal	31	internal check: Viper's own fold of the list `n` owns
L319	assert.failed	permission	31	cannot put the list back together after the loop at line 26: this function does not hold the list `n` owns
L321	fold.failed	internal	31	internal check: Viper's own fold of the list the walk has left
L323	unfold.failed	internal	31	internal check: Viper's own unfold of the whole list
L372	assert.failed	leak	31	an iteration of the loop around this one may end while it still owns the list `n` that this loop walks, which that loop does not carry to the next iteration
L423	assert.failed	leak	38	`nodes_hits` may return while it still holds the part of a list a walk has passed, which it has not put back
```

## Added after Audit K (il-analyst-l-c, `k1-cases.patch`): the ghost "the walk ran", `w_r_<n>: Bool`. This replaces the give-back head shown above

- Declared right behind `var w_c_<n>: Ref` (per walk: `w_h`, `w_p`, `w_c`: Ref, then `w_r`: Bool).
- Reset `w_r_<n> := false` right behind `w_c_<n> := null`, wherever the three Ref ghosts are reset (the method's start; the top of the body of each loop around the walk).
- Entry: `w_h_<n> := v` then `w_r_<n> := true`, both before `package W(v, w_h_<n>)`.
- Give-back: `if (w_r_<n> && (perm(acc(PW_p(w_c_<n>), write) --* acc(PW_p(w_h_<n>), write)) > none)) {` (every `G`: at its place and before a jump). The body is unchanged.
- Nothing else reads or writes `w_r_<n>`. None of the four lines has a map row.
- Sample (`il-analyst-l-c/st1/s14k_walk_list.vpr`): L74 `var w_r_0: Bool`, L80 `w_r_0 := false`, L122 `w_r_0 := true`, L238 the guard.
