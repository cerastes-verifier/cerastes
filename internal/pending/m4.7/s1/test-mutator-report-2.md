# test-mutator report 2 (M4.7 session 1): Commit R's test comments; Part A's tests pre-registered

## Outcome
- **Commit R: 16 test files** (audit finding 1 applied: `reject_not_invalidating_typedef_used.c` is identical to HEAD
  again). `grep -rn 'M4\.7' tests/` shows that file and `reject_struct_function_pointer_member.c:4` only; no `expect:`
  line changed. Proof: `build/m4.7/s1/test-mutator/COMMIT-R-TESTS-DONE`. [R]
- **Part A: 139 files** (31 `verified`, 61 `error`, 47 `rejected`) in `build/m4.7/s1/part-a-tests/tests/memory/`, with
  `build/m4.7/s1/part-a-tests/INDEX.md` (file, item, expected, twin, unsure; the range file's predicted new form; the
  17036 note; the existing pins behind findings 3 and 4; 11 questions; drop candidates). The briefing said about 70. [R]
- **Nothing was verified** (0 verifier runs). Every encoder outcome is a prediction. [R]
- Checked: the 31 positives compile with `-Wall -Wextra -Werror` (gcc-16, gcc, clang-21 in C23; gcc-16, clang-21 in
  C++20); all 139 headers parse (`run_tests.parse_header` with `function-type` added in memory); every positive has an
  `error` twin in each mode; `scripts/cerastes-fe.sh` (front end only, no encoding, no Silicon) prints only the listed
  warnings and the three predicted rejections made before encoding. [R]

## For the orchestrator
1. **The front end accepts C's compatible enumeration types silently**: `int (*p)(void) = f;` with
   `enum sign (*f)(void)` (and the designator form) prints nothing in C23 [R]. So item 3's typing rule is the only
   thing that stops a value of one type reaching another: pins `fnptr_reject_enum_result_{value,designator}.c`, and an
   Audit A point.
2. **Predicted new form of `range_reject_function_pointer.c`** (not edited):
   `rejected cerastes-unsupported_annotation @ L10`, from `spec_range_atom`'s "other than a pointer parameter" once the
   parameter's type is accepted (session 2). [I]
3. Questions the record does not settle are in INDEX.md; the one that moves the most files: **is a `check` a
   "contract" for item 4** (a designator as an operand of `==` in it)? I predicted yes. If no, about ten files compare
   in code instead. Item 4 could say "in a contract, a `check` or an invariant", or "in a contract only".
4. `encode.cpp:17036`: five pins for an object pointer given a function's address (global, `static` local, member,
   element, automatic; C only, M8). The static function pointer under a cast is Part C's. None existed. [R]
