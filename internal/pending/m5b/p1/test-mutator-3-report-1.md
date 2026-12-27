# test-mutator-3, report 1: Part F (Commit 2) tests

## Outcome
All new and changed tests pass with G2's build (W/build, both flags, 17:52Z): 28 files, 81 checks (`test-mutator-3/run-final.log`) [R]. `--check-headers`: 14391 ok [R].
The one flip is done; its `expect:` line is untouched. No other existing test line changed. Nothing blocks; no decision needed. counsel: 0 calls.

## Files (all new ones `git add -N`)
- `tests/annotations/`: positive `spec_functions/first_declaration_marks.c` (mark repeated and left out later; C and C++). Must-fail `negative/first_decl_{pure,predicate}_later_declaration.c`,
  `..._{pure,predicate}_definition_after_plain.c`, `first_decl_pure_template_before_instantiation.cpp`, `_after_constant_evaluation.cpp`, `_member_definition.cpp`.
- 744 (`tests/memory/`): positive `fnptr_typedef_redeclared_spellings.c` (two contract types with equivalent contracts) + `negative/..._spellings_requires.c`;
  `negative/fnptr_typedef_repeated_{result.c,other_contract.c,alias.cpp}`. Behind a pointer and in a parameter already stood (Commit 1's `_repeated*`, `_redeclared_table_element`).
- 745 (`tests/memory/`): `fnptr_own_struct_contract.c` (the program, `main`) with twins `_reads`, `_step` (off by one), `_implementer` (function-type), `_called_twice` (the contract names no member);
  `contract_incomplete_in_header.c` + `headers/incomplete_widget_contract.h` + `negative/..._requires.c` (two files); `negative/{fnptr_contract,contract}_struct_never_completed.c`,
  `fnptr_contract_member_before_completion.c` (#833), `contract_struct_completed_in_body.c` (#70, today's outcome), `contract_struct_check_before_completion.c` (flag not on `check`).
- Flip: `tests/annotations/negative/fn_type_contract_owns_incomplete.c`: `mode: c++20`, Pins comment rewritten.
- Doc examples: `examples/memory/callback_owns_its_structure.c` (C23, 27 lines in the tag), `examples/annotations/errors/marker_on_later_declaration.c` (C23 and C++20, same outcome; no `native-ok`, as its negative neighbours).

## Corrections of my own new tests after the first run (question 160)
- `fnptr_own_struct_contract_reads.c`: category `precondition` -> `permission` (the driver's: "needs to own `*w`"), line as written (L33).
- `contract_struct_check_before_completion.c`: `c23, c++20` -> `c23` (+ `c-only`): C++ also refuses the contract itself (L11, L12); the check's line L14 -> L15 by the added line.
- `first_declaration_marks.c`: program only (expect stays `verified`): a predicate over an `int` and one with `owns` in its body are refused (M8); it is now `owns_block` over a structure.
- Program only: `inline` on the template's definition (clang `-Werror` under `native-ok`); a member in `_member_definition` (L11 -> L12); `static` and the call dropped from the two `_definition_after_plain`.
- Before the first run: the marker doc example's line, L11 -> L9.

## Controls
- Flags off (il-analyst-4's probe binary in `m5b-lane`, `CERASTES_PROBE` unset, sources 6be6ba957d; `test-mutator-3/control-flags-off.log` and after) [R]: every first-declaration must-fail test and every 745
  program and twin has another outcome, so each notices a flag that is dropped. Unchanged, by design (they pin what stays): never completed (2), completed in the body; `check` before completion keeps its L15 error.
  The old `cerastes-spec_call_in_code` already caught the template and constant-evaluation cases at other lines.
- Targeted: the 756 front-end, rejected and golden files of `tests/` (without `tests/long/`) and the doc examples that name `predicate`, `pure` or an incomplete structure: 1572 passed, 0 failed (`run-affected.log`) [R].

## Not run
The `verified`/`error` tests among those files (Silicon), the full suite, `run_selftests.py` (no script changed), `build_docs.sh` (both page includes name existing files and tags [R grep]).
