# Part V: the emitted text of the inserted `if` blocks (il-analyst-b; side tree il-analyst-b/v-wt on f1 + the corrected reader patch edg-backend-b/part-v.patch + check.cpp/lower.cpp/vir.cpp)

Shape (one block per prefix, shortest first, no row, behind the root variable's own `unfold` block when the root is a node variable):
```
if (<G> && (perm(<first link cell of Vk>) == none) && (perm(Q(Vk)) >= write)) { unfold acc(Q(Vk), write) }
<G> = r != null, then per step i: (<G> && (perm(Ci) > none)) && (Vi != null)   (Ci: the cell loc(member(V(i-1), m_i), 0).v_<type>; V0 = r = the variable)
```
Parenthesised left-nested exactly as below. The map entry: `unfold.failed`, internal, "internal check: Viper's own unfold of the list `<chain text>` owns" (chain text `s->head->next`, the reader's; mutual pair: "nodes"), at the statement's position.

## loaded_read.c lines 47-50: one link from a holder s (s->head->value), one block, no root block
```
  v_s__0 := p_s__0
  if (((((v_s__0 != null) && (perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node)) >= write)) {
    unfold acc(PL_node__0(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node), write)
  }
```
## loaded_write.c lines 60-65: one link from a node variable n (n->next->value = v): root block, then the chain block
```
    if (((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_n__0)) >= write)) {
      unfold acc(PL_node__0(v_n__0), write)
    }
    if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__0, 0), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node)) >= write)) {
      unfold acc(PL_node__0(loc(member(v_n__0, 0), 0).v_ptr_struct_0_node), write)
    }
```
## loaded_three.c lines 56-61: one and two links from a holder (s->head->next->...)
```
  if (((((v_s__0 != null) && (perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node)) >= write)) {
    unfold acc(PL_node__0(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node), write)
  }
  if (((((((v_s__0 != null) && (perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node)) >= write)) {
    unfold acc(PL_node__0(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node), write)
  }
```
## loaded_three.c lines 96-98: three links from a holder (prefix 3 of s->head->next->next)
```
    if (((((((((v_s__0 != null) && (perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_s__0, 0), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) > none)) && (loc(member(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(loc(member(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node)) >= write)) {
      unfold acc(PL_node__0(loc(member(loc(member(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node, 0), 0).v_ptr_struct_0_node), write)
    }
```
## free_link.c lines 53-58: free(t->left): root block, then the chain block (tree, left)
```
    unfold acc(PL_tree__0(v_t__0), write)
  }
  if (((((v_t__0 != null) && (perm(loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree) > none)) && (loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree != null)) && (perm(loc(member(loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree, 0), 0).v_ptr_struct_0_tree) == none)) && (perm(PL_tree__0(loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree)) >= write)) {
    unfold acc(PL_tree__0(loc(member(v_t__0, 0), 0).v_ptr_struct_0_tree), write)
  }
  assert v_t__0 != null
```
