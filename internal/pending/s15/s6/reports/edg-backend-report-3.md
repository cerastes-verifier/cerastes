# edg-backend report 3: the refusal's text, encoding.md (S15 session 6)
1. Done: the new text in `reject_unchecked_const_element_owns` (src/backend/encode.cpp), as briefed; tag, place and the other words unchanged.
2. Done: internal/encoding.md, "Members that are `const`", completed against lower.cpp and check.cpp: `fz_carr_<E>`, exits, `program_start` over arrays, element atoms, amounts, loop places and the kept-value row, the net, the map word (`alloc_arr_`, `fz_carr_`, member arrays).
3. Build of cerastes, cerastes-fe, cerastes-vir-selftest under the lock: rc 0, 0 warnings (S/edg-backend/build3.log).
4. cerastes-vir-selftest: 6214 lowering cases, 2012 rejection cases, 0 problems. format.sh --check: 190 files conform.
5. The 7 tests/memory/negative/const_mem_arr_reject_*.c without Silicon, c23 and c++20 (the two c-only in c23): 12 runs, every tag and line as expected (S/edg-backend/rej3.log).
6. Not run: Silicon, check.sh, the lint over the corpus. No counsel call.
7. To note (text kept as briefed): for an element with a `const` ARRAY member the advice "take one element, `cerastes_owns(*p)` with an `ensures`" cannot be followed, since a `const` array leaf is never restated (that contract is refused again, fail closed).
8. A second wording point: for a global's atom the message says `cerastes_reads(g)` and then `cerastes_owns(*p)`, where `p` stands for a pointer to one element.
