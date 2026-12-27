# test-mutator-A, report 1: the table of the 62 wrong programs

`W` = the m5b-keep-written worktree, `S` = `W/build/m5b-keep-written/a1`, `D` = `S/test-mutator-A`.

## Outcome
`W/internal/pending/m5b-keep-written/wrong-programs.md` is written (untracked, for your commit): 62 rows, head of 19 lines.
**No row is left that no rule would refuse once its expression is kept** (by a stand-in run; the fork's keeping each is T-W's
to show). The plan's counts hold: 62; 17 with a test of their own, 12 with a sibling, 33 none. [run] The frozen verifier
refuses exactly the 29 that have a test or sibling and accepts exactly the 33 that have none.

## For you to decide (half B; no file under W's tests/ or src/ was touched)

**1. "Flips: none is known" (plan §4) no longer holds: fork commit 0036 changes two of Commit 3's tests.** [run, emulated:
`"c".compare("a")` replaced by `"b".compare("a")` (1) and `"a".compare("c")` by `"a".compare("b")` (-1), on the pin;
`D/flipv/`]
- `tests/scalar/negative/reject_constant_dropped_bound_wrong.cpp`: in `in_bound_write` the bound becomes 3, so `a[3] = 1`
  is the front end's own error 175 "subscript out of range" at L36, and the run reports only that: the six expected lines
  (L22, L35, L48, L60, L72, L83) are gone.
- `tests/scalar/negative/reject_constant_dropped_sizeof_wrong.cpp`: `-1 < -1` is false, the arm is `n++`, so L12 reports
  `unsupported_declaration` ("a variable length array") besides the expected `unsupported_expression`.
- The same holds for rows 21, 22 (K/z21, K/z14: front-end error 175) and 23 (K/z18: run-time bound): their new tests
  must be written for that. Both are `expect:` changes of existing tests, so they are yours and the owner's.

**2. Possible further differences once the expression is kept.** [run, crude emulation of K: the dropping `find` operands
taken out too; `D/flip/`. Step 0 shows the real ones.]
- `reject_constant_dropped_converted_wrong.cpp`: L156 reports `case_not_in_enumeration` instead of
  `unsupported_expression`; L239 is not reported.
- `reject_constant_dropped_loop_wrong.cpp`: one more report at the `#define` line (L12).
- Why L239 goes [read, `src/driver/verify_main.cpp` about L880 to L902; an isolated copy of the function alone is refused,
  run]: the "computed without keeping what was written" reports print only when nothing else refused the run. Once K turns
  some rows of a file into ordinary refusals, the file's remaining unkept ones are silent. That matters for C3's gate and
  for test-mutator-B: one kind of refusal per test file, or the gate reports by line.

**3. An existing encoder fault that half B's tests will meet (fails closed).** [run, pin]
`constexpr int x = (int)std::string_view("c").compare("a"); int b[x] = {};` gives `unsupported_expression` and
`internal_inconsistency` ("an expression with a side effect would be encoded twice"), exit 3; `case x:` the same;
`return x;` alone gives only the first. Repros `D/proxy/min_bound.cpp`, `min_case.cpp`. Once the fork keeps the
expressions, rows 27, 29, 47, 48 (N/d14, N/d15, R/b02, R/b03) are of this form, so a must-fail test with the one expected
line fails. It is in `encode.cpp` (edg-backend-C's in half B).

## Smaller facts, corrections to the planning's inventory
- The native result of R's rows is not always 0: R/a07, a11, a12 give -1, R/b12 126, R/a20 divides by zero. [run]
- `reject_library_class_sizeof_wrong.cpp`'s lines for k01, b15, s40 are L17, L26, L36 (inventory: L15, L24, L34). [run/read]
- clang 21 does not compile K/z5 and K/z6 with libstdc++ ("variable-sized object may not be initialized"). [run]
- Rows 35, 36, 50 (`noexcept`): with the expression kept, today's `side_effect_not_evaluated` already refuses them [run with
  `size()` in place of `find`]; C6 adds the library rule.

## How it was run
Pin binaries of `S/pin` with the no-Silicon hook (`D/verify.sh`, `verify/`), g++ 16 and clang 21 (`native.sh`,
`native/*.res`), front-end values by `static_assert` with a control (`fev.py`, `fev.sh`, 33 pass, 33 controls fail),
stand-ins (`proxy/`, `proxy-out/`), the table from `gen.py`, which checks paths, tests, expect lines and the counts.
At most 4 at a time, `nice 10`; no Silicon or Z3 ran (the hook starts Java and kills it at once). Nothing of mine is
running. No counsel call.
