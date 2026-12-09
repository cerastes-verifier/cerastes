# lane-i3-owed

405 valid mutants of 12 tests in 55 (class, row shape) groups (shape: the whole folded row); 36 groups are unkilled (no test of the set kills any mutant of the group): **0 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 36 are old (their shape occurs in `/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5f5/build/m4.5f5/s3/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

No new unkilled group is owed.

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 15 | `assert p_s__0 != null` |
| assert-dropped | assert | 15 | `assert loc(member(p_s__0, 0), 0).d_ptr_struct_0_node` |
| assert-dropped | assert | 11 | `assert !((perm(loc(block_of(p_s__0), (-1)).tok) != write) // (!loc(block_of(p_s__0), (-1)).tok))` |
| assert-dropped | assert | 11 | `assert !((perm(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(p_s__0, 0), 0).d_ptr_struct_` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(p_s__0, 0), 0).v_ptr_s` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(member(loc(member(p_s__0, 0), 0).v_ptr_s` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> ((loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (block_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_no` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(PL_node__0(loc(member(loc(member(p_s__0, 0), 0)` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (perm(lvloc(block_of(loc(member(p_s__0, 0), 0).v_ptr_` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> loc(member(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 11 | `assert offset_of(p_s__0) == 0` |
| assert-dropped | assert | 11 | `assert perm(PL_node__0(loc(member(p_s__0, 0), 0).v_ptr_struct_0_node)) >= write` |
| assert-dropped | assert | 11 | `assert perm(lvloc(block_of(p_s__0)).lv) == write` |
| guard-true | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (!((perm(loc(block_of(loc(member(p_s__0, 0), 0).v_ptr` |
| guard-true | assert | 11 | `assert (loc(member(p_s__0, 0), 0).v_ptr_struct_0_node != null) ==> (offset_of(loc(member(p_s__0, 0), 0).v_ptr_struct_0_n` |
| assert-dropped | assert | 4 | `assert perm(loc(member(v_s__0, 0), 0).v_ptr_struct_0_node) > none` |
| bound-widened | assert | 4 | `assert ((true && true) && (((0 <= res) ? 1 : 0) != 0)) && (((res <= p_k__1) ? 1 : 0) != 0)` |
| conjunct-dropped | assert | 4 | `assert ((true && true) && (((0 <= res) ? 1 : 0) != 0)) && (((res <= p_k__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 3 | `assert false` |
| guard-true | assert | 3 | `assert (t__2 != null) ==> (perm(lvloc(block_of(t__2)).lv) > none)` |
| assert-dropped | assert | 2 | `assert ((true && true) && (((0 <= res) ? 1 : 0) != 0)) && (((res <= p_k__1) ? 1 : 0) != 0)` |
| assert-dropped | assert | 2 | `assert forperm t: Ref [t.tok] :: (offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))` |
| conjunct-dropped | assert | 2 | `assert ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0` |
| conjunct-dropped | assert | 2 | `assert forperm t: Ref [t.tok] :: (offset_of(p_s__0) == 0) && (t == loc(block_of(p_s__0), (-1)))` |
| assert-dropped | assert | 1 | `assert (!(t__0 == null)) ==> (!((perm(loc(member(t__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(t__0, 0` |
| assert-dropped | assert | 1 | `assert (!(t__0 == null)) ==> (perm(lvloc(block_of(t__0)).lv) == write)` |
| assert-dropped | assert | 1 | `assert ((t__0 == null) // (((t__0 == loc(block_of(t__0), offset_of(t__0))) && (0 <= offset_of(t__0))) && (offset_of(t__0` |
| assert-dropped | assert | 1 | `assert forperm x: Ref [PL_node__0(x)] :: x == null` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (!((perm(loc(block_of(t__0), (-1)).tok) != write) // (!loc(block_of(t__0), (-1)).tok)))` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (!((perm(loc(member(t__0, 0), 0).v_ptr_struct_0_node) != write) // (perm(loc(member(t__0, 0` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (!((perm(loc(member(t__0, 1), 0).v_int) != write) // (perm(loc(member(t__0, 1), 0).d_int) !` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (offset_of(t__0) == 0)` |
| guard-true | assert | 1 | `assert (!(t__0 == null)) ==> (perm(lvloc(block_of(t__0)).lv) == write)` |
