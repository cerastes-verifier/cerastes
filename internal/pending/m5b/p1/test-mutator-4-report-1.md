# test-mutator-4, report 1: the tests of questions 1607 and 1608 (Commit 3)

## Outcome
Patch `test-mutator-4/commit3-tests.diff`: all of Commit 3's new tests, 52 files (test-mutator-3's 33 and 19 of mine), no existing file touched; `git apply --check` on W (5408be799f) passes [R].
In t-wt with edg-backend-I's build of 13:31:44 (both rules): every new test and five standing ones pass, 81 checks, 0 failed (`test-mutator-4/run6.log`); `--check-headers` 14431 ok (`check-headers.log`) [R].
No wrong program found. **One form verifies where the rule's words say refused (your decision, below).** counsel: 0 calls.

## For you: a lambda under `sizeof` in an annotation verifies
`CERASTES_CHECK(sizeof([] {}) == 1);`, the same operand in `CERASTES_INVARIANT` or `CERASTES_DECREASES`: **verified** [R: `test-mutator-4/finding/reject_lambda_closure_in_annotation.cpp`, rc 0; also `pr5/h_check_closure.cpp`, `h_inv_closure.cpp`, `pr6/i_dec_closure.cpp`].
edg-backend-I's state file says `sizeof(decltype([](int m){..})*)` in a CHECK is now refused; that is so (`folded_forms`), but the closure object itself, `sizeof([] {})`, is still accepted.
Cause [R code]: `reject_unread_lambdas` exempts every lambda the annotation scan met (`is_annotation_lambda`), not only the quantifier's. Record 0020 excepts only "the lambda of `forall` in a contract".
No effect on a program: annotations are not compiled in a plain build, and such a lambda is never called (a call under `sizeof` is refused by item 4; `sizeof(decltype([] {}))`, `__typeof__`, the u05 shape and a lambda in an array bound inside a CHECK are refused) [R]; under CERASTES_RUN_CONTRACTS a `sizeof` of a closure does nothing [I, not run].
In `requires`/`ensures` the same operand is refused by record 0076 item 8 [R].
Options: (a) edg-backend-I narrows the exemption to the quantifier's lambda, and the finding file joins the patch (its expect lines are what the record says); (b) the record's sentence says "a lambda written in a contract or an invariant". I would do (a).
The briefing asks to be told at once: I finished the patch first (a few minutes), since no program is affected.

## New tests of mine (under `tests/scalar/`)
- 1607: `negative/reject_vla_bound_{unevaluated_wrong,forms,specification}.cpp`, `..._builtin_{paste,command_line}.cpp`, `reject_vla_variable.cpp`, `reject_sizeof_vla_effect.c` (C keeps `unsupported_expression`; no test stood for it).
  g++ 16 returns 2 and clang 21 returns 1 at -O0 and -O2 for the wrong program and both builtin forms; gcc 16 and clang 21 both return 2 for the C one [R].
- 1608: `negative/reject_lambda_{folded_bound_wrong,unevaluated,declarations,contexts,called,header,in_check,forall,folded_forms}.cpp` (`folded_forms`: the further forms of edg-backend-I's state file), `headers/lambda_unevaluated.h`. u05: g++ 16 returns 1, clang 21 returns 0, at -O0 and -O2 [R].
- Twins: `array_bound_constant_unevaluated.cpp` (verified, native-ok) and `negative/array_bound_constant_unevaluated_wrong.cpp` (`error check @ L11`).
- Standing must-verify for `forall`: `annotations/spec_functions/forall_lambda.cpp`, `annotations/contracts/lambda_contract_once.cpp` (golden and native-ok only; `cerastes verify` refuses the lambda form of `forall`, so no verified test can exist).
- The correction: `reject_type_builtin_extent_evaluated.cpp` now `cerastes-unsupported_declaration @ L10`, the comment says which rule comes first.
- A parameter's type: refused by the front end (#411, #28 at namespace scope) before any rule; no test added.

## What pins which line of the new code [I: no mutant was built]
`reject_vla_bounds`: the 1607 tests. The statement dedupe: `reject_vla_variable.cpp` (bound two lines below the name). The C gate: `reject_sizeof_vla_effect.c`. The inner-scope walk: `forms` L43.
`reject_unread_lambdas`: the 1608 tests; its `rejection_on_line`: `declarations` L23, L24; the annotation exemption: `reject_lambda_forall.cpp` (lambda one line below the quantifier).
Not pinned: `in_verified_file` for a system header's lambda; `original_dimension` (position only).

## Expect lines corrected after a first run (question 160), my new files only
`reject_vla_bound_forms` L56 -> L55 (miscounted); `reject_lambda_called`: L27 is the call (`unsupported_expression`), not the side effect, and L31 -> L32 (miscounted).
The positive's `sizeof` values were wrong (an element is 4, not 12 or 8), it got `native-ok`, `n == 2 &&` for `0 &&` (clang's -Werror), and the `error` twin the harness asks for.

## Note (older than this session, fail closed)
An alias whose array bound stands on a later line than its name (`typedef int U` / `[n];`) gives two reports, on both lines, also in the build without the new rules (frozen/t0) [R]. No test pins it.
