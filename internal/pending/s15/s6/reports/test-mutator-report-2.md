test-mutator report 2 (S15 session 6), 2026-12-29 ~18:05Z. W = .claude/worktrees/s15, S = W/build/s15/s6.

OUTCOME: Part E's tests stand in the tree (70 new files under tests/memory, 1 doc example; viper_mutate patterns). Nothing wrong verified, no right
program ends in an internal error. All new tests give their expect lines on S/frozen/e1 in every mode they list (final: test-mutator/final,
re-run of 9 corrected files: final2). Two programs ran past 300 s (below).

THE ORCHESTRATOR'S MESSAGE (lint-owner)
(1) const_mem_arr_ranges.c: `cg` is now lent to `first_id`, whose `requires` reads no element. Lowered with the current build/cerastes (12:57),
    `ranges` and `local` are lint-clean in both modes. Lowered with e1 the lint says `alloc_arr_struct_0_item` lacks its `const-leaves` word (e1 is older than the lint).
(2) The rejections (const_whole, result c23; forall, forall_loop, loop, tag, static c++20) were MY unfinished edit, not a refusal of a form: for
    native-ok I had added `(void)x;` of an array or structure, which cerastes refuses (unsupported_expression; same on the base without `const`).
    Each now reads one value instead. All re-run: as expected.

PINS (plan §2; working tree, not staged)
- verified in both modes, moved to tests/memory/const_mem_arr_decl_{local,member,owns_range,reads_range}.c, each with a twin _wrong.c.
- const_mem_reject_array_global.c: `permission` at L19 (f holds nothing of g) -> deleted; const_mem_arr_static*.c hold the form.
- const_mem_reject_array_heap.c and const_mem_reject_owning_range.c: unchanged.

WHAT IS NEW beside the converted drafts (all const_mem_arr_*): atoms(+_store), const_whole(+_store), by_value(+_wrong), result(+_wrong, c-only),
tag(+_store), two(+_wrong), loop_forgets(+_wrong: local, owns_range parameter, element atom, member-array atom, global, inner loop),
forall_loop(+_wrong), program_start_{global,static}_member, reject_member_const_{array,shelf}; reject_bodyless/_contract_type now have 7 forms;
reject_body_owning (was body_owning, question 1561); const_mem_forall_global(+_wrong) from e2.c.

CHANGES TO LOOK AT
- doc/.../examples/memory/const_member_array.c: `(void)n;` added in `sell` (native-ok: unused parameter). It shows on the page.
- e2.c's global is `static` in the test: in c++20 `main` does not know the values of a global with external linkage (base too).
- by-value result is c-only: C++ refuses `return t;` of a struct with a nested `const` member (base too; older limit).
- "unsaid through a call by pointer" is unreachable: a contract type that holds a `const` leaf is refused, already for session 5's `owns(*p)`. No test.
- const_whole_store's global store goes through a pointer local (the cast of `&cg...` itself is refused).
- A function without a body that nothing calls and that has no struct pointer parameter is never read; reject_bodyless calls the three.

SLOW (fail closed, exit 3 at 300 s)
- const_mem_arr_two.c with its three calls (six arrays, all-`const` element) in one `main`: right program, no answer in 300 s. Each call alone 16-22 s;
  one function a call, as the test is now, 30 s. The same program without `const` also runs past 300 s on e1 AND on the base: not Part E's.
  Programs: test-mutator/nc3/src/nc.c, base log nc3/base.log.
- The first wrong twin of unchecked_ways_out (the whole positive with one wrong check; positive 40 s) ran past 300 s; the twin is now minimal.
Longest final tests: loop_forgets(+_wrong) 55-80 s each mode. Nothing over 120 s.

viper_mutate.py: FREEZE_ARRAY_RE reads fz_arr_/fz_sarr_/fz_carr_; EXIT_ELEMENTS_RE (the exit row under a `forall`); for structure elements the
"store before the freeze" is one into a leaf the freeze method halves (a mutable leaf's store would give an equivalent mutant). Self-test
ElementFreezeTests (2); 131 tests OK; each of the two new checks, taken out, makes it fail. The mutation lane itself: not run (after the audits).

RUN: S/test-mutator/run.sh on frozen/e1 (3 at once); native-ok of the 24 positives through run_tests' own functions, 92 runs, 0 bad;
run_tests.py --check-headers 16567/16567; scripts/test_viper_mutate.py OK.
NOT RUN: run_tests.py itself over the new tests; test_run_tests.py (harness unchanged); the lint over all new tests (the lint-owner's).
counsel: not called.
OPEN: nothing of this briefing's (1)-(4).
