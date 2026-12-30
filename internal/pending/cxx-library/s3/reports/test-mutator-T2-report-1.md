# test-mutator T2, report 1: all four items done. All new and part-S tests pass on frozen/xs1. No existing expect: line changed; nothing committed.
W = the cxx-library worktree. Lists: S/t-files-x.txt (16, C9), S/t-files.txt (+6 part-S pair tests).
## 1. C9 tests (tests/scalar, tests/annotations, `template_list_*`)
- must-fail: scalar/negative/template_list_computed(.cpp,_libcxx,_using,_using_declaration, _type_and_constant), annotations/negative/template_list_{old_explicit,contract_again}.
- must-verify + error twin: scalar/template_list_{everyday,everyday_libcxx,using_std,type_and_constant} + negative/*_wrong; annotations/template_list_contracts.
- strength: `base` VERIFIES every one of the 7 rejected files (all lines); `x2` (C9 alone) passes t-files-x (30 passed).
- part S (in t-files.txt): library_class_size_pair_{libstdcxx,libcxx} + _wrong; negative/reject_library_pair_computed_argument_{libstdcxx,libcxx}
  (a1/e1; libc++ uses `ffs`: its headers make the program's `abs` ambiguous_source_text). Both VERIFIED on frozen/s1 (part S without C9).
## What no program reaches (only selftest rows hold it; a finding for the record/page, not fixed)
- A computed array bound in a list (ii): every form I tried (about 20) is refused by an older encoder rule first. No test.
- `true` or a literal bound as an accepted argument: the encoder refuses such an instance anyway (decision 0024 item 6). Not in the positives.
- (iv) `old<int>` in an invariant/check is `old_outside_ensures` first; a header predicate in a check is `call_in_annotation`. Tested: old<int> in ensures, owns<int> in requires, ensures, invariant.
- (v) the record's `const decltype(hh(int{},1)) L` is refused by the C8 zero rule first; `hh(1L,1L)` verifies on x1. Tested instead: the same `std::add_const<int>::type` written twice (only (v) refuses it) and later3.
- Not tested: (i) open library namespace; search_constant depth 64.
## 2. Rows file
The six __arm_array_cookie rows are gone, comment lines in their place. stdlib_values.py -j 8: GREEN, 113 s, load 2.3 before and 9.1 after;
libstdc++-16 13528, libc++-21 12016, libstdc++-15 13484, 0 red. test_stdlib_values.py 37 OK. --check-headers 16593 ok.
## 3. Reruns and mutants (xs1)
- default pass 63/63, second pass --stdlib=libc++ 11/11 (29 tied files skipped, as designed). After that,
  only template_list_contracts.cpp changed; re-run 5/5 (default pass only).
- mutate.py: scalar verified tests 117 mutants, 101 killed, 16 stillborn, 0 survivors.
- annotations/template_list_contracts: 54 mutants, 31 killed, 12 stillborn, 11 survivors, no twin owed: 2 change the third seq element that
  first(2) drops; 2 delete `(void)n;`/`(void)p;`; 3 weaken a postcondition no caller uses; `i = 0 -> 1` returns the same 1; the invariant's
  `owns` is kept by the automatic memory invariant; 2 measure literals keep a decreasing bounded measure.
## 4. internal/pending/cxx-library/s3/values/ (136K: il-analyst-A's *.py, group.py, known-0043.txt, hdr.sh, hdr-times.txt, headers.txt, README of 5 lines). Untracked.
## Expect lines of NEW tests corrected after first runs
- All template_list and pair files' line numbers were set from their `<- here` marks. Real moves: using_std_wrong `compared` reports at `return 0;` (L20);
  contract_again's second error reports at the declaration line (joined onto one line); programs were reshaped where an older rule refused them.
Counsel calls: 0. No process of mine left; probes are in S/test-mutator-T2/. State: S/test-mutator-T2-state.md.
