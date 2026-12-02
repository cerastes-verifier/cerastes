# edg-backend report 4: Task 4a, the W regeneration and the stripped comparison (joined tree j1)

## The tree
refs/tmp/e1e2f-j1 = **5946262b334c53d051f4382828df32eb34ef89f8** (parent 8ae0d0f2): src/vir and src/viper exactly as refs/tmp/e1e2f-il02 (15ef3b0bc4; `git diff il02 j1 -- src` empty),
the six lint_two_types tests as they stood in the worktree, and my scripts (box_lane.sh, bootstrap.sh, check.sh) as they stood when composed. src/backend is the base's (`git diff base j1 -- src/backend` empty;
edg01 and il03 are not in it). `git diff --stat base j1`: 14 files, 976 insertions, 16 deletions. Note: j1's scripts/check.sh already holds the two lines for test_lint_mutate.py/test_lintcmp.py, whose files are not in this tree
(check.sh was not run). Note: scripts/box_lane.sh in the WORKTREE now has a fix made after j1 was composed (the -j refusal wrongly refused `-j 6)` and did not see `(-j 7)`; self-test extended, shellcheck clean); j1 holds the older one.
Shipped to lane work (HEAD 5946262b3, `git status --short` empty before and after the build). Built: rc 0, 56 s.

## Step outputs (lane work, 6 jobs, 17:44-17:52 UTC; box load low)
1. Build: ok (above).
2. `scripts/regen_vpr.py --out build/e1e2f-j1/regen -j 6`: **7643 expected, 7643 written, 0 missing** (67 s) = 7631 base + 12 (the six new tests in two modes). Run id 20261201T174419Z-ae99057f.
3. The stripped comparison (build/m4.5e1e2f/stripcmp.py, run on the box host over ~/cerastes-e1e2/base/build/e1e2f-base/regen and work/build/e1e2f-j1/regen; it compares every base entry):
   - missing from j1: 0; **`.map` differences: 0** (7631 maps compared byte for byte);
   - `.vpr`: 6194 identical, **1437 differ only by the witness comment** (identical to the base after removing ` // cerastes:struct-types ...` to the end of the line), **0 differ otherwise**;
   - every removed comment is on a line that starts with `method ` or `function ` (0 elsewhere);
   - only in j1: the 12 new programs (24 files), listed apart: tests/memory/lint_two_types_atoms.c, lint_two_types_main.c and tests/memory/negative/lint_two_types_atoms_call.c, _atoms_post.c, _main_check.c, _main_index.c, each in c23 and c++20.
   - The official `python3 scripts/vprdiff.py base/regen j1/regen` agrees: 1437 entries, each "differs: vpr" (never map), "0 allowed, 1437 unexpected" (no --allow file given).
4. The VIR self-test (`build/cerastes-vir-selftest build/e1e2f-j1/vir`): **3643 lowering cases written, 586 rejection cases checked, 0 problems** (base 3631/586/0). Stripped comparison against the base's vir: missing 0, `.map` differences 0,
   `.vpr` 2905 identical, 726 differ only by the witness comment, 0 otherwise, 0 comments off a head line; only in j1: the 12 new cases (24 files) e1e2w_declared_ranges, _declared_ranges_reversed, _defined_two_formals, _defined_two_formals_swapped,
   _defined_two_formals_wrong_claim_fail, _globals_mixed, _no_entry_pointer_to_pointer, _result_and_formal, _static_local_and_global, _two_globals_a_then_b, _two_globals_b_then_a, _two_globals_wrong_value_fail. VIR_CASES_MIN would be 3643.
5. `python3 scripts/rejections.py build/e1e2f-j1/rejected-j1.txt --base build/m4.5e1e2f/s0/rejected-base.txt -j 6` (the lane's copy of R3's record: 4114 lines, md5 9b0178941f36c6a0f067decb8e6afc99, the same as the Mac's): 
   2720 runs, 4114 lines, **"identical to build/m4.5e1e2f/s0/rejected-base.txt"** (25 s; macos-only tests noted "not run here", as in R3).
Not run: the lint (the lint-owner's), the six new tests' verification (the test-mutator's, when told), run_tests.py.

## Lane lint (copied host-side, `cp -r`, no job)
- ~/cerastes-e1e2/lint/build/e1e2f-j1-regen/ : the regeneration, 7643 `.vpr` and 7643 `.map` (+ MANIFEST), 252 MB (the base's regen is at ~/cerastes-e1e2/base/build/e1e2f-base/regen if it is wanted there).
- ~/cerastes-e1e2/lint/build/e1e2f-j1-vir/ : the VIR self-test output (3643 `.vpr` + 3643 `.map`).
- Lane work stays built at j1 (HEAD 5946262b3, clean). Lane lint's `git status --short` is empty.

## Question 430 (read only): does the encoder reject a structure-pointer parameter of a `pure` function?
**Yes: none reaches emission as a `pf_` Viper function.** A `pure` function becomes a Viper function only through `read_pure` (encode.cpp ~7706-7740), which requires `spec_routine_clean(r) && pure_function_rules(r, at)` (line 7729) before
`pure_reading_.insert(r)` and `function_of(r, true, ...)` (`f->pure` is set only from `pure_reading_`, line 6985). `pure_function_rules` (7420-7510): the result must be `tk_integer` (7460-7464, "a pointer or a structure: M4.5f1");
each parameter's type is read by `signature_vtype`, then the pointer layers are stripped (the `while (leaf->is_ptr() ...)` loop, 7496) and the leaf must be `bool` or an integer (7500-7506): `fail("a parameter is not a `bool`, an integer, an enumeration or a
pointer to one of those or to a pointer (a structure: M4.5f1)")`, i.e. `struct B *p`, `struct B **p` and a by-value structure (also refused earlier, 12077-12099) are all refused with `Diag::pure_function`, and `restrict` is refused at 7486-7493.
So every `pf_` function's formals are integers, `bool`, or pointers to integers/`bool`/pointers to those; its result is an integer; no `Ref` formal of a structure pointer type and no witness entry are possible there. (A `pure` function that is never
called and has no contract is not read and is emitted as an ordinary function, i.e. a method with its own formals, not a `pf_` function.) The quantifier-function reader `read_forall_function` (14831-14906) has the same filter with the text
"a pointer to a structure: M4.5e1e2 (continuation), Part F" and inlines the body, so it emits no function either. The VIR self-test kit builds VIR directly and so bypasses these rules, as il-analyst-1 saw; no C program reaches that shape.
