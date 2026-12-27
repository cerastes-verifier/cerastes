# edg-backend-I, report 1: questions 1607 and 1608 (a) are built

`W` = the worktree m5b, `S = W/build/m5b/p1`, `X = S/edg-backend-i`, `T = S/t-wt`. [R] run or read here, [I] inferred.

## Outcome
- Patch: `X/commit3-src.diff` (against 8b8cce916d, `src` only; holds Commit 3's refusal of the builtins, both new rules and audit B's note 4). `git apply --check --cached` on `W`'s HEAD passes; HEAD's `src` equals the snapshot's [R].
- **1607**: `unsupported_declaration`, "a variable length array", at the first bound's expression (else the function), one report a function, specification functions included. **1608**: `unsupported_expression`, "a lambda in an operand that is only measured or folded (`sizeof`, `decltype`, an array bound)", at the `[`, not on a line that has a report already.
- Auditor's programs and u05/q8b: all refused [R].
- Sweeps without Silicon [R] (17271 runs of `regen_vpr.py`, 6547 of `rejections.py`):
  - No existing verified or error test changes: every `.vpr` is byte-identical to `edg-backend-e/out/tip-vpr` (the maps differ only in the checkout's path); 98 files are new with Commits 1 and 2's tests.
  - No existing rejection line changes against the Commit-3 build without the rules. The one change is the new test `reject_type_builtin_extent_evaluated.cpp` (approved, test-mutator-4's). Differences from Step 0's record are those the baseline has too.
  - 2 runs missing in both sweeps: the snapshot's old `first_declaration_marks.c`, which the baseline refuses too; Commit 2 rewrote it.
  - The 14 tests Commit 2 changed after the snapshot give the same outcome with and without the rules.
  - 1608's sweep against 1607's: `.vpr` identical; the only new rejection lines are test-mutator-4's new files.
- `format.sh --check` 174 conform; `cerastes --selftest` 1314 pass; no warning. Not run: `run_tests.py`, the lint. Silicon: 1 run (u05). counsel: 0 calls.

## Lambdas in annotations (settled by the coordinator after the first hand-back; no code change)
- A lambda written as an **expression** in an annotation keeps today's outcome: `CERASTES_CHECK(sizeof([] {}) == 1)` stays accepted, also in an invariant or `decreases`. [R: `X/y/`, base against new, same for `requires`, `ensures`, `check`, `invariant`, `decreases`, `keeps`, fold, unfold, predicate and pure bodies.]
- **Kept as a refusal, fail closed:** a lambda that stands only inside a **type** in an annotation: `sizeof(decltype([] {}))`, `sizeof(decltype([](int m){..})*)`, `alignof(decltype([] {}))`, `sizeof(__typeof__([] {}))` in a `check` (invariant, measure) were accepted and are refused now [R: `X/y/y16` to `y20`]; also `owning((int)sizeof([] {}))` on a parameter of a declaration with no body [R: `X/y/y22`]. No existing test has any of these.
- Why it is not a small change: the scan of the annotations meets a lambda only as an expression. In a type it is behind the type, and the code's declarations share types with the annotation: an exemption that follows types would also exempt a lambda of real code that an annotation merely names (a variable declared `decltype(sizeof(int[lambda]))` and mentioned in a `check`), which is u05 again [I]. Telling them apart needs the source extent of the annotation, which a macro that holds both does not give [I].
- The exemption as built lets no lambda of code through [R: `X/z/z01` to `z20`: code lambdas in bounds, `decltype`, `__typeof__`, `using`, constants and enumerators that a `check` or `requires` then names, and a macro that holds a `check` and a code lambda: all refused].

## What is untrue or too wide in 0020's last section
1. "In C ... both compilers agree with the front end": under `__builtin_object_size` and `__builtin_constant_p` clang 21 evaluates the bound and gcc 16 does not [R: `X/c/c30.c`, `c31.c`]; cerastes refuses both by other rules. Of 37 C programs with a run-time bound cerastes accepts two (c05, c06), which neither compiler evaluates.
2. "the lambda of `forall` in a contract keeps its rules": every lambda written as an expression in an annotation keeps them; one that stands only in a type there is refused (above). And "in a C++ function" is narrower than the code: a default argument, a namespace-scope initializer and a member's bound are refused too.
3. "left nothing of it in the code": it leaves no dimension and no statement; the IL keeps the closure class, its `operator()` and the folded expression. The same program also verified with the lambda's bound under `__typeof__`, `decltype` and in a `static` local's initializer [R: `X/p/x05` to `x07`].
4. "no code of the program runs at compile time": `constexpr` **specification** functions are accepted (`tests/annotations/spec_functions/constexpr_spec_functions.cpp`); `spec_call_in_code` keeps them out of bounds [R: `X/h/q1` to `q4`]. Write "no code of the program that could change its state".
5. Item 1: say that specification functions are included (templates, member functions and `constexpr` ones are refused already).

*Where 1607 is read:* `a_scope::vla_dimensions` (il_def.h:18741) of the function's scope and the scopes in it; `make_vla_dimension` fills it whether or not a `stmk_set_vla_size` follows (declarator.c:5153). Position: `a_vla_dimension::dimension_expr`.

**For @1608@:** "*Where it is read:* the front end makes a closure class for every lambda expression it reads and keeps it in the IL whatever becomes of the expression (`is_lambda_closure_class`, il_def.h:8979): every such class of a verified file is refused at the lambda's `[`, after every other refusal and not on a line that has one; a lambda written as an expression in an annotation keeps the annotations' rules."

## Lambda forms
All that the front end accepts leave the closure class (48 forms, `X/l/`, `X/lam-forms.txt`): an array bound (folded or not), `sizeof`, `decltype`, `__typeof__`, `noexcept`, `alignof`, a default argument, a namespace-scope initializer, a member bound, a `case` label, an enumerator, `static_assert`, a template argument, `alignas`, `aligned`, a bit-field, a `constexpr` variable, a `noexcept` specifier, a return type, `new`, templates and concepts, a `-D` or `#define` that supplies `[`. A paste cannot form it. A lambda from a user header is refused; a user's `system_header` pragma is refused already. So the fallback (b) of 1608 is not needed.

## Older, fail closed, not touched
`typedef int A[lambda(n)]; (void)sizeof(A);` ends with exit 3, `internal_inconsistency` "an expression with a side effect would be encoded twice", with and without the rules [R: `X/p/x04.cpp`].
