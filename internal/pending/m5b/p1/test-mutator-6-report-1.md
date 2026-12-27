# test-mutator-6, report 1: tests of question 1614

`W` = worktree m5b, `S = W/build/m5b/p1`, `T = S/test-mutator-6`. [R] run or read here, [I] inferred. counsel: 0 calls.
Handed back early (before READY-2) for the two findings below. **`W` is untouched: the files are in `T/final/`.**

## 1. UNSOUND in K's build: a `static_assert` with a dropped condition verifies [R]
- `T/final/scalar/negative/reject_constant_static_assert_wrong.cpp` (block scope L18, namespace scope L26): `static_assert(DIFF == 2)`, which g++ 16 and clang 21 refuse to compile, is `verified` with `frozen3` and with `W/build` of 16:48:05 (21:48Z).
- Cause [R]: `static_assertion_condition` (`src/backend/encode.cpp:18947-18955`): a `ck_integer` with no `expr` and no local reference is taken as "a lone literal" and returns `skipped` before anything reads it, so `kept_constant` is never asked.
- Fix I would make [I]: `kept_constant(c, sa->position)` ahead of that early return.

## 2. K's build refuses scalar `{}` [R] (fail closed, but very common C++)
`int x {}; bool b {}; char c {}; unsigned u {}; E e {}; int* p {}; int* p = {};` and `int f(int* q = {})` are each refused "a constant that the front end computed without keeping what was written". All verify with `frozen/t3` (the default argument there ends in an unrelated `lifetime` from my probe's body). Probes: `T/br/*.cpp`.
`{}` is a constant of the front end's own that the list in `constant_as_written` lacks. K's sweep cannot see it unless a test uses the form [I].
Pinned by `T/final/scalar/constant_front_end_made.cpp` (lines 153 and 173-177 are refused today).

## 3. Note, not blocking
Where an older encoder rejection exists (e.g. `reject_bounds`), the constants-not-kept reports are not printed at all [R]: a file mixing both shows only the former. So my files keep the two kinds apart. K's next change may move lines between them: re-run `T/cmp.sh`.

## Files (13 new), run with `T/cmp.sh <binary> <file>` / `T/v.sh` [R]
| file (under `tests/scalar/`) | expects | frozen/t3 (no rule) | W/build 21:48Z |
|---|---|---|---|
| `constant_front_end_made.cpp` | verified, native-ok | verified | refused (finding 2) |
| `constant_front_end_made_c.c` (c23, c++20) | verified, native-ok | verified | verified |
| `negative/constant_front_end_made_wrong.cpp` | error check L41 | as expected | refused (finding 2) |
| `negative/constant_front_end_made_c_wrong.c` | error postcondition L63 | as expected | as expected |
| `negative/reject_constant_dropped_case_wrong.cpp` | 4 lines | verified | as expected |
| `negative/reject_constant_dropped_bound_wrong.cpp` | 6 | verified | as expected |
| `negative/reject_constant_dropped_value_wrong.cpp` | 15 | verified | as expected |
| `negative/reject_constant_dropped_loop_wrong.cpp` | 5 | verified | as expected |
| `negative/reject_constant_dropped_sizeof_wrong.cpp` | 1 | verified | as expected |
| `negative/reject_constant_array_element_wrong.cpp` | 5 | verified | as expected |
| `negative/reject_constant_global_element_wrong.cpp` | 4 | verified | as expected |
| `negative/reject_constant_static_assert_wrong.cpp` | 2 | verified | **verified (finding 1)** |
| `negative/reject_statement_expression_no_semicolon_wrong.cpp` (Audit K's a1, z9) | 2 | verified | as expected |

Native [R]: the two positives exit 0 with g++ 16 and clang 21 (`-Werror`; the C file also as C++). Each must-fail program was run as a single program before joining (`T/nat.sh`, -O0 and -O2): both compilers give another value than the contract claims, or refuse the `static_assert`. Two exceptions, said in their Pins lines: the statement-expression pair is wrong with g++ only (clang returns 1); `dropped_sizeof` with clang, and g++ at -O2. The joined files were not run natively.
Not run: `run_tests.py`, the lint, the self-tests (nothing of mine is in `W`; `scripts/test_run_tests.py` needs no change).

## To finish (after K's fix)
1. `cp -r T/final/scalar/. W/tests/scalar/`; `git -C W add -N` the 13 paths in `T/new-files.txt`.
2. `flock S/tools/runner.lock env MEM_ONE=16G S/tools/memrun python3 W/scripts/run_tests.py -j 5 <the 13 files>`; then `--check-headers` (in the scratch path it reports only dangling twins).

## `x9_find`, `order_max`: which rule reports them [R]
With `W/build` 21:48Z: the statement-expression gate (1611), one report each (L7, L11); the constants rule stands behind the gates. test-mutator-4's `reject_mode_query_{names,dropped_bound_wrong}` give their expected lines there (with `frozen3` they did not: it printed the constants first).

## Places the briefing names that today's binary (`frozen/t3`) already refuses: no must-fail [R]
- enumerator: in a block (`unsupported_declaration`), at namespace scope (the call stays in the IL and is refused);
- named constant at namespace scope; `static const` / `static constexpr` scalar local (S15);
- structure member: `const`/`constexpr` struct global (S15), struct in a block, `constexpr` local of a file-scope struct read as `s.x` (member access in a folded constant);
- bit-field width (M8), `alignas` (attribute), default argument (the call is kept, or the block declaration is refused), `noexcept`, `if constexpr`, case range, `new T[n]{}`, template argument, member default initializer;
- `requires`/`ensures` (the call is kept); `CERASTES_CHECK`, invariant and measure are covered;
- a `const` or `constexpr` 2-D array, a `const` array of structures, a pointer global. A mutable global is not read by the contract (`permission`).
A `switch` condition, a condition, an argument, a subscript, an assignment and an enum `switch` label are accepted today and are in the files.

## Commit 3's new test files
`T/commit3-all.txt`: test-mutator-4's list of 84 lines (83 new files and 1 modified) and my 13, so 96 new and 1 modified.

## Addendum 1 (22:3xZ): a must-fail verifies with `frozen/t4` (= `W/build`) [R]
`switch (k)` with `k` of type `unsigned`, `long`, `unsigned long` or `long long`, and `case DIFF % 2:`: verified `r == 0`; g++ 16 and clang 21 return 1 (-O0, -O2). The front end computes the label 0, the compilers 1.
- Pinned: `W/tests/scalar/negative/reject_constant_dropped_label_converted_wrong.cpp` (4 lines; verifies today). Minimal: `test-mutator-6/z3/sw_long_mod.cpp`.
- Cause [I]: the label converted to the switch's type is a constant with no expression, no position and no call mark, and `constant_as_written` accepts any such zero (`encode.cpp`, `c->kind == ck_integer && integer_text(c) == "0"`).
- Refused: an `int`, `char`, `short`, `bool` or enum switch; a non-zero label of every type tried; `sizeof(char[DIFF]) % 2` as a label; zeros in 16 forms of `int` expressions and in array elements, struct members and temporaries of `unsigned`/`long`/`char`/`long long` (237 probes: `test-mutator-6/zero*`, `z3`). Other places where a converted zero is read: not determined.
- Direction [I]: the zero kind should not apply to a `case` label (as for a bound), or be allowed only where the IL says `{}`/`T()`/implicit element/main's return.

Moved into W (`git add -N`): 13 files (`test-mutator-6/new-files.txt`); the `static_assert` file is dropped per your ruling. Not done yet: the added positives (`return {}`, `f({})`, `static int s {}`, `for`'s `int i {}`, partial struct/array, C designators), the enumerator and address must-fails, `run_tests.py`, `--check-headers`, `check_paths.py`, the final list.

## Addendum 2 (23:3xZ): two kinds of legitimate constant are refused by `W/build` (= `edg-backend-l/frozen1`) [R]
Each verifies with `frozen/t3` and is refused "a constant that the front end computed without keeping what was written".
1. **A literal that a macro pastes:** `long long x = INT64_MAX;`, `INT64_MIN`, `INT64_C(5)`, `UINT64_MAX`, `INTMAX_MAX`, `INT_LEAST64_MAX` (`<stdint.h>`: `#define __INT64_C(c) c ## L`), and a program's own `#define WIDE(c) c##L` with `WIDE(7)`. `INT32_C(5)`, `UINT32_MAX`, `LONG_MAX`, `LLONG_MIN`, `SIZE_MAX`, `WCHAR_MAX` are accepted. Probes: `test-mutator-6/legit/lib_*.cpp`. Pinned by `tests/scalar/constant_written_literals.cpp` (L2712, L2713).
2. **`S s = S();`** (value-initialization of a structure by `S()`): `legit/tee_struct.cpp`. `S s = S{};`, `S().x`, `P()`/`P{}` of a pointer are accepted. Pinned by `tests/scalar/constant_front_end_made_values.cpp` (L44; its twin fails the same way).
Of 86 legitimate forms these are all that t3 takes and the fix refuses.

All other must-fail files of mine give exactly their expect lines on `W/build`.
My own lines still to fix (not the verifier's): warnings `set_but_not_used` in `constant_front_end_made{,_c}` and their twins and in `reject_constant_dropped_bound_wrong`, `code_is_unreachable` L82 in `reject_constant_dropped_value_wrong` (run log `test-mutator-6/run-w.log`: 38 passed, 12 failed).

## Addendum 3 (00:0xZ, 2026-12-27): READY-3 (`W/build` = `edg-backend-l/frozen4`) [R]
- My 30 files and nothing else: `run_tests.py -j 5` 56 passed, 0 failed, native-ok clang 10, GCC 10 (`test-mutator-6/run-w4.log`). `--check-headers` 14499 of 14499 ok; `check_paths.py` ok.
- **One over-refusal of change (a):** `case int{}:` on a `switch` over `long` is refused now (it verified with K's state). `case 0`, `case long{}`, `case E{}`, `case static_cast<long>(0)`, a named, macro or enumerator zero are accepted; `case E()` was refused before. I took that one function (`of_label_braces_long`) out of `constant_front_end_made_values.cpp` (my own positive; twin regenerated). Probes: `test-mutator-6/lbl/`.
- **1616:** of my must-fails only `reject_constant_unevaluated_operand{,_bound}_wrong.cpp` verified again. Both are out of `W/tests` (i-t-a entries removed; copies in `test-mutator-6/removed/`). `internal/pending/m5b/p1/probes/open-1616/` holds `c09`, `b03`, `d14`, `f05`, `u01` (Audit N's programs; each verifies on `W/build`; natives run) and a README line each (`git add -N`). `probes/c09.cpp` and `probes/f05.cpp`, which were there already, are untouched: duplicates.
- New: `constant_written_through_macros.cpp` (R6's q015, q064, q90, `sizeof(std::tm)`), `constant_written_library_header.cpp` (`<condition_variable>` alone), each with its `error` twin; `s40` added to `reject_library_class_sizeof_wrong.cpp`.
- Warnings of my own files fixed (`[[maybe_unused]]`; in `reject_constant_dropped_value_wrong.cpp` the condition no longer leaves unreachable code).
- Commit 3's test files: `test-mutator-6/commit3-all.txt`, 113 new and 1 modified (`scripts/test_run_tests.py`); my 30 are in `test-mutator-6/new-files.txt`.

## Addendum 4 (READY-4)
- `reject_library_class_sizeof_wrong.cpp` gained `alignof(std::string)` (L45) and `sizeof` of an alias (L55); an array of a library class is refused by an older rule (`unsupported_type`), so it has no line. That file and `reject_sizeof_std_array.cpp` pass; `mutate.py --validate` rc 0; `--check-headers` 14499 of 14499 [R].
