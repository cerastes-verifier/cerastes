# owed

558 valid mutants of 18 tests in 121 (class, row shape) groups (shape: the whole folded row); 109 groups are unkilled (no test of the set kills any mutant of the group): **0 are NEW** (record 0067 item 10: closed before the part's commit by a twin or a stated reason) and 109 are old (their shape occurs in `build/m4.5f5/s4/base/vpr`: M4.8's list).

A survivor is a mutant after which Silicon reports exactly the base's errors.

No new unkilled group is owed.

## Old shapes (not owed; M4.8's list)

| class | row | survived | example |
|---|---|---|---|
| assert-dropped | assert | 15 | `assert (v_root__0 != null) ==> (!((perm(loc(member(v_root__0, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(` |
| assert-dropped | assert | 15 | `assert (v_root__0 != null) ==> ((loc(member(v_root__0, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(` |
| assert-dropped | assert | 15 | `assert (v_root__0 != null) ==> loc(member(v_root__0, 0), 0).d_ptr_struct_0_tree` |
| guard-true | assert | 15 | `assert (v_root__0 != null) ==> (!((perm(loc(member(v_root__0, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(` |
| guard-true | assert | 15 | `assert (v_root__0 != null) ==> ((loc(member(v_root__0, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(` |
| assert-dropped | assert | 11 | `assert (v_root__0 != null) ==> (perm(PL_tree__0(loc(member(v_root__0, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| assert-dropped | assert | 11 | `assert (v_root__0 != null) ==> (perm(lvloc(block_of(v_root__0)).lv) > none)` |
| guard-true | assert | 11 | `assert (v_root__0 != null) ==> (perm(PL_tree__0(loc(member(v_root__0, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| bound-widened | assert | 10 | `assert ((v_root__0 == null) // (((v_root__0 == loc(block_of(v_root__0), offset_of(v_root__0))) && (0 <= offset_of(v_root` |
| conjunct-dropped | assert | 10 | `assert ((v_root__0 == null) // (((v_root__0 == loc(block_of(v_root__0), offset_of(v_root__0))) && (0 <= offset_of(v_root` |
| assert-dropped | assert | 8 | `assert (v_root__0 != null) ==> (!((perm(loc(member(v_root__0, 2), 0).v_int) != write) // (perm(loc(member(v_root__0, 2),` |
| assert-dropped | assert | 8 | `assert (v_e__0 != null) ==> ((loc(member(v_e__0, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(member(loc(membe` |
| assert-dropped | assert | 8 | `assert (v_e__0 != null) ==> ((loc(member(v_e__0, 1), 0).v_ptr_struct_0_record != null) ==> loc(member(loc(member(v_e__0,` |
| assert-dropped | assert | 8 | `assert (v_root__0 != null) ==> (offset_of(v_root__0) == 0)` |
| assert-dropped | assert | 8 | `assert (v_root__0 != null) ==> loc(member(v_root__0, 2), 0).d_int` |
| assert-dropped | assert | 8 | `assert (res != null) ==> (!((perm(loc(member(res, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(res, 0), 0).` |
| assert-dropped | assert | 8 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member(res, ` |
| assert-dropped | assert | 8 | `assert (res != null) ==> loc(member(res, 0), 0).d_ptr_struct_0_tree` |
| assert-dropped | assert | 8 | `assert perm(PL_tree__0(v_root__0)) >= write` |
| bound-widened | assert | 8 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 8 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| conjunct-dropped | assert | 8 | `assert true && (((res != null) ? 1 : 0) != 0)` |
| guard-true | assert | 8 | `assert (v_root__0 != null) ==> (!((perm(loc(block_of(v_root__0), (-1)).tok) != write) // (!loc(block_of(v_root__0), (-1)` |
| guard-true | assert | 8 | `assert (v_root__0 != null) ==> (!((perm(loc(member(v_root__0, 2), 0).v_int) != write) // (perm(loc(member(v_root__0, 2),` |
| guard-true | assert | 8 | `assert (v_e__0 != null) ==> ((loc(member(v_e__0, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(member(loc(membe` |
| guard-true | assert | 8 | `assert (v_root__0 != null) ==> (offset_of(v_root__0) == 0)` |
| guard-true | assert | 8 | `assert (res != null) ==> (!((perm(loc(member(res, 0), 0).v_ptr_struct_0_tree) != write) // (perm(loc(member(res, 0), 0).` |
| guard-true | assert | 8 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree != null) ==> (perm(lvloc(block_of(loc(member(res, ` |
| guard-true | assert | 8 | `assert (res != null) ==> loc(member(res, 0), 0).d_ptr_struct_0_tree` |
| assert-dropped | assert | 6 | `assert (res != null) ==> (perm(PL_tree__0(loc(member(res, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| guard-true | assert | 6 | `assert (res != null) ==> (perm(PL_tree__0(loc(member(res, 0), 0).v_ptr_struct_0_tree)) >= write)` |
| assert-dropped | assert | 5 | `assert ((v_root__0 == null) // (((v_root__0 == loc(block_of(v_root__0), offset_of(v_root__0))) && (0 <= offset_of(v_root` |
| assert-dropped | assert | 4 | `assert ((res == null) // (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= l` |
| assert-dropped | assert | 4 | `assert (v_e__0 != null) ==> ((loc(member(v_e__0, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(block_of(loc(mem` |
| assert-dropped | assert | 4 | `assert (v_e__0 != null) ==> ((loc(member(v_e__0, 1), 0).v_ptr_struct_0_record != null) ==> (offset_of(loc(member(v_e__0,` |
| assert-dropped | assert | 4 | `assert (res != null) ==> (!((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-1)).tok)))` |
| assert-dropped | assert | 4 | `assert (res != null) ==> (!((perm(loc(member(res, 2), 0).v_int) != write) // (perm(loc(member(res, 2), 0).d_int) != writ` |
| assert-dropped | assert | 4 | `assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(member(loc(member(res,` |
| assert-dropped | assert | 4 | `assert (res != null) ==> (offset_of(res) == 0)` |
| assert-dropped | assert | 4 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| assert-dropped | assert | 4 | `assert (res != null) ==> loc(member(res, 2), 0).d_int` |
| assert-dropped | assert | 4 | `assert perm(PL_tree__0(res)) >= write` |
| assert-dropped | assert | 4 | `assert true && (((res != null) ? 1 : 0) != 0)` |
| bound-widened | assert | 4 | `assert ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((loc(member(v_c__1, 1), ` |
| bound-widened | assert | 4 | `assert ((v_b__1 == null) // (((v_b__1 == loc(block_of(v_b__1), offset_of(v_b__1))) && (0 <= offset_of(v_b__1))) && (offs` |
| conjunct-dropped | assert | 4 | `assert ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((loc(member(v_c__1, 1), ` |
| conjunct-dropped | assert | 4 | `assert ((v_b__1 == null) // (((v_b__1 == loc(block_of(v_b__1), offset_of(v_b__1))) && (0 <= offset_of(v_b__1))) && (offs` |
| guard-true | assert | 4 | `assert (v_e__0 != null) ==> ((loc(member(v_e__0, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(block_of(loc(mem` |
| guard-true | assert | 4 | `assert (v_e__0 != null) ==> ((loc(member(v_e__0, 1), 0).v_ptr_struct_0_record != null) ==> (offset_of(loc(member(v_e__0,` |
| guard-true | assert | 4 | `assert (res != null) ==> (!((perm(loc(block_of(res), (-1)).tok) != write) // (!loc(block_of(res), (-1)).tok)))` |
| guard-true | assert | 4 | `assert (res != null) ==> (!((perm(loc(member(res, 2), 0).v_int) != write) // (perm(loc(member(res, 2), 0).d_int) != writ` |
| guard-true | assert | 4 | `assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(member(loc(member(res,` |
| guard-true | assert | 4 | `assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_record != null) ==> loc(member(loc(member(res, 1), 0).v` |
| guard-true | assert | 4 | `assert (res != null) ==> (offset_of(res) == 0)` |
| guard-true | assert | 4 | `assert (res != null) ==> (perm(lvloc(block_of(res)).lv) == write)` |
| guard-true | assert | 4 | `assert (res != null) ==> loc(member(res, 2), 0).d_int` |
| assert-dropped | assert | 3 | `assert (v_root__0 != null) ==> ((loc(member(v_root__0, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(v_root__0, 0),` |
| guard-true | assert | 3 | `assert (v_root__0 != null) ==> ((loc(member(v_root__0, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(v_root__0, 0),` |
| assert-dropped | assert | 2 | `assert ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((loc(member(v_c__1, 1), ` |
| assert-dropped | assert | 2 | `assert ((v_b__1 == null) // (((v_b__1 == loc(block_of(v_b__1), offset_of(v_b__1))) && (0 <= offset_of(v_b__1))) && (offs` |
| assert-dropped | assert | 2 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (!((perm(loc(member(loc(member(v_b__1, 0), 0).v_ptr_s` |
| assert-dropped | assert | 2 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> ((loc(member(loc(member(v_b__1, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 2 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (perm(PL_item__1(loc(member(loc(member(v_b__1, 0), 0)` |
| assert-dropped | assert | 2 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> loc(member(loc(member(v_b__1, 0), 0).v_ptr_struct_0_i` |
| assert-dropped | assert | 2 | `assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(block_of(loc(member(re` |
| assert-dropped | assert | 2 | `assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_record != null) ==> (offset_of(loc(member(res, 1), 0).v` |
| assert-dropped | assert | 2 | `assert forperm x: Ref [PL_entry__0(x)] :: (x == null) // (x == v_e__0)` |
| bound-widened | invariant | 2 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) && true` |
| bound-widened | invariant | 2 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (((loc(member(v_c__1, ` |
| conjunct-dropped | assert | 2 | `assert (((((loc(member(v_c__1, 1), 0) == loc(member(v_c__1, 1), 0)) && (kv_h1_m1__0 > none)) ? loc(member(v_c__1, 1), 0)` |
| conjunct-dropped | invariant | 2 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) && true` |
| guard-true | assert | 2 | `assert ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> ((loc(member(v_c__1, 1), ` |
| guard-true | assert | 2 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (!((perm(loc(member(loc(member(v_b__1, 0), 0).v_ptr_s` |
| guard-true | assert | 2 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> ((loc(member(loc(member(v_b__1, 0), 0).v_ptr_struct_0` |
| guard-true | assert | 2 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (perm(PL_item__1(loc(member(loc(member(v_b__1, 0), 0)` |
| guard-true | assert | 2 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> loc(member(loc(member(v_b__1, 0), 0).v_ptr_struct_0_i` |
| guard-true | assert | 2 | `assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_record != null) ==> (!((perm(loc(block_of(loc(member(re` |
| guard-true | assert | 2 | `assert (res != null) ==> ((loc(member(res, 1), 0).v_ptr_struct_0_record != null) ==> (offset_of(loc(member(res, 1), 0).v` |
| guard-true | assert | 2 | `assert (res != null) ==> ((loc(member(res, 0), 0).v_ptr_struct_0_tree == null) // (loc(member(res, 0), 0).v_ptr_struct_0` |
| assert-dropped | assert | 1 | `assert !((perm(loc(block_of(v_b__1), (-1)).tok) != write) // (!loc(block_of(v_b__1), (-1)).tok))` |
| assert-dropped | assert | 1 | `assert !((perm(loc(member(v_b__1, 0), 0).v_ptr_struct_0_item) != write) // (perm(loc(member(v_b__1, 0), 0).d_ptr_struct_` |
| assert-dropped | assert | 1 | `assert !((perm(loc(member(v_b__1, 1), 0).v_int) != write) // (perm(loc(member(v_b__1, 1), 0).d_int) != write))` |
| assert-dropped | assert | 1 | `assert (((((loc(member(v_c__1, 1), 0) == loc(member(v_c__1, 1), 0)) && (kv_h1_m1__0 > none)) ? loc(member(v_c__1, 1), 0)` |
| assert-dropped | assert | 1 | `assert (((loc(member(v_c__1, 1), 0) == loc(member(v_c__1, 1), 0)) && (kv_h1_m1__0 > none)) ? loc(member(v_c__1, 1), 0).v` |
| assert-dropped | assert | 1 | `assert ((v_c__1 != null) ==> (lvloc(block_of(((loc(member(v_c__1, 1), 0) == loc(member(v_c__1, 1), 0)) && (kv_h1_m1__0 >` |
| assert-dropped | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (!((perm(loc(block_of(loc(member(v_b__1, 0), 0).v_ptr` |
| assert-dropped | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (!((perm(loc(member(loc(member(v_b__1, 0), 0).v_ptr_s` |
| assert-dropped | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (block_of(loc(member(v_b__1, 0), 0).v_ptr_struct_0_it` |
| assert-dropped | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (offset_of(loc(member(v_b__1, 0), 0).v_ptr_struct_0_i` |
| assert-dropped | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (perm(lvloc(block_of(loc(member(v_b__1, 0), 0).v_ptr_` |
| assert-dropped | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> loc(member(loc(member(v_b__1, 0), 0).v_ptr_struct_0_i` |
| assert-dropped | assert | 1 | `assert v_b__1 != null` |
| assert-dropped | assert | 1 | `assert loc(member(v_b__1, 0), 0).d_ptr_struct_0_item` |
| assert-dropped | assert | 1 | `assert loc(member(v_b__1, 1), 0).d_int` |
| assert-dropped | assert | 1 | `assert offset_of(((loc(member(v_c__1, 1), 0) == loc(member(v_c__1, 1), 0)) && (kv_h1_m1__0 > none)) ? loc(member(v_c__1,` |
| assert-dropped | assert | 1 | `assert offset_of(v_b__1) == 0` |
| assert-dropped | assert | 1 | `assert perm(PL_item__1(loc(member(v_b__1, 0), 0).v_ptr_struct_0_item)) >= write` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(((loc(member(v_c__1, 1), 0) == loc(member(v_c__1, 1), 0)) && (kv_h1_m1__0 > none)) ? loc(memb` |
| assert-dropped | assert | 1 | `assert perm(lvloc(block_of(v_b__1)).lv) == write` |
| clause-dropped | invariant | 1 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) && true` |
| clause-dropped | invariant | 1 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (((loc(member(v_c__1, ` |
| guard-true | assert | 1 | `assert ((v_c__1 != null) ==> (lvloc(block_of(((loc(member(v_c__1, 1), 0) == loc(member(v_c__1, 1), 0)) && (kv_h1_m1__0 >` |
| guard-true | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (!((perm(loc(block_of(loc(member(v_b__1, 0), 0).v_ptr` |
| guard-true | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (!((perm(loc(member(loc(member(v_b__1, 0), 0).v_ptr_s` |
| guard-true | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (block_of(loc(member(v_b__1, 0), 0).v_ptr_struct_0_it` |
| guard-true | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (offset_of(loc(member(v_b__1, 0), 0).v_ptr_struct_0_i` |
| guard-true | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> (perm(lvloc(block_of(loc(member(v_b__1, 0), 0).v_ptr_` |
| guard-true | assert | 1 | `assert (loc(member(v_b__1, 0), 0).v_ptr_struct_0_item != null) ==> loc(member(loc(member(v_b__1, 0), 0).v_ptr_struct_0_i` |
| guard-true | invariant | 1 | `invariant ((((((0 <= v_i__3) ? 1 : 0) != 0) && (((v_i__3 <= 3) ? 1 : 0) != 0)) ? 1 : 0) != 0) ==> (((loc(member(v_c__1, ` |
