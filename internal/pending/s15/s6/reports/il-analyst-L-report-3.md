# il-analyst-L report 3: E's word on alloc_arr_<E>
Done in `const_leaf_words` (W src/vir/lower.cpp): a local array of E that is not `const` as a whole (`!(frozen && !frozen_members)`) puts E's word on `alloc_arr_<E>`; no freeze site is read.
Changed head: `method alloc_arr_struct_0_item(n: Int) returns (r: Ref) // cerastes:const-leaves struct_0_item=0:int` in self-test `const_arr_{local,local_store,loop,loop_lent,range,range_after,range_store}` and probe `b/c3.c`.
Unchanged: a file with only `const struct item a[2]` (`b/co.c`) is byte-identical to the frozen base's Viper.
Build rc 0 (no warning); self-test 0 problems, the base's 12402 files identical; clang-format clean; lint of the 13 `const_arr_*` and of c1, c3, p1, co: clean.
Not run: Silicon again (a head comment only), check.sh, the lint over the corpus. W's live build is done and free.
