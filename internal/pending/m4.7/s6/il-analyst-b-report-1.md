# il-analyst-b report 1, M4.7 session 6: Part T in VIR (record 0076 item 21)

## Outcome
`check.cpp` now admits a table parameter `K2 **` of a function type; five self-test cases; built; the self-test has 0 problems. Patch: `/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s6/part-t-vir.patch`
(applies to the state before it: check.cpp, selftest.cpp and the new `src/viper/selftest_cases91.inc`, which I added with `git add -N`). No existing case changed.
No change to the lowering, and by reading none is needed to item 8's walks (they are in `encode.cpp`, edg-backend-b's file, not in `src/vir`).

## For you
1. **VIR_CASES_MIN**: the self-test now states 5176 lowering cases (1586 rejection, 0 problems) [R: `il-analyst-b/st.log`]. `scripts/check.sh` says 5182, which is HEAD's
   number before Part S's nine cases became refusals: it must be 5174 with Part S's commits (il-analyst report 1) and 5176 with Part T's, or check.sh fails at the VIR self-test.
2. **The pin `N/fnptr_tab_reject_grant_type.c` will not turn into `verified`** [I, from the walk's code]: `handler` is an implementer of `unop_fn` and calls `run(look)`;
   `run` is declared only and takes a `visit_fn *`, whose contract gives the table of `unop_fn`, so item 8 gives `handler` a marked edge to itself: the expected outcome is
   the recursion refusal (item 7). The flip is listed; its new line is what the program does (question 160). The other pin (`fnptr_kconst_reject_fn_type_param.c`, a plain type) should verify [I].
3. **Encoder side** (in `interface-notes.md`): `fn_routine_signature` reads a parameter of depth 1; a RESULT `K2 **` must get the reader's own diagnostic.

## The change [R: the patch]
`FnRules::table_parameter` (positive: a pointer, its pointee a value of a function type of this program other than K); `types()` asks it for parameters only. The result keeps `holds_fn`.

## Cases (`selftest_cases91.inc`)
- `fnptr_tabparam` (verifies): K1 `int (int (**)(int), int)` with `reads_range(t, 2)`, the index bound and the quantifier; an implementer calls `t[i](1)`; a caller converts it and calls through K1.
- `fnptr_tabparam_type_gives_less` (one error): K1 without the quantifier: `function-type` `[precondition]` at the conversion (the second of the branch's two precondition rows).
- `fnptr_tabparam_rej_function_pointer`, `_rej_deeper` (`K ***`), `_rej_result` (`K **` result): refused by check_program.

## Evidence [R]
- Build under `build.lock`: rc 0. Self-test into `il-analyst-b/st`: 5176 lowering, 1586 rejection, 0 problems.
- Against `base/st`: every file both hold is identical; only in base: the nine retired pairs of Part S; only new: Part S's one pair and my two.
- Silicon by memrun: `fnptr_tabparam` "finished verification successfully"; `_type_gives_less` 1 error at `@219`, as its `expect:` says (`st/*.silicon.log`).
  Vacuity probes (`assert false` before each `goto l_end` of `fnptr_call_2`, `run_at`, `use`): 4 of 4 fail (`st/probe.silicon.log`).
- `format.sh --check`: nothing reported for my three files.

## Not done
No lint run (the lint is the lint-owner's; the new `.vpr` files were not linted), no `run_tests.py`, no mutant of `table_parameter`. The walk's claim is not run: the encoder does not read a table parameter yet.
Step 2 (Part L) not started.
