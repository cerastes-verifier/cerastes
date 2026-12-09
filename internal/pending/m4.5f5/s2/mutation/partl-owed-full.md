# owed-full

221 valid mutants of 15 tests in 60 (class, row shape) groups (shape: the whole folded row); 43 groups are unkilled (no test of the set kills any mutant of the group): **0 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 43 are old (their shape occurs in `build/m4.5f5/s2/bB/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

No new unkilled group is owed.

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 9 | `assert v_s__1 != null` |
| assert-dropped | assert | 9 | `assert loc(member(v_s__1, 0), 0).d_ptr_struct_0_node` |
| guard-true | assert | 7 | `assert (v_next__1 != null) ==> (perm(lvloc(block_of(v_next__1)).lv) > none)` |
| bound-widened | assert | 6 | `assert ((true && true) && (((0 <= res) ? 1 : 0) != 0)) && (((res <= p_k__1) ? 1 : 0) != 0)` |
| conjunct-dropped | assert | 6 | `assert ((true && true) && (((0 <= res) ? 1 : 0) != 0)) && (((res <= p_k__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 5 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(v_s__1, 0), 0).v_ptr_s` |
| assert-dropped | assert | 5 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> ((loc(member(loc(member(v_s__1, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 5 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (perm(PL_node__0(loc(member(loc(member(v_s__1, 0), 0)` |
| assert-dropped | assert | 5 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> loc(member(loc(member(v_s__1, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 5 | `assert forperm x: Ref [PL_node__0(x)] :: x == null` |
| assert-dropped | assert | 5 | `assert perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none` |
| assert-dropped | assert | 4 | `assert !((perm(loc(block_of(v_s__1), (-1)).tok) != write) // (!loc(block_of(v_s__1), (-1)).tok))` |
| assert-dropped | assert | 4 | `assert !((perm(loc(member(v_s__1, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(v_s__1, 0), 0).d_ptr_struct_` |
| assert-dropped | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(v_s__1, 0), 0).v_ptr_s` |
| assert-dropped | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (block_of(loc(member(v_s__1, 0), 0).v_ptr_struct_0_no` |
| assert-dropped | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(v_s__1, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(v_s__1, 0), 0).v_ptr_` |
| assert-dropped | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> loc(member(loc(member(v_s__1, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 4 | `assert offset_of(v_s__1) == 0` |
| assert-dropped | assert | 4 | `assert perm(PL_node__0(loc(member(v_s__1, 0), 0).v_ptr_struct_0_node)) >= write` |
| assert-dropped | assert | 4 | `assert perm(lvloc(block_of(v_s__1)).lv) == write` |
| guard-true | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(block_of(loc(member(v_s__1, 0), 0).v_ptr` |
| guard-true | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (block_of(loc(member(v_s__1, 0), 0).v_ptr_struct_0_no` |
| guard-true | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(v_s__1, 0), 0).v_ptr_struct_0_n` |
| guard-true | assert | 4 | `assert (loc(member(v_s__1, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(v_s__1, 0), 0).v_ptr_` |
| assert-dropped | assert | 3 | `assert ((true && true) && (((0 <= res) ? 1 : 0) != 0)) && (((res <= p_k__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 3 | `assert false` |
| assert-dropped | assert | 3 | `assert forperm t: Ref [t.tok] :: (offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))` |
| conjunct-dropped | assert | 3 | `assert forperm t: Ref [t.tok] :: (offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))` |
| guard-true | assert | 3 | `assert (!(t__0 == null)) ==> (!((perm(loc(member(t__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(t__0, 0` |
| assert-dropped | assert | 2 | `assert (!(t__0 == null)) ==> (perm(lvloc(block_of(t__0)).lv) == write)` |
| bound-widened | assert | 2 | `assert ((v_s__1 == null) // (((v_s__1 == loc(block_of(v_s__1), offset_of(v_s__1))) && (0 <= offset_of(v_s__1))) && (offs` |
| conjunct-dropped | assert | 2 | `assert ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0` |
| conjunct-dropped | assert | 2 | `assert ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0` |
| conjunct-dropped | assert | 2 | `assert ((v_s__1 == null) // (((v_s__1 == loc(block_of(v_s__1), offset_of(v_s__1))) && (0 <= offset_of(v_s__1))) && (offs` |
| guard-true | assert | 2 | `assert (!(t__0 == null)) ==> (!((perm(loc(block_of(t__0), (-1)).tok) != write) // (!loc(block_of(t__0), (-1)).tok)))` |
| guard-true | assert | 2 | `assert (!(t__0 == null)) ==> (!((perm(loc(member(t__0, 1), 0).v_int) != write) // (perm(loc(member(t__0, 1), 0).d_int) !` |
| guard-true | assert | 2 | `assert (!(t__0 == null)) ==> (offset_of(t__0) == 0)` |
| guard-true | assert | 2 | `assert (!(t__0 == null)) ==> (perm(lvloc(block_of(t__0)).lv) == write)` |
| assert-dropped | assert | 1 | `assert ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0` |
| assert-dropped | assert | 1 | `assert ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0` |
| assert-dropped | assert | 1 | `assert ((v_s__1 == null) // (((v_s__1 == loc(block_of(v_s__1), offset_of(v_s__1))) && (0 <= offset_of(v_s__1))) && (offs` |
| assert-dropped | assert | 1 | `assert (loc(member(p_f__0, 0), 0).v_ptr_struct_0_tree != null) ==> ((loc(member(loc(member(p_f__0, 0), 0).v_ptr_struct_0` |
