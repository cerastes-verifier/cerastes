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

## Addendum (question 1550, Audit J's pairs, lint, suites, docs)
- Flip done: `forall_member_reject_forms.c` line 1 is `rejected cerastes-unsupported_annotation @ L42`, Pins words added; both modes pass [R].
- 13 tests added from Audit J's pairs: `tests/memory/const_mem_forall_{leaf,bodyless,bodyless_reads,loop,loop_param,types}.c` and 7 `_wrong` in `negative/` (the heap one `c-only`). All pass; `const_mem_forall_*` + forms pin: 29 Viper files lint clean; `--check-headers` 16,061 ok [R]. Fixes of mine: a marker line, a `c-only` line, two files split for the 90 s limit, `loop_param` lost its `pure` call (96 s -> 19 s); the longest at load 50-75 was 84 s [R: S/joiner/audit-tests{,2}/times.txt].
- GAP, ours (not the join): the lint refuses right Viper for a global with a `const` member AND an array member lent by a function whose head has no word (`S/joiner/probes/gcall.c`; reproduces with frozen m5 + W's lint). The `glo`/`ng` part is cut from the two bodyless tests (orchestrator: noted for session 6).
- Lint files: J's four equal `git merge-file` of ours (w1 holds LINT8's final sha256s) with M4.5e3's; one append point (markers) [R].
- Merged lint: joined Viper 19,342 files clean; self-test 6,126 files clean but the expected "no MANIFEST" line [R].
- `build_docs`, `check_doc_examples` (and `--html`), `--check-headers`, `check_parts verify`: rc 0 [R].
- Suites, 8 shards: `test_lint_mutate` 233, 0 failures. `test_lint_viper` 3,563: one failure, from the test: `PartESarrGlobalTests...the_contract_length_facts_of_a_global...` called `block_row_problem` with `_ELEM_ARRAYS` left set by `PartECellAtomLeafCountTests.test_the_conjunct_must_be...` (both base tests; same two-test failure on unmerged 741cdcf216). Repaired in J: it sets and restores all six type tables. Class 12/12, pair OK; shard 0 rerun 446 ran, 0 failures [R]. `run_selftests.py` runs each class in its own process, so the full check did not meet it.
- Your question, can the rule be fooled in a real run: every unit reloads all type tables before its rules (`_load_tables`, also after an exception; `_ONLY_ALLOC` reset in `finally`; `_ENTRY_*` read only after set) [R: S/joiner/lintmerge/reach.py]. One exception in base code: `_allocation_variants` runs before that load and reaches `range_lens_members`, which reads the PREVIOUS file's `_ELEM_ARRAYS`, `_MATRIX_PAIRS`, `_SCALAR_ARRAY_COUNTS` [R: reach2.py]. It only groups structure types into variants: by reading, fail-closed [I]. Not changed; worth a row.

## For the merge commit: J against `git merge-tree 741cdcf216 155d4237e9` (tree d4b045b0c4) [R]
- TAKE J's: `src/backend/encode.cpp`, `src/vir/check.cpp`, `src/viper/selftest_cases114.inc`, `src/viper/selftest.cpp` (markers removed), `scripts/test_lint_viper.py` (markers removed + the test repair), `internal/encoding.md`, `tests/memory/negative/forall_member_reject_forms.c`, the 16 new `tests/memory/**/const_mem_*forall*` files.
- TAKE the merge-tree's (J is stale there, built on w1; J equals merge(w1, theirs)): `internal/decisions/0078-const-objects.md`, `internal/notes/m4.8.md`, `internal/questions.md`, `plan.md`, `internal/pending/s15/s5/**` (absent in J).
- Nothing else differs.
