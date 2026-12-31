# Part C shapes (il-analyst-C6). Build: c-wt, frozen $S/frozen/c1. For the lint-owner.

## E6 (item 10 (b)): the local a call passes in the place of a value that holds a conditional
Shape A (structure with a matrix or an array-of-structures member; the local is Part X's `b__<n>`):
```
  b__0 := loc(block_of(v_v__1), offset_of(v_v__1) + ((v_c__0 != 0) ? 1 : 0))
  assert <WF(b__0) ...>            (and every later row of the call reads b__0, not the expression)
  ...
  f_gw__0(b__0, t__2)
```
Shape B (structure with an array member of integers; the local is the array part's root `t__<n>`, bound by
`call_atoms`; the rows before the bind still read the expression):
```
  assert <WF(loc(block_of(v), .. ? 1 : 0))>
  t__1 := loc(block_of(v_v__1), offset_of(v_v__1) + ((v_c__0 != 0) ? 1 : 0))
  ...rows read t__1...
  f_gs__0(t__1, t__3)
```
A by-value structure's pointer leaf passes its local the same way (`f_gp__0(t__1, ...)`, `bl__<n>` where the WF
formula has a quantifier). `b__`/`t__`/`bl__` are method locals of type Ref.
**Accept:** a call argument `x` (a Ref local) with `x := E` earlier in the same method, `E` holding a conditional
`( .. ? .. : ..)`, where between that assignment and the call there is no method call, field write, `inhale`,
`exhale`, `fold`, `unfold`, `package`, `apply`, and no assignment to a variable `E` reads; `x` assigned once.
**Refuse:** `x` assigned twice; assigned after the call; a statement of the list above between; an argument that is a
conditional expression while the method holds `x := <that expression>` before it (the defect this removes, exit 3);
a local passed whose value differs from the expression the rows of the call read.
The lowering itself falls back to the written-out expression where a statement of the list stands between
(`unbind_gapped_values`); no program of the tree or of $S/tests-c reaches that path.

## E5 (item 10 (c)): the use of a pointer local a loop writes, passed or returned
`assert (v_q__2 != null) ==> (perm(lvloc(block_of(v_q__2)).lv) > none)` becomes
`assert (v_q__2 != null) ==> (!((!(LIVE)) || (!(WF(v_q__2)))))` with the same position and message: the shape every
pointer store has had (`with_wf`, decision 0040 item 2). The operand may be `v_q`, a temporary of a conditional
(`i > 0 ? q : p`), or a leaf of a structure literal (`(struct H){q}`, passed or returned).
