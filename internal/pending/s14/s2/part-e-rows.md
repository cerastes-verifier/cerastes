# The block of question 1421 (record 0071 item 6, last bullet), from il-analyst-l-b (side tree; final binary 1bd48757a264)

Shape (three lines, no label, no assert; map: one row `unfold.failed internal` on the `unfold` line, at the `return` or the closing brace):

```
  if (((X != null) && (perm(<first link cell of X>) == none)) && (perm(PL_n__k(X)) >= write)) {
    unfold acc(PL_n__k(X), write)
  }
```
`X` is a method formal (`p_...`, the parameter's value on entry) or `res`; `PL_n__k` is the node predicate of X's pointee; the guard's cell is the node's FIRST link. One block for each block site of the `ensures` over a node, in the order of the `ensures`, before the first row of the sites (behind the rows of atoms and literals, before the instance rows).

## A void body's end, after a call that took the list (`nodes_touch_head`)

```
  assert (v_h__0 != null) ==> (perm(lvloc(block_of(v_h__0)).lv) > none)
  f_nodes_touch__1(v_h__0)
  if (((p_h__0 != null) && (perm(loc(member(p_h__0, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(p_h__0)) >= write)) {
    unfold acc(PL_node__0(p_h__0), write)
  }
  assert p_h__0 != null
  assert (p_h__0 == null) || (((p_h__0 == loc(block_of(p_h__0), offset_of(p_h__0))) && (0 <= offset_of(p_h__0))) && (offset_of(p_h__0) <= len(block_of(p_h__0))))
  assert !((perm(loc(block_of(p_h__0), (-1)).tok) != write) || (!loc(block_of(p_h__0), (-1)).tok))
```
map rows (viper line, id, category, text):
```
106  unfold.failed internal  internal check: Viper's own unfold of the list `h` owns
108  assert.failed permission  returns without owning the whole allocation `h` points to, which its contract promises
109  assert.failed internal  returns without owning the whole allocation `h` points to, which its contract promises
110  assert.failed permission  returns without owning the whole allocation `h` points to, which its contract promises
111  assert.failed permission  returns without owning the whole allocation `h` points to, which its contract promises
```

## A `return` in a loop that holds the list (`return_in_loop.c`): at the `return` inside the loop's body, the rows of the tail stand in the landing

```
      fold acc(PL_node__0(v_h__0), write)
    }
    assert perm(PL_node__0(v_h__0)) >= write
    assert (v_h__0 != null) ==> (perm(lvloc(block_of(v_h__0)).lv) == write)
    assert forperm t: Ref [t.tok] :: false
    assert forperm x: Ref [PL_node__0(x)] :: (x == null) || (x == v_h__0)
  }
  if (((p_h__0 != null) && (perm(loc(member(p_h__0, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(p_h__0)) >= write)) {
    unfold acc(PL_node__0(p_h__0), write)
  }
  assert p_h__0 != null
  assert (p_h__0 == null) || (((p_h__0 == loc(block_of(p_h__0), offset_of(p_h__0))) && (0 <= offset_of(p_h__0))) && (offset_of(p_h__0) <= len(block_of(p_h__0))))
  assert !((perm(loc(block_of(p_h__0), (-1)).tok) != write) || (!loc(block_of(p_h__0), (-1)).tok))
  ...
  goto l_end
  label l_ret__1
  if (((p_h__0 != null) && (perm(loc(member(p_h__0, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(p_h__0)) >= write)) {
    unfold acc(PL_node__0(p_h__0), write)
  }
  assert p_h__0 != null
  assert (p_h__0 == null) || (((p_h__0 == loc(block_of(p_h__0), offset_of(p_h__0))) && (0 <= offset_of(p_h__0))) && (offset_of(p_h__0) <= len(block_of(p_h__0))))
  assert !((perm(loc(block_of(p_h__0), (-1)).tok) != write) || (!loc(block_of(p_h__0), (-1)).tok))
  assert offset_of(p_h__0) == 0
```
(In `return_in_loop.new.vpr` the block occurs twice: line 168 in the end of the body, line 210 behind `label l_ret__1`; never inside a `while`.)

Full files: `S/il-analyst-l-b/probe/{after_call,return_in_loop,walk_return,reverse,two_list}.new.vpr` (+ `.map`); `two_list` and `two_open` have two blocks in one return.
