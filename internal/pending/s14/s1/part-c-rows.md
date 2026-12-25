# Part C: the emitted form of a head `unfold` (il-analyst-l-c, record 0077 item 10), for the lint-owner

Side tree `il-analyst-l-c-wt` (k1 207386f912 + edg-backend's partc.patch + this agent's lower.cpp). Self-test files: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s14/build/s14/s1/il-analyst-l-c/st/s14c_*.vpr` (+ `.map`).

## Shape and place
- A head `unfold` is the ordinary inserted `unfold` of record 0071 item 6 (0073 item 18 for a chain), the same guard and map row as anywhere else: nothing new in its text.
- Place: in a kept walk's `while` body, after `w_p_N := v` (and after the resets and case splits of the loop's prologue) and BEFORE the condition's own rows and the test `if (!<cond>) { goto l_brk__k }`.
  Today nothing else emits an `unfold` there (other loops are refused when their condition dereferences a list node). The condition's rows, the test, then the body follow.
- A `for` step's `unfold` stands in the step: after `label l_cont__k` and before `v := v->next`.
- The test's exit (`goto l_brk__k`) leaves with the node(s) open; no step there; the give-back's fold on demand closes them.

## Cursor and chain (`s14c_walk_cond_chain.vpr`, lines 149-171)
```
  {
    w_p_0 := v_n__0
    if (((v_n__0 != null) && (perm(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_n__0)) >= write)) {
      unfold acc(PL_node__0(v_n__0), write)
    }
    if (((((v_n__0 != null) && (perm(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node) > none)) && (loc(member(v_n__0, 1), 0).v_ptr_struct_0_node != null)) && (perm(loc(member(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node, 1), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node)) >= write)) {
      unfold acc(PL_node__0(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node), write)
    }
    assert v_n__0 != null
    assert perm(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node) > none
    assert loc(member(v_n__0, 1), 0).d_ptr_struct_0_node
    t__0 := loc(member(v_n__0, 1), 0).v_ptr_struct_0_node
    assert (t__0 != null) ==> (perm(lvloc(block_of(t__0)).lv) > none)
    assert (t__0 != null) ==> (v_n__0 != null)
    assert (t__0 != null) ==> (perm(loc(member(v_n__0, 1), 0).v_ptr_struct_0_node) > none)
    assert (t__0 != null) ==> loc(member(v_n__0, 1), 0).d_ptr_struct_0_node
    t__1 := (t__0 != null) ? loc(member(v_n__0, 1), 0).v_ptr_struct_0_node : null
    assert (t__0 != null) ==> (t__1 != null)
    assert (t__0 != null) ==> (perm(loc(member(t__1, 0), 0).v_int) > none)
    assert (t__0 != null) ==> loc(member(t__1, 0), 0).d_int
    if (!((t__0 != null) && (loc(member(t__1, 0), 0).v_int != 0))) {
      goto l_brk__1
    }
```
Map rows of the two `unfold` lines (vpr line, id, category, file, VIR line, col, message):
```
152	unfold.failed	internal	t.c	71	3	internal check: Viper's own unfold of the list `n` owns
155	unfold.failed	internal	t.c	76	3	internal check: Viper's own unfold of the list `n->next` owns
```

## The `for` step (`s14c_walk_for_step.vpr`, lines 140-152)
```
    if (loc(member(v_p__1, 0), 0).v_int != 0) {
      goto l_cont__1
    }
    label l_cont__1
    if (((v_p__1 != null) && (perm(loc(member(v_p__1, 1), 0).v_ptr_struct_0_node) == none)) && (perm(PL_node__0(v_p__1)) >= write)) {
      unfold acc(PL_node__0(v_p__1), write)
    }
    assert v_p__1 != null
    assert perm(loc(member(v_p__1, 1), 0).v_ptr_struct_0_node) > none
    assert loc(member(v_p__1, 1), 0).d_ptr_struct_0_node
    t__0 := loc(member(v_p__1, 1), 0).v_ptr_struct_0_node
    assert (t__0 != null) ==> (perm(lvloc(block_of(t__0)).lv) > none)
    v_p__1 := t__0
```
