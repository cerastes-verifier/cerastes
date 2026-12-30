# T5 report 1: all three items done; all green on frozen/j3; no wrong program verified; nothing committed, no HEAD expect: line changed
## Tests (W/tests/scalar; all 8 added to S/t-files.txt)
- negative/reject_library_class_storage_libstdcxx (L21-41): __aligned_membuf, _List_node, _Rb_tree_node of a result nested in itself
  (g++/clang 8/12, 24/32, 40/48), the write behind, and std::vector<Outer*> (a price: pointer argument, size the same for all).
- negative/reject_library_class_member_bits_libstdcxx: in_out_result with formatter (int, double) in both places; front end 20, all three 16.
- negative/reject_library_class_two_empties_libcxx: optional of optional / variant / pair(optional), write behind (clang 4, front end 3).
- negative/reject_library_tuple_of_empties_libstdcxx: tuple<less,greater>, <less,less>, <less,greater,int> (the price; compilers 2, 2, 8).
- library_class_size_optional_libstdcxx + negative/_wrong (10): nested optional 3/3/4, tuple/pair of empties that are accepted,
  _List_node<int> 24, incomplete argument passed by (unique_ptr<Later>, vector<Nested>). Values: g++-16, g++-15, clang-21 agree.
- library_class_size_empties_libcxx + negative/_wrong (5): over libc++ tuples of empties and in_out_result<char,formatter<int>> (20) accepted.
## The check (scripts/stdlib_values.txt, new group at the end)
- equal rows: the nodes' alignment, _List_node<int>, vector<nested>, nested optional (libstdc++), tuple/pair of empties, formatter result (libc++);
  3 `differ libstdc++` rows (membuf, _List_node, _Rb_tree_node), each tied to reject_library_class_storage_libstdcxx.
- NOT rows (front end alone differs, a row would be red): formatter result over libstdc++, nested optional over libc++: tests only.
- whole check on j3: 0 red, 58 known/differing; rows libstdc++-16 13580, libc++-21 12058, libstdc++-15 13536. rc 0.
- time: 12 min 27 s at -j 3 at load about 50 (1892 CPU-s). The 130 s / 8 jobs limit is NOT confirmed and looks doubtful: 1892/8 is 237 s
  (loaded CPU time, inflated); not measurable on this machine today. The new group alone: 44 CPU-s (16 s at -j 3).
- self-test test_stdlib_values.py on j3: 36 OK.
## Item 3 (j3, prover)
- t-files + t-files-x (61 files that exist): default 94 passed, 0 failed; libc++ 27 passed, 0 failed, 39 skipped.
- mutants of the two new positives: 122, 70 killed, 52 stillborn, 0 survivors. --check-headers ok (16616).
## For main (nothing blocks)
1. Whether std::unique_ptr<R>/vector<R> is refused (R a result nested in itself) depends on whether R is instantiated ANYWHERE in the file
   (the walk runs after parsing): accepted alone, refused beside sizeof(R) or a list node of R. Fail closed, right sizes either way; a price.
Counsel calls: 0. Probes, wrappers (sv.py, st.py, fm.py) and logs: S/test-mutator-T5/.
