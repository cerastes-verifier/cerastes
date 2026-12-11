# test-mutator-g report 1 (M4.5f3 s3, Part G): first run on frozen g1, corrections, forall pin

**Outcome.** No verify test failed and no must-fail test verified [R: run1.out]. The first run on g1 (sha256 of build/cerastes e963c6bd1de5 checked against frozen/g1 and build/): `run_tests.py -j 5` over 86 files: 432 passed, 13 failed (7 files), wall 2m31s [R: build/m4.5f3/s3/test-mutator-g/run1.out, run1.time; file list files1.txt]. All 13 failures were of the kinds question 160 allows; the 7 files were corrected (below) and rerun: 43 passed, 0 failed [R: run2.out]. Self-test classes `RealDriverTests`, `RealFrontEndGoldenTests`, `SequenceHeaderPedanticTests`: 37 tests OK in 277 s [R: selftest.out]. `--check-headers`: 8949 of 8949 ok. No process of mine is running; nothing built; nothing committed.

## Files run (86)
The 74 Part G files moved in (list: build/m4.5f3/s3/test-mutator/g/filelist.md), `ghost_raw_check_wrong.c` and `ghost_raw_assign_check_wrong.c` (among the 74), the SF1 pin `ghost_reject_header_pragma.c` (+ header `headers/ghost_sys_pragma.h`, not a test) and SF2 pins `ghost_reject_{stmt_expr,case_label,generic_typeof,decltype,if_constexpr}`, the Part E pins that stay (`ghost_e_{lemma,lemma_call,global,macro_define}.c`), the replacements of the four retired pins (`ghost_int_earlier_value`, `ghost_seq_local`, `ghost_nested_block`, `ghost_raw_check_wrong`, `ghost_int_chain`, `ghost_raw_assign_check_wrong`, `memory/ghost_getter_{check,init,assign}.c` and twins), the new Task 2 test, and `tests/memory/negative/pred_get_reject_application_positions.c`. Full list: files1.txt.

## Corrections (question 160), reason written in each file's `// Pre-registered` header line (appended to that line so no line number shifts)
1. `negative/ghost_goto_past_local.c`: `error check @ L19` -> `rejected cerastes-unsupported_statement @ L14` (the goto; decision 0012's reader refuses a jump past the declaration; item 15 allows a refusal). [R: "L14: error #cerastes-unsupported_statement: a goto to "done" that jumps past the declaration of "g""]
2. `negative/ghost_switch_past_local.c`: `error check @ L19` -> `rejected cerastes-unsupported_statement @ L18` (the case label).
3. `negative/ghost_reject_bad_form.c`: L13 `spec_only_bad_form` -> `wrong_entity_for_attribute` (EDG #1835 for the `typedef`); L14 stays `spec_only_bad_form` (#3617).
4. `negative/ghost_reject_throw.cpp`: `cerastes-ghost @ L12` -> `cerastes-annotation_side_effect @ L12` (the existing reader owns a throw expression).
5. `negative/ghost_reject_two_declarators.c`: `cerastes-ghost @ L12` -> `spec_only_bad_form @ L12` (EDG's #3617 before the back end).
6. `memory/negative/ghost_getter_check_not_held.c` and `ghost_getter_init_not_held.c`: expectation (`permission @ L68`) UNCHANGED. The tests' own `(void)p;` (L67) drew an unrelated `lifetime` error; I replaced the line by a comment and marked the parameter `[[maybe_unused]]` (native build has -Wunused-parameter) so numbering stays. This is a fix to the test, not to the expect line; the rerun shows `permission` at L68 and native-ok in both compilers.
Neither the goto nor the switch twin now exercises the "encoder must not assume an uninitialized ghost local" check: the program is refused before the encoder (the jump), so those two twins pin the refusal only. If the orchestrator wants the encoder-side property pinned, the jump would have to be one the reader accepts (none known) [I].

## pred_get_reject_application_positions.c (owner-approved, Q-s3-3)
Deleted the `// expect: rejected cerastes-unsupported_annotation @ L30` line and replaced it with a `// Lifted:` header line (item 17 lifted the `check` form; now covered by `tests/memory/ghost_getter_check.c` and its twins), so the file's line count is unchanged: the remaining expects `@ L38` and `@ L51` still name the `here2` and `here3` lines [R: sed -n 38p / 51p]. It passes in both modes.

## Task 2
`tests/annotations/negative/ghost_reject_forall.c`: `rejected cerastes-ghost @ L19` (the `CERASTES_CHECK(cerastes_forall(ge, a, 3, g))` line; ghost `g` declared at L18), native-ok, c23 and c++20, twin ghost_int_earlier_value.c. Passes (6 runs incl. native-ok) [R: run1.out]. Only the `g` as last argument is pinned; "any argument" (the quantified function or the earlier arguments) has no test of its own: say if you want one per position [I: the edg-backend's probe shows only this shape].

## Not run / open
- Task 3 (mutation lane) not started; waiting for your word.
- The frozen g1 `cerastes` was used; nobody built during my runs (hash re-checked at the end).
- State file: build/m4.5f3/s3/test-mutator-g-state.md (update: Task 1 and 2 done).
