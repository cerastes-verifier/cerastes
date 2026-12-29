# mutator-tests3, report 1 (M4.5e3 session 5, phase B): parts 2 and 3 of the tests of Part A1. TESTS READY

S = W/build/m4.5e3/s5, A = S/a1-wt. Diff of my files: S/mutator-tests3/part.diff (28 files; `git -C W apply --check` passes at HEAD 155d4237e9). New files are `git add -N` in A; F-4's two files are deleted in A's working tree (not staged).
All on A's build of 22:03Z (gate open), real Silicon through memrun, `run_tests.py --jobs 2 --vpr-dir A/build/mt3/vpr` (the runner wants a `vpr` directory under its own build/).

## Outcomes (both modes c23, c++20)
- Positives `forall_argument_reads_{stack,loop,check,forms,roots}`: verified + native-ok (clang, GCC) on the first run. 11 to 21 s each.
- Must-fail `..._{unframed,uninit,post,loop,check,facts,first_element,global,overflow,pre}_wrong`: every pre-registered row, category and line.
  F-4: `first_element` permission L15, `global` check L20, as approved. No must-fail verified; no exit 3.
- Pins `..._reject_{forms,loaded,use}`: every row; the texts are A1's own (pointer, `old`, read-only, position, loaded-pointer 1987, index/`old` walk) or the older rule's where one stops first (application, quantifier as argument, callee's parameter).
- Gap drafts `forall_member_wf_{overflow,unframed}_wrong`, `pure_member_wf_precondition_wrong`: as pre-registered.
- Doc examples `memory/forall_count{,_error}.c`, `tutorial/arrays_stack{,_error}.c`: verified / postcondition L25, first run.
- Text-only and T-F watch files (8 files, 16 runs): 16 passed.
- `run_tests.py --check-headers`: 15761 of 15761 ok. Lint of the new programs' Viper: clean.
- test_run_tests.py: classes RealTreeTests DocumentationTests SourceBytesOfTestFilesTests DefaultPathsTests RealTagCoverageTests DriverCategoryDocsTests ok. Whole suite NOT run. No count pin needed a change.
- run_contracts levels 1, 2: NOT run, none of the new programs has a `main` (and `cerastes_forall` does not run: it gives true).
- Slowest: `pre_wrong`, 58 s one mode alone, 70 s both modes side by side, load 25 to 40. All others under 50 s.

## Corrections to the drafts after a first run (question 160); no existing expect line changed
1. `unframed_wrong`: extra `lifetime` at L44, `(void)n` in `pointer` used a pointer value that nothing holds (HEAD says the same of such a function: S/mutator-tests3/probe/unused_ptr.c). Use removed, parameter `[[maybe_unused]]`.
2. `reject_use`: the row `a[i + k]` was stopped by 0061 item 6 before A1's walk. Now `a[k + 1]` with `*k < 3`, which gets A1's index text.
3. `unframed_wrong`: added `loop_member` (a member count in a loop invariant, expect permission L97; one blank line removed so that the other lines stay).

## Carriers (planted by hand in the emitted c23 Viper; S/mutator-tests3/plant/)
| limit | test, row | planted fault | result |
|---|---|---|---|
| L1 f__wf framing | unframed `member` | argument's framing row blanked | that error gone, the other 6 stay: test red |
| L1 in a loop | unframed `loop_member` | the two framing rows blanked | still fails, now `uninitialized` at L97 (the flag row): red by category; it does not verify |
| L2 one ghost, two states | facts `pop_state` | post bound uses the pre ghost | error gone |
| L2 one ghost, two counts | facts `two_structs` | s's bound uses t's ghost | error gone |
| L3 return | post `raise_only` | `old` around the count in the assert and the ensures | error gone; in the assert alone Silicon's own postcondition check still fails |
| L3 call | pre `bad_raised` | `old` around the count in the assert row | Silicon's own precondition check fails on the next line (internal): red |
| L4 other structure's count | post `other_count` | t->top for s->top in the method | error gone |
L5: older, none asked. The loaded-pointer pin of lint-owner2 is `reject_loaded`.

## For the orchestrator
- Pages: the four examples are orphans (check_doc_examples: 4 problems, only these) until included. memory.adoc, `#quantifiers-members` region: forall_count.c `tag=source`, forall_count_error.c `tag=bad`.
  tutorial/arrays.adoc, after "Facts about structures in an array": arrays_stack.c `tag=source`, arrays_stack_error.c `tag=source`. Tool output (S/mutator-tests3/console/out.txt):
  `forall_count.c: verified (2 functions; ...)`; `forall_count_error.c:25: error: postcondition: the postcondition of `push` may not hold` + `:21: note: this is the postcondition`;
  `arrays_stack.c: verified (3 functions; ...)`; `arrays_stack_error.c:25:` and `:21:` as for forall_count_error.
- tests/README.md: one sentence in the `memory/` row.
- Fail closed, not A1's judgement to make: `cerastes_old(k)` of a value parameter inside a quantifier's function is refused as "`cerastes_old` of a place other than a parameter, ..." (seen in A's build, probe/oldv.c; not compared with HEAD).
Counsel calls: none. No process of mine is running.
