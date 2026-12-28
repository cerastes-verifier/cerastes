# joiner report 1 (S15 session 5, join with M4.5e3 session 4): join built and proved; ONE flip needs the owner before the merge commit

All paths under J = $S/j2-wt (S = .claude/worktrees/s15/build/s15/s5). Uncommitted; W is unchanged since snapshot w1 (c15f637a19) [R: hashed file by file].

## DECISION (I changed nothing; invariant 1) [R: run_tests, rej-out]
`tests/memory/negative/forall_member_reject_forms.c` (M4.5e3's) fails in both modes on the join: `// expect: rejected cerastes-unsupported_declaration @ L22` (`const int val[4]` member, refused before Part M) is missing, and the same function is now refused at L42 (`p->val` as the argument).
Proposed: that expect line becomes `// expect: rejected cerastes-unsupported_annotation @ L42`. The other 9 expect lines hold. This is the only differing tag/line in the 7,274 rejection runs.

## Changed by me (item: file:line, why)
1. `src/backend/encode.cpp` 2123 (`member_argument_admitted`: any `const` member step refuses), 2175 (`member_array_base_ok`, second gate on the VIR node), 2227-2250 (`const_member_field`, `member_through_const`), 2314 (refusal text for it).
2. `src/vir/check.cpp` 8708 (`member_array_root`: a `frozen_members` local is a root, a whole-frozen one is not), 8717 + 8748 (`through_const_member` in `array_argument`, fail closed).
3. `src/viper/selftest_cases114.inc` 1194-end: 6 lowering + 5 rejection cases. `internal/encoding.md` 1389: the `const`-step rule.
4. New tests: `tests/memory/const_mem_forall.c`, `negative/const_mem_forall_wrong.c`, `negative/const_mem_reject_forall_forms.c` (5 forms: check, invariant, pointer in a check, global in a contract, pure application).
- Without item 1 the unfixed join VERIFIED the pin `const_mem_reject_forall.c` (exit 0, c23) [R]. Without item 2 a right `check` over `s.m` was refused by check.cpp with three "not supported" texts (exit 2) [R].
- More of the kind: none found. Read: M4.5e3's lowering diff (no reader of `frozen` or of an amount; rows ask `wildcard`) [R/I]. Part P pointers (`cp`, `sq`, `gp`, `rp->m`, `&cp[1]`, `K`, `KR.m`; 21 probes) are all refused with diagnostics [R: S/joiner/probes]. Loops over a read-only and a written member array of such a local verify [R].

## Build and proof [R]
Self-test 6126 lowering + 1989 rejection cases, 0 problems; 6 new cases run in Silicon 6/6; `format.sh --check` clean.
Ownership (cmpjoin): VIR self-test 12,252 files: all their owner's but my 12. Viper 38,684: base 37,672, M4.5e3 240, ours 764, neither 8 (my two new tests). Rejection texts 7,274: base 7,076, M4.5e3 28, ours 172, neither 10:
my forms pin; `const_mem_reject_truth_cast_chain.c` (ours, newer than m5; same text from the m5 binary); `const_mem_reject_forall.c` (item 1's new text, tag and line as before); the flip above; `forall_reject_member_array_code.c` (they deleted it after their baseline).
Their side = m3-v0 plus their 34 later test files run by me with a copy of their frozen m3 binary (src unchanged after m3): list S/joiner/theirs34.list (2 doc examples, `forall_member_*`, `pure_member_*`, `pure_range_beside_struct*`, 2 `forall_global_contract_*`, `struct_array_reject_annotations.c`).
Tests: 50 chosen (30 theirs, 20 ours) x modes: 213 passed, 2 failed (the flip). Pin + 3 new: pass both modes (native-ok clang, GCC).

## For the merge commit
The merge of 155d4237e9 as in J (index still `UU` for `src/viper/selftest.cpp`, `scripts/test_lint_viper.py`: resolved in the tree, no markers) plus: encode.cpp, check.cpp, selftest_cases114.inc, encoding.md, the 3 new tests.
NOT run: merged lint over the whole tree (12 new files only: clean), lint suites, doc build, full tests. Counsel calls: none. My processes: none left. Proof: S/joiner/proof, cmp-{vpr,st,rej}.txt.
