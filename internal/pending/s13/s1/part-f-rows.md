# Part F: the emitted form of record 0073 item 17, from the draft that goes into `src/vir` (il-analyst)

The text is abbreviated only as said at each block; the exact Viper and maps are `il-analyst/rows/f/*.vpr[.map]` (the same programs at the base are `rows/base/`).

Shape at a hand-over with `d` > 1 (V = the link's value, spelled as the expression; D its flag cell; a = the node at this level):

```
[second-of-its-predicate empty fold, root only, as before]
if (perm(Q(a)) < write) {                                             // root; a != null is the guard of every row below
  <item 8's block rows over a>                                        // `(a != null) ==> ...`
  for each link, member order:
    if (((a != null) && (perm(V) > none)) && (V == null)) { fold acc(Q(null), write) }        // unchanged
    if (((((a != null) && (perm(V) > none)) && D) && (V != null)) && (perm(Q(V)) < write)) {
      <per block site q of the clause list (call: callee requires, return: ensures; loop: none): assert (V != null) ==> (block_of(V) != block_of(q))>
      <this whole body over V with one level less: block rows, links, sibling rows, payload rows,
       (C2, payloads, nested only) per payload m, per site q: assert (V != null) ==> ((V.m != null) ==> (block_of(V.m) != block_of(q))),
       fold acc(Q(V), write)>
    }
  for each link, member order: held row, liveness row                // (C1) after all nested blocks
  <sibling rows, payload rows as before; (nested only) the payload separations>
  fold acc(Q(a), write)
}
```
At the last level (one node) the links are interleaved as before: empty fold, held row, liveness row, per link.

For `unnest.py` (map texts that differ from the base at `d` > 1, all of them):
- block rows of a call and of a loop: `cerastes folds the open nodes back on demand` <- `cerastes folds one node back on demand`; `folding it back needs` <- `folding one node back needs`;
- held rows: at the levels above the last (so the ROOT's, which the inverse keeps) the message ends after `... owns`: the base has `: cerastes folds one node back, write `CERASTES_FOLD` for the nodes beyond` appended; at the last level `cerastes folds <d> nodes back here` (those rows are inside removed blocks).
- at a `return`, the nested separation rows (node and payload) carry the note `this is the postcondition` at the instance's clause, as the root's do (added after edg-backend's finding); no other nested row has a note there;
- A hand-over of the literal `NULL` is treated as `d` = 1 whole (no block, no changed text, rows interleaved), whatever the function's `open_nodes`.

## list, d = 2: a call with block sites, and the return  (`rows/list2.c`, `f_two__2`)


Viper lines 193 to 236, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  assert (v_s__0.m0 != null) ==> (block_of(v_s__0.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the list `s->head` owns, but it may share a block with a block site of its `requires`
  assert (v_s__0.m0 != null) ==> (block_of(v_s__0.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the list `s->head` owns, but it may share a block with a block site of its `requires`
  assert (v_x__1.m0 != null) ==> (block_of(v_x__1.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the list `other->next` owns, but it may share a block with a block site of its `requires`
  assert (v_x__1.m0 != null) ==> (block_of(v_x__1.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the list `other->next` owns, but it may share a block with a block site of its `requires`
  if (perm(PL_node__0(v_s__0.m0)) < write) {
    assert (v_s__0.m0 != null) ==> ((v_s__0.m0 == null) || (((v_s__0.m0 == loc(block_of(v_s__0.m0), offset_of(v_s__0.m0))) && (0 <= offset_of(v_s__0.m0))) && (offset_of(v_s__0.m0) <= len(block_of(v_s__0.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `s->head` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> (!((perm(loc(block_of(v_s__0.m0), (-1)).tok) != write) || (!loc(block_of(v_s__0.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->head` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> (offset_of(v_s__0.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->head` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> (lvloc(block_of(v_s__0.m0)) == loc(block_of(v_s__0.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
    assert (v_s__0.m0 != null) ==> ((len(block_of(v_s__0.m0)) == 1) && ((len(member(v_s__0.m0, 0)) == 1) && (len(member(v_s__0.m0, 1)) == 1)))      // assert.failed|internal|:16|the lengths of a block
    assert (v_s__0.m0 != null) ==> (!((perm(v_s__0.m0.m0) != write) || (perm(v_s__0.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->head` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> v_s__0.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the list `s->head` owns, while `s->head->next` has no value
    assert (v_s__0.m0 != null) ==> (v_s__0.m0.d0 ==> (((v_s__0.m0.m0 == null) || (((v_s__0.m0.m0 == loc(block_of(v_s__0.m0.m0), offset_of(v_s__0.m0.m0))) && (0 <= offset_of(v_s__0.m0.m0))) && (offset_of(v_s__0.m0.m0) <= len(block_of(v_s__0. ...      // assert.failed|internal|:16|the range of the value under its flag
    assert (v_s__0.m0 != null) ==> (!((perm(v_s__0.m0.m1) != write) || (perm(v_s__0.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->head` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> v_s__0.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the list `s->head` owns, while `s->head->value` has no value
    assert (v_s__0.m0 != null) ==> (v_s__0.m0.d1 ==> (((-2147483648) <= v_s__0.m0.m1) && (v_s__0.m0.m1 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
    if (((v_s__0.m0 != null) && (perm(v_s__0.m0.m0) > none)) && (v_s__0.m0.m0 == null)) {
      fold acc(PL_node__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty list that ends the list `s->head` owns
    }
    if (((((v_s__0.m0 != null) && (perm(v_s__0.m0.m0) > none)) && v_s__0.m0.d0) && (v_s__0.m0.m0 != null)) && (perm(PL_node__0(v_s__0.m0.m0)) < write)) {
      assert (v_s__0.m0.m0 != null) ==> (block_of(v_s__0.m0.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the list `s->head->next` owns, but it may share a block with a block site of its `requires`
      assert (v_s__0.m0.m0 != null) ==> (block_of(v_s__0.m0.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the list `s->head->next` owns, but it may share a block with a block site of its `requires`
      assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0 == null) || (((v_s__0.m0.m0 == loc(block_of(v_s__0.m0.m0), offset_of(v_s__0.m0.m0))) && (0 <= offset_of(v_s__0.m0.m0))) && (offset_of(v_s__0.m0.m0) <= len(block_of(v_s__0.m0.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `s->head->next` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> (!((perm(loc(block_of(v_s__0.m0.m0), (-1)).tok) != write) || (!loc(block_of(v_s__0.m0.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->head->next` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> (offset_of(v_s__0.m0.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->head->next` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> (lvloc(block_of(v_s__0.m0.m0)) == loc(block_of(v_s__0.m0.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
      assert (v_s__0.m0.m0 != null) ==> ((len(block_of(v_s__0.m0.m0)) == 1) && ((len(member(v_s__0.m0.m0, 0)) == 1) && (len(member(v_s__0.m0.m0, 1)) == 1)))      // assert.failed|internal|:16|the lengths of a block
      assert (v_s__0.m0.m0 != null) ==> (!((perm(v_s__0.m0.m0.m0) != write) || (perm(v_s__0.m0.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->head->next` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> v_s__0.m0.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the list `s->head` owns, while `s->head->next->next` has no value
      assert (v_s__0.m0.m0 != null) ==> (v_s__0.m0.m0.d0 ==> (((v_s__0.m0.m0.m0 == null) || (((v_s__0.m0.m0.m0 == loc(block_of(v_s__0.m0.m0.m0), offset_of(v_s__0.m0.m0.m0))) && (0 <= offset_of(v_s__0.m0.m0.m0))) && (offset_of(v_s__0.m0.m0.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_s__0.m0.m0 != null) ==> (!((perm(v_s__0.m0.m0.m1) != write) || (perm(v_s__0.m0.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->head->next` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> v_s__0.m0.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the list `s->head` owns, while `s->head->next->value` has no value
      assert (v_s__0.m0.m0 != null) ==> (v_s__0.m0.m0.d1 ==> (((-2147483648) <= v_s__0.m0.m0.m1) && (v_s__0.m0.m0.m1 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
      if (((v_s__0.m0.m0 != null) && (perm(v_s__0.m0.m0.m0) > none)) && (v_s__0.m0.m0.m0 == null)) {
        fold acc(PL_node__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty list that ends the list `s->head->next` owns
      }
      assert (v_s__0.m0.m0 != null) ==> (perm(PL_node__0(v_s__0.m0.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the list `s->head->next->next` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m0 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the list `s->head->next->next` owns points to
      fold acc(PL_node__0(v_s__0.m0.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the list `s->head->next` owns
    }
    assert (v_s__0.m0 != null) ==> (perm(PL_node__0(v_s__0.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the list `s->head->next` owns
    assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m0 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the list `s->head->next` owns points to
    fold acc(PL_node__0(v_s__0.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the list `s->head` owns
  }
```

Viper lines 236 to 279, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  }
  if (v_x__1.m0 == null) {
    fold acc(PL_node__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty list that stands for the list `other->next` owns
  }
  if (perm(PL_node__0(v_x__1.m0)) < write) {
    assert (v_x__1.m0 != null) ==> ((v_x__1.m0 == null) || (((v_x__1.m0 == loc(block_of(v_x__1.m0), offset_of(v_x__1.m0))) && (0 <= offset_of(v_x__1.m0))) && (offset_of(v_x__1.m0) <= len(block_of(v_x__1.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `other->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> (!((perm(loc(block_of(v_x__1.m0), (-1)).tok) != write) || (!loc(block_of(v_x__1.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> (offset_of(v_x__1.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> (lvloc(block_of(v_x__1.m0)) == loc(block_of(v_x__1.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
    assert (v_x__1.m0 != null) ==> ((len(block_of(v_x__1.m0)) == 1) && ((len(member(v_x__1.m0, 0)) == 1) && (len(member(v_x__1.m0, 1)) == 1)))      // assert.failed|internal|:16|the lengths of a block
    assert (v_x__1.m0 != null) ==> (!((perm(v_x__1.m0.m0) != write) || (perm(v_x__1.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> v_x__1.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the list `other->next` owns, while `other->next->next` has no value
    assert (v_x__1.m0 != null) ==> (v_x__1.m0.d0 ==> (((v_x__1.m0.m0 == null) || (((v_x__1.m0.m0 == loc(block_of(v_x__1.m0.m0), offset_of(v_x__1.m0.m0))) && (0 <= offset_of(v_x__1.m0.m0))) && (offset_of(v_x__1.m0.m0) <= len(block_of(v_x__1. ...      // assert.failed|internal|:16|the range of the value under its flag
    assert (v_x__1.m0 != null) ==> (!((perm(v_x__1.m0.m1) != write) || (perm(v_x__1.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> v_x__1.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the list `other->next` owns, while `other->next->value` has no value
    assert (v_x__1.m0 != null) ==> (v_x__1.m0.d1 ==> (((-2147483648) <= v_x__1.m0.m1) && (v_x__1.m0.m1 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
    if (((v_x__1.m0 != null) && (perm(v_x__1.m0.m0) > none)) && (v_x__1.m0.m0 == null)) {
      fold acc(PL_node__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty list that ends the list `other->next` owns
    }
    if (((((v_x__1.m0 != null) && (perm(v_x__1.m0.m0) > none)) && v_x__1.m0.d0) && (v_x__1.m0.m0 != null)) && (perm(PL_node__0(v_x__1.m0.m0)) < write)) {
      assert (v_x__1.m0.m0 != null) ==> (block_of(v_x__1.m0.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the list `other->next->next` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m0.m0 != null) ==> (block_of(v_x__1.m0.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the list `other->next->next` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m0.m0 != null) ==> ((v_x__1.m0.m0 == null) || (((v_x__1.m0.m0 == loc(block_of(v_x__1.m0.m0), offset_of(v_x__1.m0.m0))) && (0 <= offset_of(v_x__1.m0.m0))) && (offset_of(v_x__1.m0.m0) <= len(block_of(v_x__1.m0.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `other->next->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> (!((perm(loc(block_of(v_x__1.m0.m0), (-1)).tok) != write) || (!loc(block_of(v_x__1.m0.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->next->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> (offset_of(v_x__1.m0.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->next->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> (lvloc(block_of(v_x__1.m0.m0)) == loc(block_of(v_x__1.m0.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
      assert (v_x__1.m0.m0 != null) ==> ((len(block_of(v_x__1.m0.m0)) == 1) && ((len(member(v_x__1.m0.m0, 0)) == 1) && (len(member(v_x__1.m0.m0, 1)) == 1)))      // assert.failed|internal|:16|the lengths of a block
      assert (v_x__1.m0.m0 != null) ==> (!((perm(v_x__1.m0.m0.m0) != write) || (perm(v_x__1.m0.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->next->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> v_x__1.m0.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the list `other->next` owns, while `other->next->next->next` has no value
      assert (v_x__1.m0.m0 != null) ==> (v_x__1.m0.m0.d0 ==> (((v_x__1.m0.m0.m0 == null) || (((v_x__1.m0.m0.m0 == loc(block_of(v_x__1.m0.m0.m0), offset_of(v_x__1.m0.m0.m0))) && (0 <= offset_of(v_x__1.m0.m0.m0))) && (offset_of(v_x__1.m0.m0.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m0.m0 != null) ==> (!((perm(v_x__1.m0.m0.m1) != write) || (perm(v_x__1.m0.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->next->next` points to: `take` needs the list `other->next` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> v_x__1.m0.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the list `other->next` owns, while `other->next->next->value` has no value
      assert (v_x__1.m0.m0 != null) ==> (v_x__1.m0.m0.d1 ==> (((-2147483648) <= v_x__1.m0.m0.m1) && (v_x__1.m0.m0.m1 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
      if (((v_x__1.m0.m0 != null) && (perm(v_x__1.m0.m0.m0) > none)) && (v_x__1.m0.m0.m0 == null)) {
        fold acc(PL_node__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty list that ends the list `other->next->next` owns
      }
      assert (v_x__1.m0.m0 != null) ==> (perm(PL_node__0(v_x__1.m0.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the list `other->next->next->next` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m0.m0 != null) ==> ((v_x__1.m0.m0.m0 != null) ==> (perm(lvloc(block_of(v_x__1.m0.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the list `other->next->next->next` owns points to
      fold acc(PL_node__0(v_x__1.m0.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the list `other->next->next` owns
    }
    assert (v_x__1.m0 != null) ==> (perm(PL_node__0(v_x__1.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the list `other->next->next` owns
    assert (v_x__1.m0 != null) ==> ((v_x__1.m0.m0 != null) ==> (perm(lvloc(block_of(v_x__1.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the list `other->next->next` owns points to
    fold acc(PL_node__0(v_x__1.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the list `other->next` owns
  }
```

Viper lines 318 to 357, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  assert (res.m0 != null) ==> (block_of(res.m0) != block_of(res))      // assert.failed|permission|:18|promises the list `r->head` owns on return, but it may share a block with a block site of the `ensures`|note 12
  if (perm(PL_node__0(res.m0)) < write) {
    assert (res.m0 != null) ==> ((res.m0 == null) || (((res.m0 == loc(block_of(res.m0), offset_of(res.m0))) && (0 <= offset_of(res.m0))) && (offset_of(res.m0) <= len(block_of(res.m0)))))      // assert.failed|internal|:18|returns without owning the whole allocation `r->head` points to, which its contract promises
    assert (res.m0 != null) ==> (!((perm(loc(block_of(res.m0), (-1)).tok) != write) || (!loc(block_of(res.m0), (-1)).tok)))      // assert.failed|permission|:18|returns without owning the whole allocation `r->head` points to, which its contract promises
    assert (res.m0 != null) ==> (offset_of(res.m0) == 0)      // assert.failed|permission|:18|returns without owning the whole allocation `r->head` points to, which its contract promises
    assert (res.m0 != null) ==> (lvloc(block_of(res.m0)) == loc(block_of(res.m0), (-2)))      // assert.failed|internal|:18|the liveness cell of a block is at slot -2
    assert (res.m0 != null) ==> ((len(block_of(res.m0)) == 1) && ((len(member(res.m0, 0)) == 1) && (len(member(res.m0, 1)) == 1)))      // assert.failed|internal|:18|the lengths of a block
    assert (res.m0 != null) ==> (!((perm(res.m0.m0) != write) || (perm(res.m0.d0) != write)))      // assert.failed|permission|:18|returns without owning the whole allocation `r->head` points to, which its contract promises
    assert (res.m0 != null) ==> res.m0.d0      // assert.failed|uninitialized|:18|returns `r->head->next` without a value, but its contract promises the whole allocation with its contents
    assert (res.m0 != null) ==> (res.m0.d0 ==> (((res.m0.m0 == null) || (((res.m0.m0 == loc(block_of(res.m0.m0), offset_of(res.m0.m0))) && (0 <= offset_of(res.m0.m0))) && (offset_of(res.m0.m0) <= len(block_of(res.m0.m0))))) && (((res.m0.m0  ...      // assert.failed|internal|:18|the range of the value under its flag
    assert (res.m0 != null) ==> (!((perm(res.m0.m1) != write) || (perm(res.m0.d1) != write)))      // assert.failed|permission|:18|returns without owning the whole allocation `r->head` points to, which its contract promises
    assert (res.m0 != null) ==> res.m0.d1      // assert.failed|uninitialized|:18|returns `r->head->value` without a value, but its contract promises the whole allocation with its contents
    assert (res.m0 != null) ==> (res.m0.d1 ==> (((-2147483648) <= res.m0.m1) && (res.m0.m1 <= 2147483647)))      // assert.failed|internal|:18|the range of the value under its flag
    if (((res.m0 != null) && (perm(res.m0.m0) > none)) && (res.m0.m0 == null)) {
      fold acc(PL_node__0(null), write)      // fold.failed|internal|:18|internal check: Viper's own fold of the empty list that ends the list `r->head` owns
    }
    if (((((res.m0 != null) && (perm(res.m0.m0) > none)) && res.m0.d0) && (res.m0.m0 != null)) && (perm(PL_node__0(res.m0.m0)) < write)) {
      assert (res.m0.m0 != null) ==> (block_of(res.m0.m0) != block_of(res))      // assert.failed|permission|:18|promises the list `r->head->next` owns on return, but it may share a block with a block site of the `ensures`
      assert (res.m0.m0 != null) ==> ((res.m0.m0 == null) || (((res.m0.m0 == loc(block_of(res.m0.m0), offset_of(res.m0.m0))) && (0 <= offset_of(res.m0.m0))) && (offset_of(res.m0.m0) <= len(block_of(res.m0.m0)))))      // assert.failed|internal|:18|returns without owning the whole allocation `r->head->next` points to, which its contract promises
      assert (res.m0.m0 != null) ==> (!((perm(loc(block_of(res.m0.m0), (-1)).tok) != write) || (!loc(block_of(res.m0.m0), (-1)).tok)))      // assert.failed|permission|:18|returns without owning the whole allocation `r->head->next` points to, which its contract promises
      assert (res.m0.m0 != null) ==> (offset_of(res.m0.m0) == 0)      // assert.failed|permission|:18|returns without owning the whole allocation `r->head->next` points to, which its contract promises
      assert (res.m0.m0 != null) ==> (lvloc(block_of(res.m0.m0)) == loc(block_of(res.m0.m0), (-2)))      // assert.failed|internal|:18|the liveness cell of a block is at slot -2
      assert (res.m0.m0 != null) ==> ((len(block_of(res.m0.m0)) == 1) && ((len(member(res.m0.m0, 0)) == 1) && (len(member(res.m0.m0, 1)) == 1)))      // assert.failed|internal|:18|the lengths of a block
      assert (res.m0.m0 != null) ==> (!((perm(res.m0.m0.m0) != write) || (perm(res.m0.m0.d0) != write)))      // assert.failed|permission|:18|returns without owning the whole allocation `r->head->next` points to, which its contract promises
      assert (res.m0.m0 != null) ==> res.m0.m0.d0      // assert.failed|uninitialized|:18|returns `r->head->next->next` without a value, but its contract promises the whole allocation with its contents
      assert (res.m0.m0 != null) ==> (res.m0.m0.d0 ==> (((res.m0.m0.m0 == null) || (((res.m0.m0.m0 == loc(block_of(res.m0.m0.m0), offset_of(res.m0.m0.m0))) && (0 <= offset_of(res.m0.m0.m0))) && (offset_of(res.m0.m0.m0) <= len(block_of(res.m ...      // assert.failed|internal|:18|the range of the value under its flag
      assert (res.m0.m0 != null) ==> (!((perm(res.m0.m0.m1) != write) || (perm(res.m0.m0.d1) != write)))      // assert.failed|permission|:18|returns without owning the whole allocation `r->head->next` points to, which its contract promises
      assert (res.m0.m0 != null) ==> res.m0.m0.d1      // assert.failed|uninitialized|:18|returns `r->head->next->value` without a value, but its contract promises the whole allocation with its contents
      assert (res.m0.m0 != null) ==> (res.m0.m0.d1 ==> (((-2147483648) <= res.m0.m0.m1) && (res.m0.m0.m1 <= 2147483647)))      // assert.failed|internal|:18|the range of the value under its flag
      if (((res.m0.m0 != null) && (perm(res.m0.m0.m0) > none)) && (res.m0.m0.m0 == null)) {
        fold acc(PL_node__0(null), write)      // fold.failed|internal|:18|internal check: Viper's own fold of the empty list that ends the list `r->head->next` owns
      }
      assert (res.m0.m0 != null) ==> (perm(PL_node__0(res.m0.m0.m0)) >= write)      // assert.failed|permission|:18|`two` returns without holding the list `r->head->next->next` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (res.m0.m0 != null) ==> ((res.m0.m0.m0 != null) ==> (perm(lvloc(block_of(res.m0.m0.m0)).lv) == write))      // assert.failed|permission|:18|`two` returns, but this function does not hold the whole liveness cell of the allocation the list `r->head->next->next` owns points to
      fold acc(PL_node__0(res.m0.m0), write)      // fold.failed|internal|:18|internal check: Viper's own fold of the list `r->head->next` owns
    }
    assert (res.m0 != null) ==> (perm(PL_node__0(res.m0.m0)) >= write)      // assert.failed|permission|:18|`two` returns without holding the list `r->head->next` owns
    assert (res.m0 != null) ==> ((res.m0.m0 != null) ==> (perm(lvloc(block_of(res.m0.m0)).lv) == write))      // assert.failed|permission|:18|`two` returns, but this function does not hold the whole liveness cell of the allocation the list `r->head->next` owns points to
    fold acc(PL_node__0(res.m0), write)      // fold.failed|internal|:18|internal check: Viper's own fold of the list `r->head` owns
  }
```

## list, d = 3: the return  (`rows/list2.c`, `f_three__3`)


Viper lines 471 to 530, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  assert (p_s__0.m0 != null) ==> (block_of(p_s__0.m0) != block_of(p_s__0))      // assert.failed|permission|:33|promises the list `s->head` owns on return, but it may share a block with a block site of the `ensures`|note 22
  if (perm(PL_node__0(p_s__0.m0)) < write) {
    assert (p_s__0.m0 != null) ==> ((p_s__0.m0 == null) || (((p_s__0.m0 == loc(block_of(p_s__0.m0), offset_of(p_s__0.m0))) && (0 <= offset_of(p_s__0.m0))) && (offset_of(p_s__0.m0) <= len(block_of(p_s__0.m0)))))      // assert.failed|internal|:33|returns without owning the whole allocation `s->head` points to, which its contract promises
    assert (p_s__0.m0 != null) ==> (!((perm(loc(block_of(p_s__0.m0), (-1)).tok) != write) || (!loc(block_of(p_s__0.m0), (-1)).tok)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head` points to, which its contract promises
    assert (p_s__0.m0 != null) ==> (offset_of(p_s__0.m0) == 0)      // assert.failed|permission|:33|returns without owning the whole allocation `s->head` points to, which its contract promises
    assert (p_s__0.m0 != null) ==> (lvloc(block_of(p_s__0.m0)) == loc(block_of(p_s__0.m0), (-2)))      // assert.failed|internal|:33|the liveness cell of a block is at slot -2
    assert (p_s__0.m0 != null) ==> ((len(block_of(p_s__0.m0)) == 1) && ((len(member(p_s__0.m0, 0)) == 1) && (len(member(p_s__0.m0, 1)) == 1)))      // assert.failed|internal|:33|the lengths of a block
    assert (p_s__0.m0 != null) ==> (!((perm(p_s__0.m0.m0) != write) || (perm(p_s__0.m0.d0) != write)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head` points to, which its contract promises
    assert (p_s__0.m0 != null) ==> p_s__0.m0.d0      // assert.failed|uninitialized|:33|returns `s->head->next` without a value, but its contract promises the whole allocation with its contents
    assert (p_s__0.m0 != null) ==> (p_s__0.m0.d0 ==> (((p_s__0.m0.m0 == null) || (((p_s__0.m0.m0 == loc(block_of(p_s__0.m0.m0), offset_of(p_s__0.m0.m0))) && (0 <= offset_of(p_s__0.m0.m0))) && (offset_of(p_s__0.m0.m0) <= len(block_of(p_s__0. ...      // assert.failed|internal|:33|the range of the value under its flag
    assert (p_s__0.m0 != null) ==> (!((perm(p_s__0.m0.m1) != write) || (perm(p_s__0.m0.d1) != write)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head` points to, which its contract promises
    assert (p_s__0.m0 != null) ==> p_s__0.m0.d1      // assert.failed|uninitialized|:33|returns `s->head->value` without a value, but its contract promises the whole allocation with its contents
    assert (p_s__0.m0 != null) ==> (p_s__0.m0.d1 ==> (((-2147483648) <= p_s__0.m0.m1) && (p_s__0.m0.m1 <= 2147483647)))      // assert.failed|internal|:33|the range of the value under its flag
    if (((p_s__0.m0 != null) && (perm(p_s__0.m0.m0) > none)) && (p_s__0.m0.m0 == null)) {
      fold acc(PL_node__0(null), write)      // fold.failed|internal|:33|internal check: Viper's own fold of the empty list that ends the list `s->head` owns
    }
    if (((((p_s__0.m0 != null) && (perm(p_s__0.m0.m0) > none)) && p_s__0.m0.d0) && (p_s__0.m0.m0 != null)) && (perm(PL_node__0(p_s__0.m0.m0)) < write)) {
      assert (p_s__0.m0.m0 != null) ==> (block_of(p_s__0.m0.m0) != block_of(p_s__0))      // assert.failed|permission|:33|promises the list `s->head->next` owns on return, but it may share a block with a block site of the `ensures`
      assert (p_s__0.m0.m0 != null) ==> ((p_s__0.m0.m0 == null) || (((p_s__0.m0.m0 == loc(block_of(p_s__0.m0.m0), offset_of(p_s__0.m0.m0))) && (0 <= offset_of(p_s__0.m0.m0))) && (offset_of(p_s__0.m0.m0) <= len(block_of(p_s__0.m0.m0)))))      // assert.failed|internal|:33|returns without owning the whole allocation `s->head->next` points to, which its contract promises
      assert (p_s__0.m0.m0 != null) ==> (!((perm(loc(block_of(p_s__0.m0.m0), (-1)).tok) != write) || (!loc(block_of(p_s__0.m0.m0), (-1)).tok)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head->next` points to, which its contract promises
      assert (p_s__0.m0.m0 != null) ==> (offset_of(p_s__0.m0.m0) == 0)      // assert.failed|permission|:33|returns without owning the whole allocation `s->head->next` points to, which its contract promises
      assert (p_s__0.m0.m0 != null) ==> (lvloc(block_of(p_s__0.m0.m0)) == loc(block_of(p_s__0.m0.m0), (-2)))      // assert.failed|internal|:33|the liveness cell of a block is at slot -2
      assert (p_s__0.m0.m0 != null) ==> ((len(block_of(p_s__0.m0.m0)) == 1) && ((len(member(p_s__0.m0.m0, 0)) == 1) && (len(member(p_s__0.m0.m0, 1)) == 1)))      // assert.failed|internal|:33|the lengths of a block
      assert (p_s__0.m0.m0 != null) ==> (!((perm(p_s__0.m0.m0.m0) != write) || (perm(p_s__0.m0.m0.d0) != write)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head->next` points to, which its contract promises
      assert (p_s__0.m0.m0 != null) ==> p_s__0.m0.m0.d0      // assert.failed|uninitialized|:33|returns `s->head->next->next` without a value, but its contract promises the whole allocation with its contents
      assert (p_s__0.m0.m0 != null) ==> (p_s__0.m0.m0.d0 ==> (((p_s__0.m0.m0.m0 == null) || (((p_s__0.m0.m0.m0 == loc(block_of(p_s__0.m0.m0.m0), offset_of(p_s__0.m0.m0.m0))) && (0 <= offset_of(p_s__0.m0.m0.m0))) && (offset_of(p_s__0.m0.m0.m ...      // assert.failed|internal|:33|the range of the value under its flag
      assert (p_s__0.m0.m0 != null) ==> (!((perm(p_s__0.m0.m0.m1) != write) || (perm(p_s__0.m0.m0.d1) != write)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head->next` points to, which its contract promises
      assert (p_s__0.m0.m0 != null) ==> p_s__0.m0.m0.d1      // assert.failed|uninitialized|:33|returns `s->head->next->value` without a value, but its contract promises the whole allocation with its contents
      assert (p_s__0.m0.m0 != null) ==> (p_s__0.m0.m0.d1 ==> (((-2147483648) <= p_s__0.m0.m0.m1) && (p_s__0.m0.m0.m1 <= 2147483647)))      // assert.failed|internal|:33|the range of the value under its flag
      if (((p_s__0.m0.m0 != null) && (perm(p_s__0.m0.m0.m0) > none)) && (p_s__0.m0.m0.m0 == null)) {
        fold acc(PL_node__0(null), write)      // fold.failed|internal|:33|internal check: Viper's own fold of the empty list that ends the list `s->head->next` owns
      }
      if (((((p_s__0.m0.m0 != null) && (perm(p_s__0.m0.m0.m0) > none)) && p_s__0.m0.m0.d0) && (p_s__0.m0.m0.m0 != null)) && (perm(PL_node__0(p_s__0.m0.m0.m0)) < write)) {
        assert (p_s__0.m0.m0.m0 != null) ==> (block_of(p_s__0.m0.m0.m0) != block_of(p_s__0))      // assert.failed|permission|:33|promises the list `s->head->next->next` owns on return, but it may share a block with a block site of the `ensures`
        assert (p_s__0.m0.m0.m0 != null) ==> ((p_s__0.m0.m0.m0 == null) || (((p_s__0.m0.m0.m0 == loc(block_of(p_s__0.m0.m0.m0), offset_of(p_s__0.m0.m0.m0))) && (0 <= offset_of(p_s__0.m0.m0.m0))) && (offset_of(p_s__0.m0.m0.m0) <= len(block_o ...      // assert.failed|internal|:33|returns without owning the whole allocation `s->head->next->next` points to, which its contract promises
        assert (p_s__0.m0.m0.m0 != null) ==> (!((perm(loc(block_of(p_s__0.m0.m0.m0), (-1)).tok) != write) || (!loc(block_of(p_s__0.m0.m0.m0), (-1)).tok)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head->next->next` points to, which its contract promises
        assert (p_s__0.m0.m0.m0 != null) ==> (offset_of(p_s__0.m0.m0.m0) == 0)      // assert.failed|permission|:33|returns without owning the whole allocation `s->head->next->next` points to, which its contract promises
        assert (p_s__0.m0.m0.m0 != null) ==> (lvloc(block_of(p_s__0.m0.m0.m0)) == loc(block_of(p_s__0.m0.m0.m0), (-2)))      // assert.failed|internal|:33|the liveness cell of a block is at slot -2
        assert (p_s__0.m0.m0.m0 != null) ==> ((len(block_of(p_s__0.m0.m0.m0)) == 1) && ((len(member(p_s__0.m0.m0.m0, 0)) == 1) && (len(member(p_s__0.m0.m0.m0, 1)) == 1)))      // assert.failed|internal|:33|the lengths of a block
        assert (p_s__0.m0.m0.m0 != null) ==> (!((perm(p_s__0.m0.m0.m0.m0) != write) || (perm(p_s__0.m0.m0.m0.d0) != write)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head->next->next` points to, which its contract promises
        assert (p_s__0.m0.m0.m0 != null) ==> p_s__0.m0.m0.m0.d0      // assert.failed|uninitialized|:33|returns `s->head->next->next->next` without a value, but its contract promises the whole allocation with its contents
        assert (p_s__0.m0.m0.m0 != null) ==> (p_s__0.m0.m0.m0.d0 ==> (((p_s__0.m0.m0.m0.m0 == null) || (((p_s__0.m0.m0.m0.m0 == loc(block_of(p_s__0.m0.m0.m0.m0), offset_of(p_s__0.m0.m0.m0.m0))) && (0 <= offset_of(p_s__0.m0.m0.m0.m0))) && (o ...      // assert.failed|internal|:33|the range of the value under its flag
        assert (p_s__0.m0.m0.m0 != null) ==> (!((perm(p_s__0.m0.m0.m0.m1) != write) || (perm(p_s__0.m0.m0.m0.d1) != write)))      // assert.failed|permission|:33|returns without owning the whole allocation `s->head->next->next` points to, which its contract promises
        assert (p_s__0.m0.m0.m0 != null) ==> p_s__0.m0.m0.m0.d1      // assert.failed|uninitialized|:33|returns `s->head->next->next->value` without a value, but its contract promises the whole allocation with its contents
        assert (p_s__0.m0.m0.m0 != null) ==> (p_s__0.m0.m0.m0.d1 ==> (((-2147483648) <= p_s__0.m0.m0.m0.m1) && (p_s__0.m0.m0.m0.m1 <= 2147483647)))      // assert.failed|internal|:33|the range of the value under its flag
        if (((p_s__0.m0.m0.m0 != null) && (perm(p_s__0.m0.m0.m0.m0) > none)) && (p_s__0.m0.m0.m0.m0 == null)) {
          fold acc(PL_node__0(null), write)      // fold.failed|internal|:33|internal check: Viper's own fold of the empty list that ends the list `s->head->next->next` owns
        }
        assert (p_s__0.m0.m0.m0 != null) ==> (perm(PL_node__0(p_s__0.m0.m0.m0.m0)) >= write)      // assert.failed|permission|:33|`three` returns without holding the list `s->head->next->next->next` owns: cerastes folds 3 nodes back here, write `CERASTES_FOLD` for the nodes beyond
        assert (p_s__0.m0.m0.m0 != null) ==> ((p_s__0.m0.m0.m0.m0 != null) ==> (perm(lvloc(block_of(p_s__0.m0.m0.m0.m0)).lv) == write))      // assert.failed|permission|:33|`three` returns, but this function does not hold the whole liveness cell of the allocation the list `s->head->next->next->next` owns points to
        fold acc(PL_node__0(p_s__0.m0.m0.m0), write)      // fold.failed|internal|:33|internal check: Viper's own fold of the list `s->head->next->next` owns
      }
      assert (p_s__0.m0.m0 != null) ==> (perm(PL_node__0(p_s__0.m0.m0.m0)) >= write)      // assert.failed|permission|:33|`three` returns without holding the list `s->head->next->next` owns
      assert (p_s__0.m0.m0 != null) ==> ((p_s__0.m0.m0.m0 != null) ==> (perm(lvloc(block_of(p_s__0.m0.m0.m0)).lv) == write))      // assert.failed|permission|:33|`three` returns, but this function does not hold the whole liveness cell of the allocation the list `s->head->next->next` owns points to
      fold acc(PL_node__0(p_s__0.m0.m0), write)      // fold.failed|internal|:33|internal check: Viper's own fold of the list `s->head->next` owns
    }
    assert (p_s__0.m0 != null) ==> (perm(PL_node__0(p_s__0.m0.m0)) >= write)      // assert.failed|permission|:33|`three` returns without holding the list `s->head->next` owns
    assert (p_s__0.m0 != null) ==> ((p_s__0.m0.m0 != null) ==> (perm(lvloc(block_of(p_s__0.m0.m0)).lv) == write))      // assert.failed|permission|:33|`three` returns, but this function does not hold the whole liveness cell of the allocation the list `s->head->next` owns points to
    fold acc(PL_node__0(p_s__0.m0), write)      // fold.failed|internal|:33|internal check: Viper's own fold of the list `s->head` owns
  }
```

## list, d = 2: a loop entry and back edge  (`rows/list2.c`, `f_loop2__4`)


Viper lines 560 to 597, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  if (perm(PL_node__0(v_h__1)) < write) {
    assert (v_h__1 != null) ==> ((v_h__1 == null) || (((v_h__1 == loc(block_of(v_h__1), offset_of(v_h__1))) && (0 <= offset_of(v_h__1))) && (offset_of(v_h__1) <= len(block_of(v_h__1)))))      // assert.failed|internal|:40|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> (!((perm(loc(block_of(v_h__1), (-1)).tok) != write) || (!loc(block_of(v_h__1), (-1)).tok)))      // assert.failed|permission|:40|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> (offset_of(v_h__1) == 0)      // assert.failed|permission|:40|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> (lvloc(block_of(v_h__1)) == loc(block_of(v_h__1), (-2)))      // assert.failed|internal|:40|the liveness cell of a block is at slot -2
    assert (v_h__1 != null) ==> ((len(block_of(v_h__1)) == 1) && ((len(member(v_h__1, 0)) == 1) && (len(member(v_h__1, 1)) == 1)))      // assert.failed|internal|:40|the lengths of a block
    assert (v_h__1 != null) ==> (!((perm(v_h__1.m0) != write) || (perm(v_h__1.d0) != write)))      // assert.failed|permission|:40|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> v_h__1.d0      // assert.failed|uninitialized|:40|this loop's invariant needs the list `h` owns when the loop begins, while `h->next` has no value
    assert (v_h__1 != null) ==> (v_h__1.d0 ==> (((v_h__1.m0 == null) || (((v_h__1.m0 == loc(block_of(v_h__1.m0), offset_of(v_h__1.m0))) && (0 <= offset_of(v_h__1.m0))) && (offset_of(v_h__1.m0) <= len(block_of(v_h__1.m0))))) && (((v_h__1.m0  ...      // assert.failed|internal|:40|the range of the value under its flag
    assert (v_h__1 != null) ==> (!((perm(v_h__1.m1) != write) || (perm(v_h__1.d1) != write)))      // assert.failed|permission|:40|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> v_h__1.d1      // assert.failed|uninitialized|:40|this loop's invariant needs the list `h` owns when the loop begins, while `h->value` has no value
    assert (v_h__1 != null) ==> (v_h__1.d1 ==> (((-2147483648) <= v_h__1.m1) && (v_h__1.m1 <= 2147483647)))      // assert.failed|internal|:40|the range of the value under its flag
    if (((v_h__1 != null) && (perm(v_h__1.m0) > none)) && (v_h__1.m0 == null)) {
      fold acc(PL_node__0(null), write)      // fold.failed|internal|:40|internal check: Viper's own fold of the empty list that ends the list `h` owns
    }
    if (((((v_h__1 != null) && (perm(v_h__1.m0) > none)) && v_h__1.d0) && (v_h__1.m0 != null)) && (perm(PL_node__0(v_h__1.m0)) < write)) {
      assert (v_h__1.m0 != null) ==> ((v_h__1.m0 == null) || (((v_h__1.m0 == loc(block_of(v_h__1.m0), offset_of(v_h__1.m0))) && (0 <= offset_of(v_h__1.m0))) && (offset_of(v_h__1.m0) <= len(block_of(v_h__1.m0)))))      // assert.failed|internal|:40|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> (!((perm(loc(block_of(v_h__1.m0), (-1)).tok) != write) || (!loc(block_of(v_h__1.m0), (-1)).tok)))      // assert.failed|permission|:40|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> (offset_of(v_h__1.m0) == 0)      // assert.failed|permission|:40|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> (lvloc(block_of(v_h__1.m0)) == loc(block_of(v_h__1.m0), (-2)))      // assert.failed|internal|:40|the liveness cell of a block is at slot -2
      assert (v_h__1.m0 != null) ==> ((len(block_of(v_h__1.m0)) == 1) && ((len(member(v_h__1.m0, 0)) == 1) && (len(member(v_h__1.m0, 1)) == 1)))      // assert.failed|internal|:40|the lengths of a block
      assert (v_h__1.m0 != null) ==> (!((perm(v_h__1.m0.m0) != write) || (perm(v_h__1.m0.d0) != write)))      // assert.failed|permission|:40|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> v_h__1.m0.d0      // assert.failed|uninitialized|:40|this loop's invariant needs the list `h` owns when the loop begins, while `h->next->next` has no value
      assert (v_h__1.m0 != null) ==> (v_h__1.m0.d0 ==> (((v_h__1.m0.m0 == null) || (((v_h__1.m0.m0 == loc(block_of(v_h__1.m0.m0), offset_of(v_h__1.m0.m0))) && (0 <= offset_of(v_h__1.m0.m0))) && (offset_of(v_h__1.m0.m0) <= len(block_of(v_h__ ...      // assert.failed|internal|:40|the range of the value under its flag
      assert (v_h__1.m0 != null) ==> (!((perm(v_h__1.m0.m1) != write) || (perm(v_h__1.m0.d1) != write)))      // assert.failed|permission|:40|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> v_h__1.m0.d1      // assert.failed|uninitialized|:40|this loop's invariant needs the list `h` owns when the loop begins, while `h->next->value` has no value
      assert (v_h__1.m0 != null) ==> (v_h__1.m0.d1 ==> (((-2147483648) <= v_h__1.m0.m1) && (v_h__1.m0.m1 <= 2147483647)))      // assert.failed|internal|:40|the range of the value under its flag
      if (((v_h__1.m0 != null) && (perm(v_h__1.m0.m0) > none)) && (v_h__1.m0.m0 == null)) {
        fold acc(PL_node__0(null), write)      // fold.failed|internal|:40|internal check: Viper's own fold of the empty list that ends the list `h->next` owns
      }
      assert (v_h__1.m0 != null) ==> (perm(PL_node__0(v_h__1.m0.m0)) >= write)      // assert.failed|permission|:40|this loop begins without holding the list `h->next->next` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_h__1.m0 != null) ==> ((v_h__1.m0.m0 != null) ==> (perm(lvloc(block_of(v_h__1.m0.m0)).lv) == write))      // assert.failed|permission|:40|this loop begins, but this function does not hold the whole liveness cell of the allocation the list `h->next->next` owns points to
      fold acc(PL_node__0(v_h__1.m0), write)      // fold.failed|internal|:40|internal check: Viper's own fold of the list `h->next` owns
    }
    assert (v_h__1 != null) ==> (perm(PL_node__0(v_h__1.m0)) >= write)      // assert.failed|permission|:40|this loop begins without holding the list `h->next` owns
    assert (v_h__1 != null) ==> ((v_h__1.m0 != null) ==> (perm(lvloc(block_of(v_h__1.m0)).lv) == write))      // assert.failed|permission|:40|this loop begins, but this function does not hold the whole liveness cell of the allocation the list `h->next` owns points to
    fold acc(PL_node__0(v_h__1), write)      // fold.failed|internal|:40|internal check: Viper's own fold of the list `h` owns
  }
```

Viper lines 617 to 654, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
    if (perm(PL_node__0(v_h__1)) < write) {
      assert (v_h__1 != null) ==> ((v_h__1 == null) || (((v_h__1 == loc(block_of(v_h__1), offset_of(v_h__1))) && (0 <= offset_of(v_h__1))) && (offset_of(v_h__1) <= len(block_of(v_h__1)))))      // assert.failed|internal|:42|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
      assert (v_h__1 != null) ==> (!((perm(loc(block_of(v_h__1), (-1)).tok) != write) || (!loc(block_of(v_h__1), (-1)).tok)))      // assert.failed|permission|:42|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
      assert (v_h__1 != null) ==> (offset_of(v_h__1) == 0)      // assert.failed|permission|:42|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
      assert (v_h__1 != null) ==> (lvloc(block_of(v_h__1)) == loc(block_of(v_h__1), (-2)))      // assert.failed|internal|:42|the liveness cell of a block is at slot -2|note 40
      assert (v_h__1 != null) ==> ((len(block_of(v_h__1)) == 1) && ((len(member(v_h__1, 0)) == 1) && (len(member(v_h__1, 1)) == 1)))      // assert.failed|internal|:42|the lengths of a block|note 40
      assert (v_h__1 != null) ==> (!((perm(v_h__1.m0) != write) || (perm(v_h__1.d0) != write)))      // assert.failed|permission|:42|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
      assert (v_h__1 != null) ==> v_h__1.d0      // assert.failed|uninitialized|:42|this loop's invariant needs the list `h` owns when an iteration ends, while `h->next` has no value|note 40
      assert (v_h__1 != null) ==> (v_h__1.d0 ==> (((v_h__1.m0 == null) || (((v_h__1.m0 == loc(block_of(v_h__1.m0), offset_of(v_h__1.m0))) && (0 <= offset_of(v_h__1.m0))) && (offset_of(v_h__1.m0) <= len(block_of(v_h__1.m0))))) && (((v_h__1.m ...      // assert.failed|internal|:42|the range of the value under its flag|note 40
      assert (v_h__1 != null) ==> (!((perm(v_h__1.m1) != write) || (perm(v_h__1.d1) != write)))      // assert.failed|permission|:42|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
      assert (v_h__1 != null) ==> v_h__1.d1      // assert.failed|uninitialized|:42|this loop's invariant needs the list `h` owns when an iteration ends, while `h->value` has no value|note 40
      assert (v_h__1 != null) ==> (v_h__1.d1 ==> (((-2147483648) <= v_h__1.m1) && (v_h__1.m1 <= 2147483647)))      // assert.failed|internal|:42|the range of the value under its flag|note 40
      if (((v_h__1 != null) && (perm(v_h__1.m0) > none)) && (v_h__1.m0 == null)) {
        fold acc(PL_node__0(null), write)      // fold.failed|internal|:42|internal check: Viper's own fold of the empty list that ends the list `h` owns
      }
      if (((((v_h__1 != null) && (perm(v_h__1.m0) > none)) && v_h__1.d0) && (v_h__1.m0 != null)) && (perm(PL_node__0(v_h__1.m0)) < write)) {
        assert (v_h__1.m0 != null) ==> ((v_h__1.m0 == null) || (((v_h__1.m0 == loc(block_of(v_h__1.m0), offset_of(v_h__1.m0))) && (0 <= offset_of(v_h__1.m0))) && (offset_of(v_h__1.m0) <= len(block_of(v_h__1.m0)))))      // assert.failed|internal|:42|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
        assert (v_h__1.m0 != null) ==> (!((perm(loc(block_of(v_h__1.m0), (-1)).tok) != write) || (!loc(block_of(v_h__1.m0), (-1)).tok)))      // assert.failed|permission|:42|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
        assert (v_h__1.m0 != null) ==> (offset_of(v_h__1.m0) == 0)      // assert.failed|permission|:42|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
        assert (v_h__1.m0 != null) ==> (lvloc(block_of(v_h__1.m0)) == loc(block_of(v_h__1.m0), (-2)))      // assert.failed|internal|:42|the liveness cell of a block is at slot -2|note 40
        assert (v_h__1.m0 != null) ==> ((len(block_of(v_h__1.m0)) == 1) && ((len(member(v_h__1.m0, 0)) == 1) && (len(member(v_h__1.m0, 1)) == 1)))      // assert.failed|internal|:42|the lengths of a block|note 40
        assert (v_h__1.m0 != null) ==> (!((perm(v_h__1.m0.m0) != write) || (perm(v_h__1.m0.d0) != write)))      // assert.failed|permission|:42|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
        assert (v_h__1.m0 != null) ==> v_h__1.m0.d0      // assert.failed|uninitialized|:42|this loop's invariant needs the list `h` owns when an iteration ends, while `h->next->next` has no value|note 40
        assert (v_h__1.m0 != null) ==> (v_h__1.m0.d0 ==> (((v_h__1.m0.m0 == null) || (((v_h__1.m0.m0 == loc(block_of(v_h__1.m0.m0), offset_of(v_h__1.m0.m0))) && (0 <= offset_of(v_h__1.m0.m0))) && (offset_of(v_h__1.m0.m0) <= len(block_of(v_h ...      // assert.failed|internal|:42|the range of the value under its flag|note 40
        assert (v_h__1.m0 != null) ==> (!((perm(v_h__1.m0.m1) != write) || (perm(v_h__1.m0.d1) != write)))      // assert.failed|permission|:42|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 40
        assert (v_h__1.m0 != null) ==> v_h__1.m0.d1      // assert.failed|uninitialized|:42|this loop's invariant needs the list `h` owns when an iteration ends, while `h->next->value` has no value|note 40
        assert (v_h__1.m0 != null) ==> (v_h__1.m0.d1 ==> (((-2147483648) <= v_h__1.m0.m1) && (v_h__1.m0.m1 <= 2147483647)))      // assert.failed|internal|:42|the range of the value under its flag|note 40
        if (((v_h__1.m0 != null) && (perm(v_h__1.m0.m0) > none)) && (v_h__1.m0.m0 == null)) {
          fold acc(PL_node__0(null), write)      // fold.failed|internal|:42|internal check: Viper's own fold of the empty list that ends the list `h->next` owns
        }
        assert (v_h__1.m0 != null) ==> (perm(PL_node__0(v_h__1.m0.m0)) >= write)      // assert.failed|permission|:42|an iteration of this loop ends without holding the list `h->next->next` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond|note 40
        assert (v_h__1.m0 != null) ==> ((v_h__1.m0.m0 != null) ==> (perm(lvloc(block_of(v_h__1.m0.m0)).lv) == write))      // assert.failed|permission|:42|an iteration of this loop ends, but this function does not hold the whole liveness cell of the allocation the list `h->next->next` owns points to|note 40
        fold acc(PL_node__0(v_h__1.m0), write)      // fold.failed|internal|:42|internal check: Viper's own fold of the list `h->next` owns
      }
      assert (v_h__1 != null) ==> (perm(PL_node__0(v_h__1.m0)) >= write)      // assert.failed|permission|:42|an iteration of this loop ends without holding the list `h->next` owns|note 40
      assert (v_h__1 != null) ==> ((v_h__1.m0 != null) ==> (perm(lvloc(block_of(v_h__1.m0)).lv) == write))      // assert.failed|permission|:42|an iteration of this loop ends, but this function does not hold the whole liveness cell of the allocation the list `h->next` owns points to|note 40
      fold acc(PL_node__0(v_h__1), write)      // fold.failed|internal|:42|internal check: Viper's own fold of the list `h` owns
    }
```

Viper lines 659 to 697, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  }
  if (perm(PL_node__0(v_h__1)) < write) {
    assert (v_h__1 != null) ==> ((v_h__1 == null) || (((v_h__1 == loc(block_of(v_h__1), offset_of(v_h__1))) && (0 <= offset_of(v_h__1))) && (offset_of(v_h__1) <= len(block_of(v_h__1)))))      // assert.failed|internal|:43|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> (!((perm(loc(block_of(v_h__1), (-1)).tok) != write) || (!loc(block_of(v_h__1), (-1)).tok)))      // assert.failed|permission|:43|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> (offset_of(v_h__1) == 0)      // assert.failed|permission|:43|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> (lvloc(block_of(v_h__1)) == loc(block_of(v_h__1), (-2)))      // assert.failed|internal|:43|the liveness cell of a block is at slot -2
    assert (v_h__1 != null) ==> ((len(block_of(v_h__1)) == 1) && ((len(member(v_h__1, 0)) == 1) && (len(member(v_h__1, 1)) == 1)))      // assert.failed|internal|:43|the lengths of a block
    assert (v_h__1 != null) ==> (!((perm(v_h__1.m0) != write) || (perm(v_h__1.d0) != write)))      // assert.failed|permission|:43|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> v_h__1.d0      // assert.failed|uninitialized|:43|this loop's invariant needs the list `h` owns when the loop begins, while `h->next` has no value
    assert (v_h__1 != null) ==> (v_h__1.d0 ==> (((v_h__1.m0 == null) || (((v_h__1.m0 == loc(block_of(v_h__1.m0), offset_of(v_h__1.m0))) && (0 <= offset_of(v_h__1.m0))) && (offset_of(v_h__1.m0) <= len(block_of(v_h__1.m0))))) && (((v_h__1.m0  ...      // assert.failed|internal|:43|the range of the value under its flag
    assert (v_h__1 != null) ==> (!((perm(v_h__1.m1) != write) || (perm(v_h__1.d1) != write)))      // assert.failed|permission|:43|this loop begins without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
    assert (v_h__1 != null) ==> v_h__1.d1      // assert.failed|uninitialized|:43|this loop's invariant needs the list `h` owns when the loop begins, while `h->value` has no value
    assert (v_h__1 != null) ==> (v_h__1.d1 ==> (((-2147483648) <= v_h__1.m1) && (v_h__1.m1 <= 2147483647)))      // assert.failed|internal|:43|the range of the value under its flag
    if (((v_h__1 != null) && (perm(v_h__1.m0) > none)) && (v_h__1.m0 == null)) {
      fold acc(PL_node__0(null), write)      // fold.failed|internal|:43|internal check: Viper's own fold of the empty list that ends the list `h` owns
    }
    if (((((v_h__1 != null) && (perm(v_h__1.m0) > none)) && v_h__1.d0) && (v_h__1.m0 != null)) && (perm(PL_node__0(v_h__1.m0)) < write)) {
      assert (v_h__1.m0 != null) ==> ((v_h__1.m0 == null) || (((v_h__1.m0 == loc(block_of(v_h__1.m0), offset_of(v_h__1.m0))) && (0 <= offset_of(v_h__1.m0))) && (offset_of(v_h__1.m0) <= len(block_of(v_h__1.m0)))))      // assert.failed|internal|:43|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> (!((perm(loc(block_of(v_h__1.m0), (-1)).tok) != write) || (!loc(block_of(v_h__1.m0), (-1)).tok)))      // assert.failed|permission|:43|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> (offset_of(v_h__1.m0) == 0)      // assert.failed|permission|:43|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> (lvloc(block_of(v_h__1.m0)) == loc(block_of(v_h__1.m0), (-2)))      // assert.failed|internal|:43|the liveness cell of a block is at slot -2
      assert (v_h__1.m0 != null) ==> ((len(block_of(v_h__1.m0)) == 1) && ((len(member(v_h__1.m0, 0)) == 1) && (len(member(v_h__1.m0, 1)) == 1)))      // assert.failed|internal|:43|the lengths of a block
      assert (v_h__1.m0 != null) ==> (!((perm(v_h__1.m0.m0) != write) || (perm(v_h__1.m0.d0) != write)))      // assert.failed|permission|:43|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> v_h__1.m0.d0      // assert.failed|uninitialized|:43|this loop's invariant needs the list `h` owns when the loop begins, while `h->next->next` has no value
      assert (v_h__1.m0 != null) ==> (v_h__1.m0.d0 ==> (((v_h__1.m0.m0 == null) || (((v_h__1.m0.m0 == loc(block_of(v_h__1.m0.m0), offset_of(v_h__1.m0.m0))) && (0 <= offset_of(v_h__1.m0.m0))) && (offset_of(v_h__1.m0.m0) <= len(block_of(v_h__ ...      // assert.failed|internal|:43|the range of the value under its flag
      assert (v_h__1.m0 != null) ==> (!((perm(v_h__1.m0.m1) != write) || (perm(v_h__1.m0.d1) != write)))      // assert.failed|permission|:43|this loop begins without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand
      assert (v_h__1.m0 != null) ==> v_h__1.m0.d1      // assert.failed|uninitialized|:43|this loop's invariant needs the list `h` owns when the loop begins, while `h->next->value` has no value
      assert (v_h__1.m0 != null) ==> (v_h__1.m0.d1 ==> (((-2147483648) <= v_h__1.m0.m1) && (v_h__1.m0.m1 <= 2147483647)))      // assert.failed|internal|:43|the range of the value under its flag
      if (((v_h__1.m0 != null) && (perm(v_h__1.m0.m0) > none)) && (v_h__1.m0.m0 == null)) {
        fold acc(PL_node__0(null), write)      // fold.failed|internal|:43|internal check: Viper's own fold of the empty list that ends the list `h->next` owns
      }
      assert (v_h__1.m0 != null) ==> (perm(PL_node__0(v_h__1.m0.m0)) >= write)      // assert.failed|permission|:43|this loop begins without holding the list `h->next->next` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_h__1.m0 != null) ==> ((v_h__1.m0.m0 != null) ==> (perm(lvloc(block_of(v_h__1.m0.m0)).lv) == write))      // assert.failed|permission|:43|this loop begins, but this function does not hold the whole liveness cell of the allocation the list `h->next->next` owns points to
      fold acc(PL_node__0(v_h__1.m0), write)      // fold.failed|internal|:43|internal check: Viper's own fold of the list `h->next` owns
    }
    assert (v_h__1 != null) ==> (perm(PL_node__0(v_h__1.m0)) >= write)      // assert.failed|permission|:43|this loop begins without holding the list `h->next` owns
    assert (v_h__1 != null) ==> ((v_h__1.m0 != null) ==> (perm(lvloc(block_of(v_h__1.m0)).lv) == write))      // assert.failed|permission|:43|this loop begins, but this function does not hold the whole liveness cell of the allocation the list `h->next` owns points to
    fold acc(PL_node__0(v_h__1), write)      // fold.failed|internal|:43|internal check: Viper's own fold of the list `h` owns
  }
```

Viper lines 735 to 772, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
    if (perm(PL_node__0(v_h__1)) < write) {
      assert (v_h__1 != null) ==> ((v_h__1 == null) || (((v_h__1 == loc(block_of(v_h__1), offset_of(v_h__1))) && (0 <= offset_of(v_h__1))) && (offset_of(v_h__1) <= len(block_of(v_h__1)))))      // assert.failed|internal|:44|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
      assert (v_h__1 != null) ==> (!((perm(loc(block_of(v_h__1), (-1)).tok) != write) || (!loc(block_of(v_h__1), (-1)).tok)))      // assert.failed|permission|:44|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
      assert (v_h__1 != null) ==> (offset_of(v_h__1) == 0)      // assert.failed|permission|:44|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
      assert (v_h__1 != null) ==> (lvloc(block_of(v_h__1)) == loc(block_of(v_h__1), (-2)))      // assert.failed|internal|:44|the liveness cell of a block is at slot -2|note 43
      assert (v_h__1 != null) ==> ((len(block_of(v_h__1)) == 1) && ((len(member(v_h__1, 0)) == 1) && (len(member(v_h__1, 1)) == 1)))      // assert.failed|internal|:44|the lengths of a block|note 43
      assert (v_h__1 != null) ==> (!((perm(v_h__1.m0) != write) || (perm(v_h__1.d0) != write)))      // assert.failed|permission|:44|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
      assert (v_h__1 != null) ==> v_h__1.d0      // assert.failed|uninitialized|:44|this loop's invariant needs the list `h` owns when an iteration ends, while `h->next` has no value|note 43
      assert (v_h__1 != null) ==> (v_h__1.d0 ==> (((v_h__1.m0 == null) || (((v_h__1.m0 == loc(block_of(v_h__1.m0), offset_of(v_h__1.m0))) && (0 <= offset_of(v_h__1.m0))) && (offset_of(v_h__1.m0) <= len(block_of(v_h__1.m0))))) && (((v_h__1.m ...      // assert.failed|internal|:44|the range of the value under its flag|note 43
      assert (v_h__1 != null) ==> (!((perm(v_h__1.m1) != write) || (perm(v_h__1.d1) != write)))      // assert.failed|permission|:44|an iteration of this loop ends without owning the whole allocation `h` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
      assert (v_h__1 != null) ==> v_h__1.d1      // assert.failed|uninitialized|:44|this loop's invariant needs the list `h` owns when an iteration ends, while `h->value` has no value|note 43
      assert (v_h__1 != null) ==> (v_h__1.d1 ==> (((-2147483648) <= v_h__1.m1) && (v_h__1.m1 <= 2147483647)))      // assert.failed|internal|:44|the range of the value under its flag|note 43
      if (((v_h__1 != null) && (perm(v_h__1.m0) > none)) && (v_h__1.m0 == null)) {
        fold acc(PL_node__0(null), write)      // fold.failed|internal|:44|internal check: Viper's own fold of the empty list that ends the list `h` owns
      }
      if (((((v_h__1 != null) && (perm(v_h__1.m0) > none)) && v_h__1.d0) && (v_h__1.m0 != null)) && (perm(PL_node__0(v_h__1.m0)) < write)) {
        assert (v_h__1.m0 != null) ==> ((v_h__1.m0 == null) || (((v_h__1.m0 == loc(block_of(v_h__1.m0), offset_of(v_h__1.m0))) && (0 <= offset_of(v_h__1.m0))) && (offset_of(v_h__1.m0) <= len(block_of(v_h__1.m0)))))      // assert.failed|internal|:44|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
        assert (v_h__1.m0 != null) ==> (!((perm(loc(block_of(v_h__1.m0), (-1)).tok) != write) || (!loc(block_of(v_h__1.m0), (-1)).tok)))      // assert.failed|permission|:44|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
        assert (v_h__1.m0 != null) ==> (offset_of(v_h__1.m0) == 0)      // assert.failed|permission|:44|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
        assert (v_h__1.m0 != null) ==> (lvloc(block_of(v_h__1.m0)) == loc(block_of(v_h__1.m0), (-2)))      // assert.failed|internal|:44|the liveness cell of a block is at slot -2|note 43
        assert (v_h__1.m0 != null) ==> ((len(block_of(v_h__1.m0)) == 1) && ((len(member(v_h__1.m0, 0)) == 1) && (len(member(v_h__1.m0, 1)) == 1)))      // assert.failed|internal|:44|the lengths of a block|note 43
        assert (v_h__1.m0 != null) ==> (!((perm(v_h__1.m0.m0) != write) || (perm(v_h__1.m0.d0) != write)))      // assert.failed|permission|:44|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
        assert (v_h__1.m0 != null) ==> v_h__1.m0.d0      // assert.failed|uninitialized|:44|this loop's invariant needs the list `h` owns when an iteration ends, while `h->next->next` has no value|note 43
        assert (v_h__1.m0 != null) ==> (v_h__1.m0.d0 ==> (((v_h__1.m0.m0 == null) || (((v_h__1.m0.m0 == loc(block_of(v_h__1.m0.m0), offset_of(v_h__1.m0.m0))) && (0 <= offset_of(v_h__1.m0.m0))) && (offset_of(v_h__1.m0.m0) <= len(block_of(v_h ...      // assert.failed|internal|:44|the range of the value under its flag|note 43
        assert (v_h__1.m0 != null) ==> (!((perm(v_h__1.m0.m1) != write) || (perm(v_h__1.m0.d1) != write)))      // assert.failed|permission|:44|an iteration of this loop ends without owning the whole allocation `h->next` points to: the loop's invariant needs the list `h` owns, and cerastes folds the open nodes back on demand|note 43
        assert (v_h__1.m0 != null) ==> v_h__1.m0.d1      // assert.failed|uninitialized|:44|this loop's invariant needs the list `h` owns when an iteration ends, while `h->next->value` has no value|note 43
        assert (v_h__1.m0 != null) ==> (v_h__1.m0.d1 ==> (((-2147483648) <= v_h__1.m0.m1) && (v_h__1.m0.m1 <= 2147483647)))      // assert.failed|internal|:44|the range of the value under its flag|note 43
        if (((v_h__1.m0 != null) && (perm(v_h__1.m0.m0) > none)) && (v_h__1.m0.m0 == null)) {
          fold acc(PL_node__0(null), write)      // fold.failed|internal|:44|internal check: Viper's own fold of the empty list that ends the list `h->next` owns
        }
        assert (v_h__1.m0 != null) ==> (perm(PL_node__0(v_h__1.m0.m0)) >= write)      // assert.failed|permission|:44|an iteration of this loop ends without holding the list `h->next->next` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond|note 43
        assert (v_h__1.m0 != null) ==> ((v_h__1.m0.m0 != null) ==> (perm(lvloc(block_of(v_h__1.m0.m0)).lv) == write))      // assert.failed|permission|:44|an iteration of this loop ends, but this function does not hold the whole liveness cell of the allocation the list `h->next->next` owns points to|note 43
        fold acc(PL_node__0(v_h__1.m0), write)      // fold.failed|internal|:44|internal check: Viper's own fold of the list `h->next` owns
      }
      assert (v_h__1 != null) ==> (perm(PL_node__0(v_h__1.m0)) >= write)      // assert.failed|permission|:44|an iteration of this loop ends without holding the list `h->next` owns|note 43
      assert (v_h__1 != null) ==> ((v_h__1.m0 != null) ==> (perm(lvloc(block_of(v_h__1.m0)).lv) == write))      // assert.failed|permission|:44|an iteration of this loop ends, but this function does not hold the whole liveness cell of the allocation the list `h->next` owns points to|note 43
      fold acc(PL_node__0(v_h__1), write)      // fold.failed|internal|:44|internal check: Viper's own fold of the list `h` owns
    }
```

## tree, d = 2: a call with block sites, and the return  (`rows/tree2.c`, `f_two__2`)


Viper lines 256 to 349, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  assert (v_s__0.m0 != null) ==> (block_of(v_s__0.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `s->root` owns, but it may share a block with a block site of its `requires`
  assert (v_s__0.m0 != null) ==> (block_of(v_s__0.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `s->root` owns, but it may share a block with a block site of its `requires`
  assert (v_x__1.m0 != null) ==> (block_of(v_x__1.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `other->left` owns, but it may share a block with a block site of its `requires`
  assert (v_x__1.m0 != null) ==> (block_of(v_x__1.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `other->left` owns, but it may share a block with a block site of its `requires`
  assert (v_x__1.m1 != null) ==> (block_of(v_x__1.m1) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `other->right` owns, but it may share a block with a block site of its `requires`
  assert (v_x__1.m1 != null) ==> (block_of(v_x__1.m1) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `other->right` owns, but it may share a block with a block site of its `requires`
  if (perm(PL_tree__0(v_s__0.m0)) < write) {
    assert (v_s__0.m0 != null) ==> ((v_s__0.m0 == null) || (((v_s__0.m0 == loc(block_of(v_s__0.m0), offset_of(v_s__0.m0))) && (0 <= offset_of(v_s__0.m0))) && (offset_of(v_s__0.m0) <= len(block_of(v_s__0.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `s->root` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> (!((perm(loc(block_of(v_s__0.m0), (-1)).tok) != write) || (!loc(block_of(v_s__0.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> (offset_of(v_s__0.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> (lvloc(block_of(v_s__0.m0)) == loc(block_of(v_s__0.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
    assert (v_s__0.m0 != null) ==> ((len(block_of(v_s__0.m0)) == 1) && (((len(member(v_s__0.m0, 0)) == 1) && (len(member(v_s__0.m0, 1)) == 1)) && (len(member(v_s__0.m0, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
    assert (v_s__0.m0 != null) ==> (!((perm(v_s__0.m0.m0) != write) || (perm(v_s__0.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> v_s__0.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->left` has no value
    assert (v_s__0.m0 != null) ==> (v_s__0.m0.d0 ==> (((v_s__0.m0.m0 == null) || (((v_s__0.m0.m0 == loc(block_of(v_s__0.m0.m0), offset_of(v_s__0.m0.m0))) && (0 <= offset_of(v_s__0.m0.m0))) && (offset_of(v_s__0.m0.m0) <= len(block_of(v_s__0. ...      // assert.failed|internal|:16|the range of the value under its flag
    assert (v_s__0.m0 != null) ==> (!((perm(v_s__0.m0.m1) != write) || (perm(v_s__0.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> v_s__0.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->right` has no value
    assert (v_s__0.m0 != null) ==> (v_s__0.m0.d1 ==> (((v_s__0.m0.m1 == null) || (((v_s__0.m0.m1 == loc(block_of(v_s__0.m0.m1), offset_of(v_s__0.m0.m1))) && (0 <= offset_of(v_s__0.m0.m1))) && (offset_of(v_s__0.m0.m1) <= len(block_of(v_s__0. ...      // assert.failed|internal|:16|the range of the value under its flag
    assert (v_s__0.m0 != null) ==> (!((perm(v_s__0.m0.m2) != write) || (perm(v_s__0.m0.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
    assert (v_s__0.m0 != null) ==> v_s__0.m0.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->value` has no value
    assert (v_s__0.m0 != null) ==> (v_s__0.m0.d2 ==> (((-2147483648) <= v_s__0.m0.m2) && (v_s__0.m0.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
    if (((v_s__0.m0 != null) && (perm(v_s__0.m0.m0) > none)) && (v_s__0.m0.m0 == null)) {
      fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `s->root` owns
    }
    if (((((v_s__0.m0 != null) && (perm(v_s__0.m0.m0) > none)) && v_s__0.m0.d0) && (v_s__0.m0.m0 != null)) && (perm(PL_tree__0(v_s__0.m0.m0)) < write)) {
      assert (v_s__0.m0.m0 != null) ==> (block_of(v_s__0.m0.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `s->root->left` owns, but it may share a block with a block site of its `requires`
      assert (v_s__0.m0.m0 != null) ==> (block_of(v_s__0.m0.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `s->root->left` owns, but it may share a block with a block site of its `requires`
      assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0 == null) || (((v_s__0.m0.m0 == loc(block_of(v_s__0.m0.m0), offset_of(v_s__0.m0.m0))) && (0 <= offset_of(v_s__0.m0.m0))) && (offset_of(v_s__0.m0.m0) <= len(block_of(v_s__0.m0.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `s->root->left` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> (!((perm(loc(block_of(v_s__0.m0.m0), (-1)).tok) != write) || (!loc(block_of(v_s__0.m0.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->left` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> (offset_of(v_s__0.m0.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->left` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> (lvloc(block_of(v_s__0.m0.m0)) == loc(block_of(v_s__0.m0.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
      assert (v_s__0.m0.m0 != null) ==> ((len(block_of(v_s__0.m0.m0)) == 1) && (((len(member(v_s__0.m0.m0, 0)) == 1) && (len(member(v_s__0.m0.m0, 1)) == 1)) && (len(member(v_s__0.m0.m0, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
      assert (v_s__0.m0.m0 != null) ==> (!((perm(v_s__0.m0.m0.m0) != write) || (perm(v_s__0.m0.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->left` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> v_s__0.m0.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->left->left` has no value
      assert (v_s__0.m0.m0 != null) ==> (v_s__0.m0.m0.d0 ==> (((v_s__0.m0.m0.m0 == null) || (((v_s__0.m0.m0.m0 == loc(block_of(v_s__0.m0.m0.m0), offset_of(v_s__0.m0.m0.m0))) && (0 <= offset_of(v_s__0.m0.m0.m0))) && (offset_of(v_s__0.m0.m0.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_s__0.m0.m0 != null) ==> (!((perm(v_s__0.m0.m0.m1) != write) || (perm(v_s__0.m0.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->left` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> v_s__0.m0.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->left->right` has no value
      assert (v_s__0.m0.m0 != null) ==> (v_s__0.m0.m0.d1 ==> (((v_s__0.m0.m0.m1 == null) || (((v_s__0.m0.m0.m1 == loc(block_of(v_s__0.m0.m0.m1), offset_of(v_s__0.m0.m0.m1))) && (0 <= offset_of(v_s__0.m0.m0.m1))) && (offset_of(v_s__0.m0.m0.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_s__0.m0.m0 != null) ==> (!((perm(v_s__0.m0.m0.m2) != write) || (perm(v_s__0.m0.m0.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->left` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m0 != null) ==> v_s__0.m0.m0.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->left->value` has no value
      assert (v_s__0.m0.m0 != null) ==> (v_s__0.m0.m0.d2 ==> (((-2147483648) <= v_s__0.m0.m0.m2) && (v_s__0.m0.m0.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
      if (((v_s__0.m0.m0 != null) && (perm(v_s__0.m0.m0.m0) > none)) && (v_s__0.m0.m0.m0 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `s->root->left` owns
      }
      assert (v_s__0.m0.m0 != null) ==> (perm(PL_tree__0(v_s__0.m0.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `s->root->left->left` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m0 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `s->root->left->left` owns points to
      if (((v_s__0.m0.m0 != null) && (perm(v_s__0.m0.m0.m1) > none)) && (v_s__0.m0.m0.m1 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `s->root->left` owns
      }
      assert (v_s__0.m0.m0 != null) ==> (perm(PL_tree__0(v_s__0.m0.m0.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `s->root->left->right` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m0.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `s->root->left->right` owns points to
      assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m0 == null) || (v_s__0.m0.m0.m0 != v_s__0.m0.m0.m1))      // assert.failed|permission|:16|calls `take` while `s->root->left->left` and `s->root->left->right` point to the same node
      fold acc(PL_tree__0(v_s__0.m0.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `s->root->left` owns
    }
    if (((v_s__0.m0 != null) && (perm(v_s__0.m0.m1) > none)) && (v_s__0.m0.m1 == null)) {
      fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `s->root` owns
    }
    if (((((v_s__0.m0 != null) && (perm(v_s__0.m0.m1) > none)) && v_s__0.m0.d1) && (v_s__0.m0.m1 != null)) && (perm(PL_tree__0(v_s__0.m0.m1)) < write)) {
      assert (v_s__0.m0.m1 != null) ==> (block_of(v_s__0.m0.m1) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `s->root->right` owns, but it may share a block with a block site of its `requires`
      assert (v_s__0.m0.m1 != null) ==> (block_of(v_s__0.m0.m1) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `s->root->right` owns, but it may share a block with a block site of its `requires`
      assert (v_s__0.m0.m1 != null) ==> ((v_s__0.m0.m1 == null) || (((v_s__0.m0.m1 == loc(block_of(v_s__0.m0.m1), offset_of(v_s__0.m0.m1))) && (0 <= offset_of(v_s__0.m0.m1))) && (offset_of(v_s__0.m0.m1) <= len(block_of(v_s__0.m0.m1)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `s->root->right` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m1 != null) ==> (!((perm(loc(block_of(v_s__0.m0.m1), (-1)).tok) != write) || (!loc(block_of(v_s__0.m0.m1), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->right` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m1 != null) ==> (offset_of(v_s__0.m0.m1) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->right` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m1 != null) ==> (lvloc(block_of(v_s__0.m0.m1)) == loc(block_of(v_s__0.m0.m1), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
      assert (v_s__0.m0.m1 != null) ==> ((len(block_of(v_s__0.m0.m1)) == 1) && (((len(member(v_s__0.m0.m1, 0)) == 1) && (len(member(v_s__0.m0.m1, 1)) == 1)) && (len(member(v_s__0.m0.m1, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
      assert (v_s__0.m0.m1 != null) ==> (!((perm(v_s__0.m0.m1.m0) != write) || (perm(v_s__0.m0.m1.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->right` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m1 != null) ==> v_s__0.m0.m1.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->right->left` has no value
      assert (v_s__0.m0.m1 != null) ==> (v_s__0.m0.m1.d0 ==> (((v_s__0.m0.m1.m0 == null) || (((v_s__0.m0.m1.m0 == loc(block_of(v_s__0.m0.m1.m0), offset_of(v_s__0.m0.m1.m0))) && (0 <= offset_of(v_s__0.m0.m1.m0))) && (offset_of(v_s__0.m0.m1.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_s__0.m0.m1 != null) ==> (!((perm(v_s__0.m0.m1.m1) != write) || (perm(v_s__0.m0.m1.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->right` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m1 != null) ==> v_s__0.m0.m1.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->right->right` has no value
      assert (v_s__0.m0.m1 != null) ==> (v_s__0.m0.m1.d1 ==> (((v_s__0.m0.m1.m1 == null) || (((v_s__0.m0.m1.m1 == loc(block_of(v_s__0.m0.m1.m1), offset_of(v_s__0.m0.m1.m1))) && (0 <= offset_of(v_s__0.m0.m1.m1))) && (offset_of(v_s__0.m0.m1.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_s__0.m0.m1 != null) ==> (!((perm(v_s__0.m0.m1.m2) != write) || (perm(v_s__0.m0.m1.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `s->root->right` points to: `take` needs the tree `s->root` owns, and cerastes folds the open nodes back on demand
      assert (v_s__0.m0.m1 != null) ==> v_s__0.m0.m1.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `s->root` owns, while `s->root->right->value` has no value
      assert (v_s__0.m0.m1 != null) ==> (v_s__0.m0.m1.d2 ==> (((-2147483648) <= v_s__0.m0.m1.m2) && (v_s__0.m0.m1.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
      if (((v_s__0.m0.m1 != null) && (perm(v_s__0.m0.m1.m0) > none)) && (v_s__0.m0.m1.m0 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `s->root->right` owns
      }
      assert (v_s__0.m0.m1 != null) ==> (perm(PL_tree__0(v_s__0.m0.m1.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `s->root->right->left` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_s__0.m0.m1 != null) ==> ((v_s__0.m0.m1.m0 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m1.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `s->root->right->left` owns points to
      if (((v_s__0.m0.m1 != null) && (perm(v_s__0.m0.m1.m1) > none)) && (v_s__0.m0.m1.m1 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `s->root->right` owns
      }
      assert (v_s__0.m0.m1 != null) ==> (perm(PL_tree__0(v_s__0.m0.m1.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `s->root->right->right` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_s__0.m0.m1 != null) ==> ((v_s__0.m0.m1.m1 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m1.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `s->root->right->right` owns points to
      assert (v_s__0.m0.m1 != null) ==> ((v_s__0.m0.m1.m0 == null) || (v_s__0.m0.m1.m0 != v_s__0.m0.m1.m1))      // assert.failed|permission|:16|calls `take` while `s->root->right->left` and `s->root->right->right` point to the same node
      fold acc(PL_tree__0(v_s__0.m0.m1), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `s->root->right` owns
    }
    assert (v_s__0.m0 != null) ==> (perm(PL_tree__0(v_s__0.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `s->root->left` owns
    assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m0 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `s->root->left` owns points to
    assert (v_s__0.m0 != null) ==> (perm(PL_tree__0(v_s__0.m0.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `s->root->right` owns
    assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m1 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `s->root->right` owns points to
    assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m0 == null) || (v_s__0.m0.m0 != v_s__0.m0.m1))      // assert.failed|permission|:16|calls `take` while `s->root->left` and `s->root->right` point to the same node
    fold acc(PL_tree__0(v_s__0.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `s->root` owns
  }
```

Viper lines 349 to 440, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  }
  if (v_x__1.m0 == null) {
    fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that stands for the tree `other->left` owns
  }
  if (perm(PL_tree__0(v_x__1.m0)) < write) {
    assert (v_x__1.m0 != null) ==> ((v_x__1.m0 == null) || (((v_x__1.m0 == loc(block_of(v_x__1.m0), offset_of(v_x__1.m0))) && (0 <= offset_of(v_x__1.m0))) && (offset_of(v_x__1.m0) <= len(block_of(v_x__1.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `other->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> (!((perm(loc(block_of(v_x__1.m0), (-1)).tok) != write) || (!loc(block_of(v_x__1.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> (offset_of(v_x__1.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> (lvloc(block_of(v_x__1.m0)) == loc(block_of(v_x__1.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
    assert (v_x__1.m0 != null) ==> ((len(block_of(v_x__1.m0)) == 1) && (((len(member(v_x__1.m0, 0)) == 1) && (len(member(v_x__1.m0, 1)) == 1)) && (len(member(v_x__1.m0, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
    assert (v_x__1.m0 != null) ==> (!((perm(v_x__1.m0.m0) != write) || (perm(v_x__1.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> v_x__1.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->left` has no value
    assert (v_x__1.m0 != null) ==> (v_x__1.m0.d0 ==> (((v_x__1.m0.m0 == null) || (((v_x__1.m0.m0 == loc(block_of(v_x__1.m0.m0), offset_of(v_x__1.m0.m0))) && (0 <= offset_of(v_x__1.m0.m0))) && (offset_of(v_x__1.m0.m0) <= len(block_of(v_x__1. ...      // assert.failed|internal|:16|the range of the value under its flag
    assert (v_x__1.m0 != null) ==> (!((perm(v_x__1.m0.m1) != write) || (perm(v_x__1.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> v_x__1.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->right` has no value
    assert (v_x__1.m0 != null) ==> (v_x__1.m0.d1 ==> (((v_x__1.m0.m1 == null) || (((v_x__1.m0.m1 == loc(block_of(v_x__1.m0.m1), offset_of(v_x__1.m0.m1))) && (0 <= offset_of(v_x__1.m0.m1))) && (offset_of(v_x__1.m0.m1) <= len(block_of(v_x__1. ...      // assert.failed|internal|:16|the range of the value under its flag
    assert (v_x__1.m0 != null) ==> (!((perm(v_x__1.m0.m2) != write) || (perm(v_x__1.m0.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m0 != null) ==> v_x__1.m0.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->value` has no value
    assert (v_x__1.m0 != null) ==> (v_x__1.m0.d2 ==> (((-2147483648) <= v_x__1.m0.m2) && (v_x__1.m0.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
    if (((v_x__1.m0 != null) && (perm(v_x__1.m0.m0) > none)) && (v_x__1.m0.m0 == null)) {
      fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->left` owns
    }
    if (((((v_x__1.m0 != null) && (perm(v_x__1.m0.m0) > none)) && v_x__1.m0.d0) && (v_x__1.m0.m0 != null)) && (perm(PL_tree__0(v_x__1.m0.m0)) < write)) {
      assert (v_x__1.m0.m0 != null) ==> (block_of(v_x__1.m0.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `other->left->left` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m0.m0 != null) ==> (block_of(v_x__1.m0.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `other->left->left` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m0.m0 != null) ==> ((v_x__1.m0.m0 == null) || (((v_x__1.m0.m0 == loc(block_of(v_x__1.m0.m0), offset_of(v_x__1.m0.m0))) && (0 <= offset_of(v_x__1.m0.m0))) && (offset_of(v_x__1.m0.m0) <= len(block_of(v_x__1.m0.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `other->left->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> (!((perm(loc(block_of(v_x__1.m0.m0), (-1)).tok) != write) || (!loc(block_of(v_x__1.m0.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> (offset_of(v_x__1.m0.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> (lvloc(block_of(v_x__1.m0.m0)) == loc(block_of(v_x__1.m0.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
      assert (v_x__1.m0.m0 != null) ==> ((len(block_of(v_x__1.m0.m0)) == 1) && (((len(member(v_x__1.m0.m0, 0)) == 1) && (len(member(v_x__1.m0.m0, 1)) == 1)) && (len(member(v_x__1.m0.m0, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
      assert (v_x__1.m0.m0 != null) ==> (!((perm(v_x__1.m0.m0.m0) != write) || (perm(v_x__1.m0.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> v_x__1.m0.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->left->left` has no value
      assert (v_x__1.m0.m0 != null) ==> (v_x__1.m0.m0.d0 ==> (((v_x__1.m0.m0.m0 == null) || (((v_x__1.m0.m0.m0 == loc(block_of(v_x__1.m0.m0.m0), offset_of(v_x__1.m0.m0.m0))) && (0 <= offset_of(v_x__1.m0.m0.m0))) && (offset_of(v_x__1.m0.m0.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m0.m0 != null) ==> (!((perm(v_x__1.m0.m0.m1) != write) || (perm(v_x__1.m0.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> v_x__1.m0.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->left->right` has no value
      assert (v_x__1.m0.m0 != null) ==> (v_x__1.m0.m0.d1 ==> (((v_x__1.m0.m0.m1 == null) || (((v_x__1.m0.m0.m1 == loc(block_of(v_x__1.m0.m0.m1), offset_of(v_x__1.m0.m0.m1))) && (0 <= offset_of(v_x__1.m0.m0.m1))) && (offset_of(v_x__1.m0.m0.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m0.m0 != null) ==> (!((perm(v_x__1.m0.m0.m2) != write) || (perm(v_x__1.m0.m0.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->left` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m0 != null) ==> v_x__1.m0.m0.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->left->value` has no value
      assert (v_x__1.m0.m0 != null) ==> (v_x__1.m0.m0.d2 ==> (((-2147483648) <= v_x__1.m0.m0.m2) && (v_x__1.m0.m0.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
      if (((v_x__1.m0.m0 != null) && (perm(v_x__1.m0.m0.m0) > none)) && (v_x__1.m0.m0.m0 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->left->left` owns
      }
      assert (v_x__1.m0.m0 != null) ==> (perm(PL_tree__0(v_x__1.m0.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->left->left->left` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m0.m0 != null) ==> ((v_x__1.m0.m0.m0 != null) ==> (perm(lvloc(block_of(v_x__1.m0.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->left->left->left` owns points to
      if (((v_x__1.m0.m0 != null) && (perm(v_x__1.m0.m0.m1) > none)) && (v_x__1.m0.m0.m1 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->left->left` owns
      }
      assert (v_x__1.m0.m0 != null) ==> (perm(PL_tree__0(v_x__1.m0.m0.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->left->left->right` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m0.m0 != null) ==> ((v_x__1.m0.m0.m1 != null) ==> (perm(lvloc(block_of(v_x__1.m0.m0.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->left->left->right` owns points to
      assert (v_x__1.m0.m0 != null) ==> ((v_x__1.m0.m0.m0 == null) || (v_x__1.m0.m0.m0 != v_x__1.m0.m0.m1))      // assert.failed|permission|:16|calls `take` while `other->left->left->left` and `other->left->left->right` point to the same node
      fold acc(PL_tree__0(v_x__1.m0.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `other->left->left` owns
    }
    if (((v_x__1.m0 != null) && (perm(v_x__1.m0.m1) > none)) && (v_x__1.m0.m1 == null)) {
      fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->left` owns
    }
    if (((((v_x__1.m0 != null) && (perm(v_x__1.m0.m1) > none)) && v_x__1.m0.d1) && (v_x__1.m0.m1 != null)) && (perm(PL_tree__0(v_x__1.m0.m1)) < write)) {
      assert (v_x__1.m0.m1 != null) ==> (block_of(v_x__1.m0.m1) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `other->left->right` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m0.m1 != null) ==> (block_of(v_x__1.m0.m1) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `other->left->right` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m0.m1 != null) ==> ((v_x__1.m0.m1 == null) || (((v_x__1.m0.m1 == loc(block_of(v_x__1.m0.m1), offset_of(v_x__1.m0.m1))) && (0 <= offset_of(v_x__1.m0.m1))) && (offset_of(v_x__1.m0.m1) <= len(block_of(v_x__1.m0.m1)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `other->left->right` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m1 != null) ==> (!((perm(loc(block_of(v_x__1.m0.m1), (-1)).tok) != write) || (!loc(block_of(v_x__1.m0.m1), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->right` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m1 != null) ==> (offset_of(v_x__1.m0.m1) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->right` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m1 != null) ==> (lvloc(block_of(v_x__1.m0.m1)) == loc(block_of(v_x__1.m0.m1), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
      assert (v_x__1.m0.m1 != null) ==> ((len(block_of(v_x__1.m0.m1)) == 1) && (((len(member(v_x__1.m0.m1, 0)) == 1) && (len(member(v_x__1.m0.m1, 1)) == 1)) && (len(member(v_x__1.m0.m1, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
      assert (v_x__1.m0.m1 != null) ==> (!((perm(v_x__1.m0.m1.m0) != write) || (perm(v_x__1.m0.m1.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->right` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m1 != null) ==> v_x__1.m0.m1.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->right->left` has no value
      assert (v_x__1.m0.m1 != null) ==> (v_x__1.m0.m1.d0 ==> (((v_x__1.m0.m1.m0 == null) || (((v_x__1.m0.m1.m0 == loc(block_of(v_x__1.m0.m1.m0), offset_of(v_x__1.m0.m1.m0))) && (0 <= offset_of(v_x__1.m0.m1.m0))) && (offset_of(v_x__1.m0.m1.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m0.m1 != null) ==> (!((perm(v_x__1.m0.m1.m1) != write) || (perm(v_x__1.m0.m1.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->right` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m1 != null) ==> v_x__1.m0.m1.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->right->right` has no value
      assert (v_x__1.m0.m1 != null) ==> (v_x__1.m0.m1.d1 ==> (((v_x__1.m0.m1.m1 == null) || (((v_x__1.m0.m1.m1 == loc(block_of(v_x__1.m0.m1.m1), offset_of(v_x__1.m0.m1.m1))) && (0 <= offset_of(v_x__1.m0.m1.m1))) && (offset_of(v_x__1.m0.m1.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m0.m1 != null) ==> (!((perm(v_x__1.m0.m1.m2) != write) || (perm(v_x__1.m0.m1.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->left->right` points to: `take` needs the tree `other->left` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m0.m1 != null) ==> v_x__1.m0.m1.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->left` owns, while `other->left->right->value` has no value
      assert (v_x__1.m0.m1 != null) ==> (v_x__1.m0.m1.d2 ==> (((-2147483648) <= v_x__1.m0.m1.m2) && (v_x__1.m0.m1.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
      if (((v_x__1.m0.m1 != null) && (perm(v_x__1.m0.m1.m0) > none)) && (v_x__1.m0.m1.m0 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->left->right` owns
      }
      assert (v_x__1.m0.m1 != null) ==> (perm(PL_tree__0(v_x__1.m0.m1.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->left->right->left` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m0.m1 != null) ==> ((v_x__1.m0.m1.m0 != null) ==> (perm(lvloc(block_of(v_x__1.m0.m1.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->left->right->left` owns points to
      if (((v_x__1.m0.m1 != null) && (perm(v_x__1.m0.m1.m1) > none)) && (v_x__1.m0.m1.m1 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->left->right` owns
      }
      assert (v_x__1.m0.m1 != null) ==> (perm(PL_tree__0(v_x__1.m0.m1.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->left->right->right` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m0.m1 != null) ==> ((v_x__1.m0.m1.m1 != null) ==> (perm(lvloc(block_of(v_x__1.m0.m1.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->left->right->right` owns points to
      assert (v_x__1.m0.m1 != null) ==> ((v_x__1.m0.m1.m0 == null) || (v_x__1.m0.m1.m0 != v_x__1.m0.m1.m1))      // assert.failed|permission|:16|calls `take` while `other->left->right->left` and `other->left->right->right` point to the same node
      fold acc(PL_tree__0(v_x__1.m0.m1), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `other->left->right` owns
    }
    assert (v_x__1.m0 != null) ==> (perm(PL_tree__0(v_x__1.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->left->left` owns
    assert (v_x__1.m0 != null) ==> ((v_x__1.m0.m0 != null) ==> (perm(lvloc(block_of(v_x__1.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->left->left` owns points to
    assert (v_x__1.m0 != null) ==> (perm(PL_tree__0(v_x__1.m0.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->left->right` owns
    assert (v_x__1.m0 != null) ==> ((v_x__1.m0.m1 != null) ==> (perm(lvloc(block_of(v_x__1.m0.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->left->right` owns points to
    assert (v_x__1.m0 != null) ==> ((v_x__1.m0.m0 == null) || (v_x__1.m0.m0 != v_x__1.m0.m1))      // assert.failed|permission|:16|calls `take` while `other->left->left` and `other->left->right` point to the same node
    fold acc(PL_tree__0(v_x__1.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `other->left` owns
  }
```

Viper lines 440 to 531, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  }
  if (v_x__1.m1 == null) {
    fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that stands for the tree `other->right` owns
  }
  if (perm(PL_tree__0(v_x__1.m1)) < write) {
    assert (v_x__1.m1 != null) ==> ((v_x__1.m1 == null) || (((v_x__1.m1 == loc(block_of(v_x__1.m1), offset_of(v_x__1.m1))) && (0 <= offset_of(v_x__1.m1))) && (offset_of(v_x__1.m1) <= len(block_of(v_x__1.m1)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `other->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m1 != null) ==> (!((perm(loc(block_of(v_x__1.m1), (-1)).tok) != write) || (!loc(block_of(v_x__1.m1), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m1 != null) ==> (offset_of(v_x__1.m1) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m1 != null) ==> (lvloc(block_of(v_x__1.m1)) == loc(block_of(v_x__1.m1), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
    assert (v_x__1.m1 != null) ==> ((len(block_of(v_x__1.m1)) == 1) && (((len(member(v_x__1.m1, 0)) == 1) && (len(member(v_x__1.m1, 1)) == 1)) && (len(member(v_x__1.m1, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
    assert (v_x__1.m1 != null) ==> (!((perm(v_x__1.m1.m0) != write) || (perm(v_x__1.m1.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m1 != null) ==> v_x__1.m1.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->left` has no value
    assert (v_x__1.m1 != null) ==> (v_x__1.m1.d0 ==> (((v_x__1.m1.m0 == null) || (((v_x__1.m1.m0 == loc(block_of(v_x__1.m1.m0), offset_of(v_x__1.m1.m0))) && (0 <= offset_of(v_x__1.m1.m0))) && (offset_of(v_x__1.m1.m0) <= len(block_of(v_x__1. ...      // assert.failed|internal|:16|the range of the value under its flag
    assert (v_x__1.m1 != null) ==> (!((perm(v_x__1.m1.m1) != write) || (perm(v_x__1.m1.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m1 != null) ==> v_x__1.m1.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->right` has no value
    assert (v_x__1.m1 != null) ==> (v_x__1.m1.d1 ==> (((v_x__1.m1.m1 == null) || (((v_x__1.m1.m1 == loc(block_of(v_x__1.m1.m1), offset_of(v_x__1.m1.m1))) && (0 <= offset_of(v_x__1.m1.m1))) && (offset_of(v_x__1.m1.m1) <= len(block_of(v_x__1. ...      // assert.failed|internal|:16|the range of the value under its flag
    assert (v_x__1.m1 != null) ==> (!((perm(v_x__1.m1.m2) != write) || (perm(v_x__1.m1.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
    assert (v_x__1.m1 != null) ==> v_x__1.m1.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->value` has no value
    assert (v_x__1.m1 != null) ==> (v_x__1.m1.d2 ==> (((-2147483648) <= v_x__1.m1.m2) && (v_x__1.m1.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
    if (((v_x__1.m1 != null) && (perm(v_x__1.m1.m0) > none)) && (v_x__1.m1.m0 == null)) {
      fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->right` owns
    }
    if (((((v_x__1.m1 != null) && (perm(v_x__1.m1.m0) > none)) && v_x__1.m1.d0) && (v_x__1.m1.m0 != null)) && (perm(PL_tree__0(v_x__1.m1.m0)) < write)) {
      assert (v_x__1.m1.m0 != null) ==> (block_of(v_x__1.m1.m0) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `other->right->left` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m1.m0 != null) ==> (block_of(v_x__1.m1.m0) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `other->right->left` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m1.m0 != null) ==> ((v_x__1.m1.m0 == null) || (((v_x__1.m1.m0 == loc(block_of(v_x__1.m1.m0), offset_of(v_x__1.m1.m0))) && (0 <= offset_of(v_x__1.m1.m0))) && (offset_of(v_x__1.m1.m0) <= len(block_of(v_x__1.m1.m0)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `other->right->left` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m0 != null) ==> (!((perm(loc(block_of(v_x__1.m1.m0), (-1)).tok) != write) || (!loc(block_of(v_x__1.m1.m0), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->left` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m0 != null) ==> (offset_of(v_x__1.m1.m0) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->left` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m0 != null) ==> (lvloc(block_of(v_x__1.m1.m0)) == loc(block_of(v_x__1.m1.m0), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
      assert (v_x__1.m1.m0 != null) ==> ((len(block_of(v_x__1.m1.m0)) == 1) && (((len(member(v_x__1.m1.m0, 0)) == 1) && (len(member(v_x__1.m1.m0, 1)) == 1)) && (len(member(v_x__1.m1.m0, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
      assert (v_x__1.m1.m0 != null) ==> (!((perm(v_x__1.m1.m0.m0) != write) || (perm(v_x__1.m1.m0.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->left` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m0 != null) ==> v_x__1.m1.m0.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->left->left` has no value
      assert (v_x__1.m1.m0 != null) ==> (v_x__1.m1.m0.d0 ==> (((v_x__1.m1.m0.m0 == null) || (((v_x__1.m1.m0.m0 == loc(block_of(v_x__1.m1.m0.m0), offset_of(v_x__1.m1.m0.m0))) && (0 <= offset_of(v_x__1.m1.m0.m0))) && (offset_of(v_x__1.m1.m0.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m1.m0 != null) ==> (!((perm(v_x__1.m1.m0.m1) != write) || (perm(v_x__1.m1.m0.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->left` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m0 != null) ==> v_x__1.m1.m0.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->left->right` has no value
      assert (v_x__1.m1.m0 != null) ==> (v_x__1.m1.m0.d1 ==> (((v_x__1.m1.m0.m1 == null) || (((v_x__1.m1.m0.m1 == loc(block_of(v_x__1.m1.m0.m1), offset_of(v_x__1.m1.m0.m1))) && (0 <= offset_of(v_x__1.m1.m0.m1))) && (offset_of(v_x__1.m1.m0.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m1.m0 != null) ==> (!((perm(v_x__1.m1.m0.m2) != write) || (perm(v_x__1.m1.m0.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->left` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m0 != null) ==> v_x__1.m1.m0.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->left->value` has no value
      assert (v_x__1.m1.m0 != null) ==> (v_x__1.m1.m0.d2 ==> (((-2147483648) <= v_x__1.m1.m0.m2) && (v_x__1.m1.m0.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
      if (((v_x__1.m1.m0 != null) && (perm(v_x__1.m1.m0.m0) > none)) && (v_x__1.m1.m0.m0 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->right->left` owns
      }
      assert (v_x__1.m1.m0 != null) ==> (perm(PL_tree__0(v_x__1.m1.m0.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->right->left->left` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m1.m0 != null) ==> ((v_x__1.m1.m0.m0 != null) ==> (perm(lvloc(block_of(v_x__1.m1.m0.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->right->left->left` owns points to
      if (((v_x__1.m1.m0 != null) && (perm(v_x__1.m1.m0.m1) > none)) && (v_x__1.m1.m0.m1 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->right->left` owns
      }
      assert (v_x__1.m1.m0 != null) ==> (perm(PL_tree__0(v_x__1.m1.m0.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->right->left->right` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m1.m0 != null) ==> ((v_x__1.m1.m0.m1 != null) ==> (perm(lvloc(block_of(v_x__1.m1.m0.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->right->left->right` owns points to
      assert (v_x__1.m1.m0 != null) ==> ((v_x__1.m1.m0.m0 == null) || (v_x__1.m1.m0.m0 != v_x__1.m1.m0.m1))      // assert.failed|permission|:16|calls `take` while `other->right->left->left` and `other->right->left->right` point to the same node
      fold acc(PL_tree__0(v_x__1.m1.m0), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `other->right->left` owns
    }
    if (((v_x__1.m1 != null) && (perm(v_x__1.m1.m1) > none)) && (v_x__1.m1.m1 == null)) {
      fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->right` owns
    }
    if (((((v_x__1.m1 != null) && (perm(v_x__1.m1.m1) > none)) && v_x__1.m1.d1) && (v_x__1.m1.m1 != null)) && (perm(PL_tree__0(v_x__1.m1.m1)) < write)) {
      assert (v_x__1.m1.m1 != null) ==> (block_of(v_x__1.m1.m1) != block_of(v_s__0))      // assert.failed|permission|:16|calls `take` with the tree `other->right->right` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m1.m1 != null) ==> (block_of(v_x__1.m1.m1) != block_of(v_x__1))      // assert.failed|permission|:16|calls `take` with the tree `other->right->right` owns, but it may share a block with a block site of its `requires`
      assert (v_x__1.m1.m1 != null) ==> ((v_x__1.m1.m1 == null) || (((v_x__1.m1.m1 == loc(block_of(v_x__1.m1.m1), offset_of(v_x__1.m1.m1))) && (0 <= offset_of(v_x__1.m1.m1))) && (offset_of(v_x__1.m1.m1) <= len(block_of(v_x__1.m1.m1)))))      // assert.failed|internal|:16|calls `take` without owning the whole allocation `other->right->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m1 != null) ==> (!((perm(loc(block_of(v_x__1.m1.m1), (-1)).tok) != write) || (!loc(block_of(v_x__1.m1.m1), (-1)).tok)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m1 != null) ==> (offset_of(v_x__1.m1.m1) == 0)      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m1 != null) ==> (lvloc(block_of(v_x__1.m1.m1)) == loc(block_of(v_x__1.m1.m1), (-2)))      // assert.failed|internal|:16|the liveness cell of a block is at slot -2
      assert (v_x__1.m1.m1 != null) ==> ((len(block_of(v_x__1.m1.m1)) == 1) && (((len(member(v_x__1.m1.m1, 0)) == 1) && (len(member(v_x__1.m1.m1, 1)) == 1)) && (len(member(v_x__1.m1.m1, 2)) == 1)))      // assert.failed|internal|:16|the lengths of a block
      assert (v_x__1.m1.m1 != null) ==> (!((perm(v_x__1.m1.m1.m0) != write) || (perm(v_x__1.m1.m1.d0) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m1 != null) ==> v_x__1.m1.m1.d0      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->right->left` has no value
      assert (v_x__1.m1.m1 != null) ==> (v_x__1.m1.m1.d0 ==> (((v_x__1.m1.m1.m0 == null) || (((v_x__1.m1.m1.m0 == loc(block_of(v_x__1.m1.m1.m0), offset_of(v_x__1.m1.m1.m0))) && (0 <= offset_of(v_x__1.m1.m1.m0))) && (offset_of(v_x__1.m1.m1.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m1.m1 != null) ==> (!((perm(v_x__1.m1.m1.m1) != write) || (perm(v_x__1.m1.m1.d1) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m1 != null) ==> v_x__1.m1.m1.d1      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->right->right` has no value
      assert (v_x__1.m1.m1 != null) ==> (v_x__1.m1.m1.d1 ==> (((v_x__1.m1.m1.m1 == null) || (((v_x__1.m1.m1.m1 == loc(block_of(v_x__1.m1.m1.m1), offset_of(v_x__1.m1.m1.m1))) && (0 <= offset_of(v_x__1.m1.m1.m1))) && (offset_of(v_x__1.m1.m1.m ...      // assert.failed|internal|:16|the range of the value under its flag
      assert (v_x__1.m1.m1 != null) ==> (!((perm(v_x__1.m1.m1.m2) != write) || (perm(v_x__1.m1.m1.d2) != write)))      // assert.failed|permission|:16|calls `take` without owning the whole allocation `other->right->right` points to: `take` needs the tree `other->right` owns, and cerastes folds the open nodes back on demand
      assert (v_x__1.m1.m1 != null) ==> v_x__1.m1.m1.d2      // assert.failed|uninitialized|:16|calls `take`, which needs the tree `other->right` owns, while `other->right->right->value` has no value
      assert (v_x__1.m1.m1 != null) ==> (v_x__1.m1.m1.d2 ==> (((-2147483648) <= v_x__1.m1.m1.m2) && (v_x__1.m1.m1.m2 <= 2147483647)))      // assert.failed|internal|:16|the range of the value under its flag
      if (((v_x__1.m1.m1 != null) && (perm(v_x__1.m1.m1.m0) > none)) && (v_x__1.m1.m1.m0 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->right->right` owns
      }
      assert (v_x__1.m1.m1 != null) ==> (perm(PL_tree__0(v_x__1.m1.m1.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->right->right->left` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m1.m1 != null) ==> ((v_x__1.m1.m1.m0 != null) ==> (perm(lvloc(block_of(v_x__1.m1.m1.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->right->right->left` owns points to
      if (((v_x__1.m1.m1 != null) && (perm(v_x__1.m1.m1.m1) > none)) && (v_x__1.m1.m1.m1 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the empty tree that ends the tree `other->right->right` owns
      }
      assert (v_x__1.m1.m1 != null) ==> (perm(PL_tree__0(v_x__1.m1.m1.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->right->right->right` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (v_x__1.m1.m1 != null) ==> ((v_x__1.m1.m1.m1 != null) ==> (perm(lvloc(block_of(v_x__1.m1.m1.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->right->right->right` owns points to
      assert (v_x__1.m1.m1 != null) ==> ((v_x__1.m1.m1.m0 == null) || (v_x__1.m1.m1.m0 != v_x__1.m1.m1.m1))      // assert.failed|permission|:16|calls `take` while `other->right->right->left` and `other->right->right->right` point to the same node
      fold acc(PL_tree__0(v_x__1.m1.m1), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `other->right->right` owns
    }
    assert (v_x__1.m1 != null) ==> (perm(PL_tree__0(v_x__1.m1.m0)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->right->left` owns
    assert (v_x__1.m1 != null) ==> ((v_x__1.m1.m0 != null) ==> (perm(lvloc(block_of(v_x__1.m1.m0)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->right->left` owns points to
    assert (v_x__1.m1 != null) ==> (perm(PL_tree__0(v_x__1.m1.m1)) >= write)      // assert.failed|permission|:16|calls `take` without holding the tree `other->right->right` owns
    assert (v_x__1.m1 != null) ==> ((v_x__1.m1.m1 != null) ==> (perm(lvloc(block_of(v_x__1.m1.m1)).lv) == write))      // assert.failed|permission|:16|calls `take`, but this function does not hold the whole liveness cell of the allocation the tree `other->right->right` owns points to
    assert (v_x__1.m1 != null) ==> ((v_x__1.m1.m0 == null) || (v_x__1.m1.m0 != v_x__1.m1.m1))      // assert.failed|permission|:16|calls `take` while `other->right->left` and `other->right->right` point to the same node
    fold acc(PL_tree__0(v_x__1.m1), write)      // fold.failed|internal|:16|internal check: Viper's own fold of the tree `other->right` owns
  }
```

Viper lines 557 to 643, abbreviated (`X.mK` is `loc(member(X, K), 0).v_<type>`, `X.dK` its flag cell) with each line's map entry `id|category|:source line|message`:
```
  assert (res.m0 != null) ==> (block_of(res.m0) != block_of(res))      // assert.failed|permission|:17|promises the tree `r->root` owns on return, but it may share a block with a block site of the `ensures`|note 12
  if (perm(PL_tree__0(res.m0)) < write) {
    assert (res.m0 != null) ==> ((res.m0 == null) || (((res.m0 == loc(block_of(res.m0), offset_of(res.m0))) && (0 <= offset_of(res.m0))) && (offset_of(res.m0) <= len(block_of(res.m0)))))      // assert.failed|internal|:17|returns without owning the whole allocation `r->root` points to, which its contract promises
    assert (res.m0 != null) ==> (!((perm(loc(block_of(res.m0), (-1)).tok) != write) || (!loc(block_of(res.m0), (-1)).tok)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root` points to, which its contract promises
    assert (res.m0 != null) ==> (offset_of(res.m0) == 0)      // assert.failed|permission|:17|returns without owning the whole allocation `r->root` points to, which its contract promises
    assert (res.m0 != null) ==> (lvloc(block_of(res.m0)) == loc(block_of(res.m0), (-2)))      // assert.failed|internal|:17|the liveness cell of a block is at slot -2
    assert (res.m0 != null) ==> ((len(block_of(res.m0)) == 1) && (((len(member(res.m0, 0)) == 1) && (len(member(res.m0, 1)) == 1)) && (len(member(res.m0, 2)) == 1)))      // assert.failed|internal|:17|the lengths of a block
    assert (res.m0 != null) ==> (!((perm(res.m0.m0) != write) || (perm(res.m0.d0) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root` points to, which its contract promises
    assert (res.m0 != null) ==> res.m0.d0      // assert.failed|uninitialized|:17|returns `r->root->left` without a value, but its contract promises the whole allocation with its contents
    assert (res.m0 != null) ==> (res.m0.d0 ==> (((res.m0.m0 == null) || (((res.m0.m0 == loc(block_of(res.m0.m0), offset_of(res.m0.m0))) && (0 <= offset_of(res.m0.m0))) && (offset_of(res.m0.m0) <= len(block_of(res.m0.m0))))) && (((res.m0.m0  ...      // assert.failed|internal|:17|the range of the value under its flag
    assert (res.m0 != null) ==> (!((perm(res.m0.m1) != write) || (perm(res.m0.d1) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root` points to, which its contract promises
    assert (res.m0 != null) ==> res.m0.d1      // assert.failed|uninitialized|:17|returns `r->root->right` without a value, but its contract promises the whole allocation with its contents
    assert (res.m0 != null) ==> (res.m0.d1 ==> (((res.m0.m1 == null) || (((res.m0.m1 == loc(block_of(res.m0.m1), offset_of(res.m0.m1))) && (0 <= offset_of(res.m0.m1))) && (offset_of(res.m0.m1) <= len(block_of(res.m0.m1))))) && (((res.m0.m1  ...      // assert.failed|internal|:17|the range of the value under its flag
    assert (res.m0 != null) ==> (!((perm(res.m0.m2) != write) || (perm(res.m0.d2) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root` points to, which its contract promises
    assert (res.m0 != null) ==> res.m0.d2      // assert.failed|uninitialized|:17|returns `r->root->value` without a value, but its contract promises the whole allocation with its contents
    assert (res.m0 != null) ==> (res.m0.d2 ==> (((-2147483648) <= res.m0.m2) && (res.m0.m2 <= 2147483647)))      // assert.failed|internal|:17|the range of the value under its flag
    if (((res.m0 != null) && (perm(res.m0.m0) > none)) && (res.m0.m0 == null)) {
      fold acc(PL_tree__0(null), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the empty tree that ends the tree `r->root` owns
    }
    if (((((res.m0 != null) && (perm(res.m0.m0) > none)) && res.m0.d0) && (res.m0.m0 != null)) && (perm(PL_tree__0(res.m0.m0)) < write)) {
      assert (res.m0.m0 != null) ==> (block_of(res.m0.m0) != block_of(res))      // assert.failed|permission|:17|promises the tree `r->root->left` owns on return, but it may share a block with a block site of the `ensures`
      assert (res.m0.m0 != null) ==> ((res.m0.m0 == null) || (((res.m0.m0 == loc(block_of(res.m0.m0), offset_of(res.m0.m0))) && (0 <= offset_of(res.m0.m0))) && (offset_of(res.m0.m0) <= len(block_of(res.m0.m0)))))      // assert.failed|internal|:17|returns without owning the whole allocation `r->root->left` points to, which its contract promises
      assert (res.m0.m0 != null) ==> (!((perm(loc(block_of(res.m0.m0), (-1)).tok) != write) || (!loc(block_of(res.m0.m0), (-1)).tok)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->left` points to, which its contract promises
      assert (res.m0.m0 != null) ==> (offset_of(res.m0.m0) == 0)      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->left` points to, which its contract promises
      assert (res.m0.m0 != null) ==> (lvloc(block_of(res.m0.m0)) == loc(block_of(res.m0.m0), (-2)))      // assert.failed|internal|:17|the liveness cell of a block is at slot -2
      assert (res.m0.m0 != null) ==> ((len(block_of(res.m0.m0)) == 1) && (((len(member(res.m0.m0, 0)) == 1) && (len(member(res.m0.m0, 1)) == 1)) && (len(member(res.m0.m0, 2)) == 1)))      // assert.failed|internal|:17|the lengths of a block
      assert (res.m0.m0 != null) ==> (!((perm(res.m0.m0.m0) != write) || (perm(res.m0.m0.d0) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->left` points to, which its contract promises
      assert (res.m0.m0 != null) ==> res.m0.m0.d0      // assert.failed|uninitialized|:17|returns `r->root->left->left` without a value, but its contract promises the whole allocation with its contents
      assert (res.m0.m0 != null) ==> (res.m0.m0.d0 ==> (((res.m0.m0.m0 == null) || (((res.m0.m0.m0 == loc(block_of(res.m0.m0.m0), offset_of(res.m0.m0.m0))) && (0 <= offset_of(res.m0.m0.m0))) && (offset_of(res.m0.m0.m0) <= len(block_of(res.m ...      // assert.failed|internal|:17|the range of the value under its flag
      assert (res.m0.m0 != null) ==> (!((perm(res.m0.m0.m1) != write) || (perm(res.m0.m0.d1) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->left` points to, which its contract promises
      assert (res.m0.m0 != null) ==> res.m0.m0.d1      // assert.failed|uninitialized|:17|returns `r->root->left->right` without a value, but its contract promises the whole allocation with its contents
      assert (res.m0.m0 != null) ==> (res.m0.m0.d1 ==> (((res.m0.m0.m1 == null) || (((res.m0.m0.m1 == loc(block_of(res.m0.m0.m1), offset_of(res.m0.m0.m1))) && (0 <= offset_of(res.m0.m0.m1))) && (offset_of(res.m0.m0.m1) <= len(block_of(res.m ...      // assert.failed|internal|:17|the range of the value under its flag
      assert (res.m0.m0 != null) ==> (!((perm(res.m0.m0.m2) != write) || (perm(res.m0.m0.d2) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->left` points to, which its contract promises
      assert (res.m0.m0 != null) ==> res.m0.m0.d2      // assert.failed|uninitialized|:17|returns `r->root->left->value` without a value, but its contract promises the whole allocation with its contents
      assert (res.m0.m0 != null) ==> (res.m0.m0.d2 ==> (((-2147483648) <= res.m0.m0.m2) && (res.m0.m0.m2 <= 2147483647)))      // assert.failed|internal|:17|the range of the value under its flag
      if (((res.m0.m0 != null) && (perm(res.m0.m0.m0) > none)) && (res.m0.m0.m0 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the empty tree that ends the tree `r->root->left` owns
      }
      assert (res.m0.m0 != null) ==> (perm(PL_tree__0(res.m0.m0.m0)) >= write)      // assert.failed|permission|:17|`two` returns without holding the tree `r->root->left->left` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (res.m0.m0 != null) ==> ((res.m0.m0.m0 != null) ==> (perm(lvloc(block_of(res.m0.m0.m0)).lv) == write))      // assert.failed|permission|:17|`two` returns, but this function does not hold the whole liveness cell of the allocation the tree `r->root->left->left` owns points to
      if (((res.m0.m0 != null) && (perm(res.m0.m0.m1) > none)) && (res.m0.m0.m1 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the empty tree that ends the tree `r->root->left` owns
      }
      assert (res.m0.m0 != null) ==> (perm(PL_tree__0(res.m0.m0.m1)) >= write)      // assert.failed|permission|:17|`two` returns without holding the tree `r->root->left->right` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (res.m0.m0 != null) ==> ((res.m0.m0.m1 != null) ==> (perm(lvloc(block_of(res.m0.m0.m1)).lv) == write))      // assert.failed|permission|:17|`two` returns, but this function does not hold the whole liveness cell of the allocation the tree `r->root->left->right` owns points to
      assert (res.m0.m0 != null) ==> ((res.m0.m0.m0 == null) || (res.m0.m0.m0 != res.m0.m0.m1))      // assert.failed|permission|:17|`two` returns while `r->root->left->left` and `r->root->left->right` point to the same node
      fold acc(PL_tree__0(res.m0.m0), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the tree `r->root->left` owns
    }
    if (((res.m0 != null) && (perm(res.m0.m1) > none)) && (res.m0.m1 == null)) {
      fold acc(PL_tree__0(null), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the empty tree that ends the tree `r->root` owns
    }
    if (((((res.m0 != null) && (perm(res.m0.m1) > none)) && res.m0.d1) && (res.m0.m1 != null)) && (perm(PL_tree__0(res.m0.m1)) < write)) {
      assert (res.m0.m1 != null) ==> (block_of(res.m0.m1) != block_of(res))      // assert.failed|permission|:17|promises the tree `r->root->right` owns on return, but it may share a block with a block site of the `ensures`
      assert (res.m0.m1 != null) ==> ((res.m0.m1 == null) || (((res.m0.m1 == loc(block_of(res.m0.m1), offset_of(res.m0.m1))) && (0 <= offset_of(res.m0.m1))) && (offset_of(res.m0.m1) <= len(block_of(res.m0.m1)))))      // assert.failed|internal|:17|returns without owning the whole allocation `r->root->right` points to, which its contract promises
      assert (res.m0.m1 != null) ==> (!((perm(loc(block_of(res.m0.m1), (-1)).tok) != write) || (!loc(block_of(res.m0.m1), (-1)).tok)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->right` points to, which its contract promises
      assert (res.m0.m1 != null) ==> (offset_of(res.m0.m1) == 0)      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->right` points to, which its contract promises
      assert (res.m0.m1 != null) ==> (lvloc(block_of(res.m0.m1)) == loc(block_of(res.m0.m1), (-2)))      // assert.failed|internal|:17|the liveness cell of a block is at slot -2
      assert (res.m0.m1 != null) ==> ((len(block_of(res.m0.m1)) == 1) && (((len(member(res.m0.m1, 0)) == 1) && (len(member(res.m0.m1, 1)) == 1)) && (len(member(res.m0.m1, 2)) == 1)))      // assert.failed|internal|:17|the lengths of a block
      assert (res.m0.m1 != null) ==> (!((perm(res.m0.m1.m0) != write) || (perm(res.m0.m1.d0) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->right` points to, which its contract promises
      assert (res.m0.m1 != null) ==> res.m0.m1.d0      // assert.failed|uninitialized|:17|returns `r->root->right->left` without a value, but its contract promises the whole allocation with its contents
      assert (res.m0.m1 != null) ==> (res.m0.m1.d0 ==> (((res.m0.m1.m0 == null) || (((res.m0.m1.m0 == loc(block_of(res.m0.m1.m0), offset_of(res.m0.m1.m0))) && (0 <= offset_of(res.m0.m1.m0))) && (offset_of(res.m0.m1.m0) <= len(block_of(res.m ...      // assert.failed|internal|:17|the range of the value under its flag
      assert (res.m0.m1 != null) ==> (!((perm(res.m0.m1.m1) != write) || (perm(res.m0.m1.d1) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->right` points to, which its contract promises
      assert (res.m0.m1 != null) ==> res.m0.m1.d1      // assert.failed|uninitialized|:17|returns `r->root->right->right` without a value, but its contract promises the whole allocation with its contents
      assert (res.m0.m1 != null) ==> (res.m0.m1.d1 ==> (((res.m0.m1.m1 == null) || (((res.m0.m1.m1 == loc(block_of(res.m0.m1.m1), offset_of(res.m0.m1.m1))) && (0 <= offset_of(res.m0.m1.m1))) && (offset_of(res.m0.m1.m1) <= len(block_of(res.m ...      // assert.failed|internal|:17|the range of the value under its flag
      assert (res.m0.m1 != null) ==> (!((perm(res.m0.m1.m2) != write) || (perm(res.m0.m1.d2) != write)))      // assert.failed|permission|:17|returns without owning the whole allocation `r->root->right` points to, which its contract promises
      assert (res.m0.m1 != null) ==> res.m0.m1.d2      // assert.failed|uninitialized|:17|returns `r->root->right->value` without a value, but its contract promises the whole allocation with its contents
      assert (res.m0.m1 != null) ==> (res.m0.m1.d2 ==> (((-2147483648) <= res.m0.m1.m2) && (res.m0.m1.m2 <= 2147483647)))      // assert.failed|internal|:17|the range of the value under its flag
      if (((res.m0.m1 != null) && (perm(res.m0.m1.m0) > none)) && (res.m0.m1.m0 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the empty tree that ends the tree `r->root->right` owns
      }
      assert (res.m0.m1 != null) ==> (perm(PL_tree__0(res.m0.m1.m0)) >= write)      // assert.failed|permission|:17|`two` returns without holding the tree `r->root->right->left` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (res.m0.m1 != null) ==> ((res.m0.m1.m0 != null) ==> (perm(lvloc(block_of(res.m0.m1.m0)).lv) == write))      // assert.failed|permission|:17|`two` returns, but this function does not hold the whole liveness cell of the allocation the tree `r->root->right->left` owns points to
      if (((res.m0.m1 != null) && (perm(res.m0.m1.m1) > none)) && (res.m0.m1.m1 == null)) {
        fold acc(PL_tree__0(null), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the empty tree that ends the tree `r->root->right` owns
      }
      assert (res.m0.m1 != null) ==> (perm(PL_tree__0(res.m0.m1.m1)) >= write)      // assert.failed|permission|:17|`two` returns without holding the tree `r->root->right->right` owns: cerastes folds 2 nodes back here, write `CERASTES_FOLD` for the nodes beyond
      assert (res.m0.m1 != null) ==> ((res.m0.m1.m1 != null) ==> (perm(lvloc(block_of(res.m0.m1.m1)).lv) == write))      // assert.failed|permission|:17|`two` returns, but this function does not hold the whole liveness cell of the allocation the tree `r->root->right->right` owns points to
      assert (res.m0.m1 != null) ==> ((res.m0.m1.m0 == null) || (res.m0.m1.m0 != res.m0.m1.m1))      // assert.failed|permission|:17|`two` returns while `r->root->right->left` and `r->root->right->right` point to the same node
      fold acc(PL_tree__0(res.m0.m1), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the tree `r->root->right` owns
    }
    assert (res.m0 != null) ==> (perm(PL_tree__0(res.m0.m0)) >= write)      // assert.failed|permission|:17|`two` returns without holding the tree `r->root->left` owns
    assert (res.m0 != null) ==> ((res.m0.m0 != null) ==> (perm(lvloc(block_of(res.m0.m0)).lv) == write))      // assert.failed|permission|:17|`two` returns, but this function does not hold the whole liveness cell of the allocation the tree `r->root->left` owns points to
    assert (res.m0 != null) ==> (perm(PL_tree__0(res.m0.m1)) >= write)      // assert.failed|permission|:17|`two` returns without holding the tree `r->root->right` owns
    assert (res.m0 != null) ==> ((res.m0.m1 != null) ==> (perm(lvloc(block_of(res.m0.m1)).lv) == write))      // assert.failed|permission|:17|`two` returns, but this function does not hold the whole liveness cell of the allocation the tree `r->root->right` owns points to
    assert (res.m0 != null) ==> ((res.m0.m0 == null) || (res.m0.m0 != res.m0.m1))      // assert.failed|permission|:17|`two` returns while `r->root->left` and `r->root->right` point to the same node
    fold acc(PL_tree__0(res.m0), write)      // fold.failed|internal|:17|internal check: Viper's own fold of the tree `r->root` owns
  }
```

## (C2, payloads): a record handed over by its block site beside a list two deep  (`rows/pay2.c`, `f_run`)

Viper lines 235 to 250 (abbreviated as above): the payload separations stand behind the payload rows of the NESTED node and right before its `fold`; the root has none.
```
          assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> (lvloc(block_of(v_s__0.m0.m0.m1)) == loc(block_of(v_s__0.m0.m0.m1), (-2))))      // assert.failed|internal|:20|the liveness cell of a block is at slot -2
          assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m0.m1)).lv) == write))      // assert.failed|permission|:20|calls `take` without owning the whole allocation `s->head->next->rec` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
          assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> ((len(block_of(v_s__0.m0.m0.m1)) == 1) && (len(member(v_s__0.m0.m0.m1, 0)) == 1)))      // assert.failed|internal|:20|the lengths of a block
          assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> (!((perm(v_s__0.m0.m0.m1.m0) != write) || (perm(v_s__0.m0.m0.m1.d0) != write))))      // assert.failed|permission|:20|calls `take` without owning the whole allocation `s->head->next->rec` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
          assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> v_s__0.m0.m0.m1.d0)      // assert.failed|uninitialized|:20|calls `take`, which needs the list `s->head` owns, while `s->head->next->rec->id` has no value
          assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> (v_s__0.m0.m0.m1.d0 ==> (((-2147483648) <= v_s__0.m0.m0.m1.m0) && (v_s__0.m0.m0.m1.m0 <= 2147483647))))      // assert.failed|internal|:20|the range of the value under its flag
          assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> (block_of(v_s__0.m0.m0.m1) != block_of(v_s__0)))      // assert.failed|permission|:20|calls `take` with the allocation `s->head->next->rec` points to, but it may share a block with a block site of its `requires`
          assert (v_s__0.m0.m0 != null) ==> ((v_s__0.m0.m0.m1 != null) ==> (block_of(v_s__0.m0.m0.m1) != block_of(v_r__3)))      // assert.failed|permission|:20|calls `take` with the allocation `s->head->next->rec` points to, but it may share a block with a block site of its `requires`
          fold acc(PL_node__0(v_s__0.m0.m0), write)      // fold.failed|internal|:20|internal check: Viper's own fold of the list `s->head->next` owns
        }
        assert (v_s__0.m0 != null) ==> (perm(PL_node__0(v_s__0.m0.m0)) >= write)      // assert.failed|permission|:20|calls `take` without holding the list `s->head->next` owns
        assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m0 != null) ==> (perm(lvloc(block_of(v_s__0.m0.m0)).lv) == write))      // assert.failed|permission|:20|calls `take`, but this function does not hold the whole liveness cell of the allocation the list `s->head->next` owns points to
        assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m1 != null) ==> ((v_s__0.m0.m1 == null) || (((v_s__0.m0.m1 == loc(block_of(v_s__0.m0.m1), offset_of(v_s__0.m0.m1))) && (0 <= offset_of(v_s__0.m0.m1))) && (offset_of(v_s__0.m0.m1) <= len(blo ...      // assert.failed|internal|:20|calls `take` without owning the whole allocation `s->head->rec` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
        assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m1 != null) ==> (!((perm(loc(block_of(v_s__0.m0.m1), (-1)).tok) != write) || (!loc(block_of(v_s__0.m0.m1), (-1)).tok))))      // assert.failed|permission|:20|calls `take` without owning the whole allocation `s->head->rec` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
        assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m1 != null) ==> (offset_of(v_s__0.m0.m1) == 0))      // assert.failed|permission|:20|calls `take` without owning the whole allocation `s->head->rec` points to: `take` needs the list `s->head` owns, and cerastes folds the open nodes back on demand
        assert (v_s__0.m0 != null) ==> ((v_s__0.m0.m1 != null) ==> (lvloc(block_of(v_s__0.m0.m1)) == loc(block_of(v_s__0.m0.m1), (-2))))      // assert.failed|internal|:20|the liveness cell of a block is at slot -2
```
