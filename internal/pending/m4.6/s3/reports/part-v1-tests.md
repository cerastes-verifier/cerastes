# Part V1: the test list (test-mutator, 2026-12-16)

V1 = record 0075 items 12 to 14 (byte-range routines, `restrict` on a trusted declaration, vlibc's `<string.h>` with the
six contracts). V2's tests (`string_src_*.c`, item 15's twins) come later. Priority **A** = the briefing/plan names it;
**B** = an extra I recommend (cut first if the orchestrator wants fewer files). No file is written until the orchestrator
answers the decisions at the end (the briefing: list first, hand back, then files). Nothing is run.

Conventions (from `tests/README.md` and `tests/vlibc/`): positives in `tests/vlibc/`, twins in `tests/vlibc/negative/`
(each names its positive with `// twin:`; every positive needs an `error` twin in every mode it runs, `ERROR_TWIN_AREAS`);
`.c` tests carry `// mode: c23, c++20` and `// expect: native-ok`; `.cpp` tests run in c++20 only; a `// Pins:` line and a
`// Pre-registered from record 0075 item 14 (Part V1)` line in each header. The `.c` tests include `<string.h>`
(and `<cerastes.h>`); the `.cpp` tests include `<cstring>` and call `std::mem*`/`std::str*`. A must-fail test fails at one line
for one cause; the caller shapes below split every call into its own function (the pinned performance limit, question 614:
one string call per caller; calls that take ranges, `memcpy`/`memset`/`memcmp`, are not string calls). Native-ok: the code
must compile cleanly with `-Wall -Wextra -Werror` (clang and gcc, both languages): every local used, a `(void)` for the rest.

Verify cost (S61 (c), the hand-emitted Viper): `memcpy` 4.5 s, `memset` 3.6 s, `strcpy` 5.9 s, `memcmp` 13.5 s, `strcmp` 17.2 s,
the port's `test()` 7.0 s, `strlen` after `strcpy` 16.8 s; a string call on one array 10 to 20 s in the encoder's form (Part B).
The header's own contracts are read at each call, so the shim's helpers are applied; the per-test time will be the encoder's, not
S61's: all times are measurements of hand Viper.

## A. Positives (verified; each in both modes unless `.cpp`)

| # | file | what | prio |
|---|---|---|---|
| V1 | string_memcpy_port.c | the VeriFast port `test()` from `ports.md` 3.2: `char buffer1[7] = "Hello!"; char buffer2[7]; memcpy(buffer2, buffer1, 7); CERASTES_CHECK(buffer2[5] == '!');` into an **uninitialized** array; also `buffer2[0] == 'H'` and the terminator `buffer2[6] == 0` | A |
| V2 | string_memcpy_sites.c | `copy_range(dst, src, n)` (a range parameter pair: `owns_range`/`reads_range`, `ensures n < 1 \|\| dst[0] == src[0]`), `copy_string(dst, src)` (a string parameter `src` copied with its terminator: `memcpy(dst, src, cerastes_strlen(src) + 1)`, `ensures dst[cerastes_strlen(src)] == 0`), and `into_middle()` (a copy into `&d[2]` of a local array: an offset destination) | A |
| V3 | string_memcpy_adjacent.c | two adjacent, non-overlapping sub-ranges of one array: `memcpy(&a[3], &a[0], 3)` of a 6-element array, then reads of both halves | A (the positive of the overlap twin) |
| V4 | string_memset_sites.c | `memset` on a local array (`char a[4]; memset(a, 'x', 4)` then `a[3] == 'x'`: an uninitialized array, then a read), a range parameter (`fill(s, n)`: `owns_range`, `n < 1 \|\| s[0] == 'x'`) and the first `n` bytes of a larger range (`memset(s, 'y', n)` with `n <= m`: only `s[0]` is claimed after it; nothing is claimed of the tail) | A |
| V5 | string_memset_owned_string.c | `blank(s)` under `cerastes_owns_string(s)`: `memset(s, ' ', cerastes_strlen(s))`, and the string atom handed back (both value rows restated: the terminator untouched, no zero below, `' '` is not 0) | A (a string site for `memset`) |
| V6 | string_memset_class_zero.c | `memset(a, 0, n)` on a 4-array, `a[i] == 0` read back (the class `c == 0`); also under a symbolic `n` | A |
| V7 | string_memset_class_negative.c | `c == -1` and `c == -128`: cell values -1 and -128 | A |
| V8 | string_memset_class_high.c | `c == 128`, `200` and `255` (cell values -128, -56, -1: the byte converted to plain `char`, record 0075 item 14) | A |
| V9 | string_memset_symbolic.c | a range function `set(s, n, c)` with `-128 <= c && c <= 255 && n > 0`: `s[0] == (c > 127 ? c - 256 : c)` (S61 (c): every class at once) | A |
| V10 | string_memcmp_sites.c | `memcmp` of equal local arrays used as `== 0` (the converse), of unequal arrays used as `!= 0`, of a range pair (`n == 1`, `r == 0` iff `a[0] == b[0]`: both directions at one call), and of two string parameters' common prefix (`memcmp(a, b, cerastes_strlen(a))` under `strlen(a) <= strlen(b)`: `r == 0` implies `a[0] == b[0]` when non-empty) | A |
| V11 | string_strlen_sites.c | `strlen` of a local array (`char s[4] = "abc"` gives 3), of a range parameter (`m > 0 && buf[m-1] == 0`: `r < m`), of a string parameter (`r == cerastes_strlen(s)`), each in its own function | A |
| V12 | string_strlen_after_strcpy.c | **no user `check`** (question 616): `char src[4] = "abc"; char dst[4]; strcpy(dst, src); return strlen(dst);` with `ensures r == 3` (strcpy's ensures restates the terminator as a ground row) | A |
| V13 | string_strcpy_array.c | `strcpy(dst, src)` array to array, then bytes read back (`dst[2] == 'c'`); the result `strcpy(...) == dst` used | A |
| V14 | string_strcpy_range.c | `copy_text(dst, src)` with `cerastes_string(src)` and `cerastes_owns_range(dst, cerastes_strlen(src) + 1)`: `dst[0] == src[0]` | A |
| V15 | string_strcpy_string.c | a string parameter copied into a local `char buf[16]` under `cerastes_strlen(s) < 16`, then `buf[0] == s[0]` | A |
| V16 | string_strcmp_equal.c | `char a[4] = "abc", b[4] = "abc"`: `strcmp(a, b) == 0` (the converse of the helper); one caller, one call | A |
| V17 | string_strcmp_differ.c | `"abc"` vs `"abd"`: `strcmp(a, b) != 0` (the first clause of the helper) | A |
| V18 | string_strcmp_same.c | `strcmp(x, x) == 0` for a local array passed twice (two read shares of one array; needs the converse) | A |
| V19 | string_strcmp_range.c | range parameters with `buf[m-1] == 0` each; `r == 0` implies equal first bytes | A |
| V20 | string_strcmp_string.c | string parameters `a`, `b`: `(r == 0)` implies `cerastes_strlen(a) == cerastes_strlen(b)`, and `r != 0` is returned for different lengths when a length is known | A |
| V21 | string_strcmp_and_strlen.c | **written once**: `strcmp(a, b) == 0 && strlen(c) > 0` in one full expression (two string calls over different arrays; the lint refuses it until the lint-owner's fix lands) | A |
| V22 | string_cxx_memcpy.cpp | `std::memcpy` through `<cstring>`: V1's shape in a `.cpp` | A |
| V23 | string_cxx_memset.cpp | `std::memset` | A |
| V24 | string_cxx_memcmp.cpp | `std::memcmp` both ways | A |
| V25 | string_cxx_strlen.cpp | `std::strlen` of an array | A |
| V26 | string_cxx_strcmp.cpp | `std::strcmp` of two arrays (`== 0`) | A |
| V27 | string_cxx_strcpy.cpp | `std::strcpy` then `std::strlen` of the copy | A |
| V28 | string_memcpy_zero.c | `memcpy(dst, src, 0)` (an empty range: both atoms empty; `n` a symbolic parameter that may be 0; `dst` unchanged is not claimed) | B |
| V29 | string_memcmp_zero.c | `memcmp(a, b, 0) == 0` for any two arrays (the empty range is equal: needs the converse at `n == 0`) | B |

## B. Must-fail twins (`tests/vlibc/negative/`; each is a copy of its positive with ONE seeded fault; one error, one line)

| # | file | twin of | fault | expect | prio |
|---|---|---|---|---|---|
| T1 | string_memcpy_port_wrong.c | V1 | the read is `buffer2[5] == '?'` | `error check` | A |
| T2 | string_memcpy_short_dest.c | V1 | `char buffer2[6]` and count 7: one element too many in the destination | `error permission` @ the call | A (short destination) |
| T3 | string_memcpy_short_source.c | V1 | `char buffer1[6]` with count 7 (source too short) | `error permission` @ the call | A |
| T4 | string_memcpy_overlap.c | V3 | `memcpy(&a[2], &a[0], 3)`: the ranges share `a[2]` | `error permission` @ the call | A (overlap) |
| T5 | string_memcpy_range_wrong.c | V2 | `copy_range` claims `dst[0] == src[1]` | `error postcondition` | A |
| T6 | string_memcpy_string_wrong.c | V2 | `copy_string` claims `dst[cerastes_strlen(src)] == 1` (the terminator copied is 0) | `error postcondition` | A |
| T7 | string_memcpy_middle_wrong.c | V2 | `into_middle` reads `d[1]`, a cell the copy did not write and was uninitialized | `error uninitialized` | B |
| T8 | string_memset_range_wrong.c | V4 | `fill` claims `s[0] == 'z'` | `error postcondition` | A |
| T9 | string_memset_short.c | V4 | `memset(a, 'x', 3)` of a 4-array, then `a[3]` read: the fourth cell is uninitialized | `error uninitialized` | A |
| T10 | string_memset_owned_string_zero.c | V5 | `memset(s, 0, cerastes_strlen(s))`: a zero stored below the terminator, so the restated "no zero below" row of the owned atom fails | `error postcondition` | A |
| T11 | string_memset_class_zero_wrong.c | V6 | claims `a[1] == 1` | `error check` | A |
| T12 | string_memset_class_negative_wrong.c | V7 | `c == -1` claims cell `255` (the byte as plain `char` is -1) | `error check` | A |
| T13 | string_memset_class_high_wrong.c | V8 | `c == 200` claims cell `200` (it is -56) | `error check` | A |
| T14 | string_memset_c_too_big.c | V9 | the caller drops `c <= 255` from `set`'s `requires` and passes `256` on: memset's `requires` | `error precondition` @ the call | A |
| T15 | string_memset_c_too_small.c | V9 | `c == -129` | `error precondition` @ the call | B |
| T16 | string_memcmp_equal_wrong.c | V10 | the unequal arrays are claimed `memcmp == 0` | `error check` | A |
| T17 | string_memcmp_unequal_wrong.c | V10 | the equal arrays are claimed `memcmp != 0` | `error check` | A |
| T18 | string_memcmp_too_long.c | V10 | the count is 4 on 3-element arrays | `error permission` @ the call | A |
| T19 | string_strlen_wrong.c | V11 | the array's `strlen` claimed 4 (it is 3) | `error postcondition` | A |
| T20 | string_strlen_unterminated.c | V11 | `char s[3] = {'a','b','c'}`: no zero in the array | `error out-of-bounds` @ the call | A (unterminated) |
| T21 | string_strlen_range_unterminated.c | V11 | the range parameter has no `buf[m-1] == 0` row | `error out-of-bounds` @ the call | A |
| T22 | string_strlen_string_wrong.c | V11 | the string parameter's `strlen(s)` claimed `strlen(s) + 1` | `error postcondition` | A |
| T23 | string_strlen_after_strcpy_wrong.c | V12 | `ensures r == 2` | `error postcondition` | A |
| T24 | string_strcpy_overlap.c | V13 | `strcpy(&a[1], a)` on one array: the destination range and the source string overlap | `error permission` @ the call | A (overlap) |
| T25 | string_strcpy_short_dest.c | V13 | `char dst[3]` for the 4 bytes of `"abc"` | `error permission` @ the call | A |
| T26 | string_strcpy_unterminated_src.c | V13 | the source is `char src[3] = {'a','b','c'}` | `error out-of-bounds` @ the call | A |
| T27 | string_strcpy_array_wrong.c | V13 | claims `dst[2] == 'd'` | `error check` | B |
| T28 | string_strcpy_range_wrong.c | V14 | claims `dst[0] != src[0]` | `error postcondition` | A |
| T29 | string_strcpy_string_short.c | V15 | the bound is `cerastes_strlen(s) <= 16` (off by one: the terminator does not fit) | `error permission` @ the call | A |
| T30 | string_strcmp_equal_wrong.c | V16 | the arrays are `"abc"` and `"abd"`, still claimed `strcmp == 0` | `error check` | A |
| T31 | string_strcmp_differ_wrong.c | V17 | the arrays are equal, still claimed `strcmp != 0` | `error check` | A |
| T32 | string_strcmp_same_wrong.c | V18 | `strcmp(x, x) != 0` | `error check` | A |
| T33 | string_strcmp_range_unterminated.c | V19 | one range parameter lacks the terminator row | `error out-of-bounds` @ the call | A |
| T34 | string_strcmp_string_wrong.c | V20 | the claimed implication is reversed (`r != 0` implies equal lengths) | `error postcondition` | B |
| T35 | string_strcmp_and_strlen_wrong.c | V21 | the second operand claims `strlen(c) > 0` of an empty string | `error check` | A |
| T36-41 | string_cxx_memcpy_wrong.cpp, string_cxx_memset_wrong.cpp, string_cxx_memcmp_wrong.cpp, string_cxx_strlen_wrong.cpp, string_cxx_strcmp_wrong.cpp, string_cxx_strcpy_wrong.cpp | V22-V27 | one wrong claim each | `error check` or `postcondition` | A (the `.cpp` positive needs a twin in c++20) |
| T42 | string_memcpy_zero_wrong.c | V28 | the caller's `requires` drops `owns_range(dst, n)` (only `reads_range(src, n)` is held), so the call lacks what memcpy owns | `error permission` @ the call | B |
| T43 | string_memcmp_zero_wrong.c | V29 | claims `memcmp(a, b, 0) != 0` | `error check` | B |

The `memcmp`-family and `strcmp` twins keep the positive's other callers (the area's habit); each caller stays its own function.

## C. Pins (`rejected`; `tests/vlibc/negative/`; each names a positive as its twin; `// Pins:` names the item and the lifting part)

| # | file | what | expect | prio |
|---|---|---|---|---|
| R1 | string_reject_byte_range_int.c | `int a[4]; char b[16]; memcpy(a, b, sizeof a);`: a byte range that is not plain `char` | `rejected cerastes-byte_range` @ the call (tag new; home M8) | A |
| R2 | string_reject_byte_range_uchar.c | `unsigned char u[4]; memset(u, 0, 4);` (plain `char` only, item 12) | `rejected cerastes-byte_range` @ the call | A |
| R3 | string_reject_byte_range_void.c | a `void *` pointer passed as a range (`void *p; memset(p, 0, 1)`): the argument must be a pointer to plain `char` before its conversion | `rejected cerastes-byte_range` @ the call | B |
| R4 | string_reject_byte_range_result.c | `int *q = (int *)memcpy(d, s, 4);`: the `void *` result converted to a non-`char` pointer | `rejected cerastes-byte_range` @ the call | B |
| R5 | string_reject_restrict_param.c | a user declaration with `restrict`: `void copy(char *restrict d, const char *restrict s, size_t n);` (C only: `// c-only:` the C++ twin below) | `rejected cerastes-<tag>` @ the declaration **[D: tag from the design, item 13; today `restrict` is refused with the tag it has]** | A |
| R6 | string_reject_restrict_param.cpp | the same with `__restrict` | same | A |
| R7 | string_reject_reserved_definition.c | a user definition of a reserved name: `size_t strlen(const char *s) { ... }` in a file that includes `<string.h>` | `rejected cerastes-annotation_reserved_library` @ the definition **[D: the tag and whether it is the same for each of the six; edg-backend's reading of item 15's "nowhere else"]** | A |
| R8 | string_reject_reserved_definition_cxx.cpp | the same in C++ (a user `std`-less definition) | same | B |
| R9 | string_reject_strcat.c | a call of `strcat` (declared by the platform's `<string.h>` with no contract) | `rejected cerastes-call_without_contract` @ the call | A |
| R10 | string_reject_fortified.c | `#define _FORTIFY_SOURCE 2` and `#define __OPTIMIZE__ 1` written in the program before `<string.h>`: glibc's fortified inline bodies make the call `call_without_contract` (item 14, P93 (b)); `// c-only` not needed; `; platform: linux` (macOS's `<secure/_string.h>` differs) | `rejected cerastes-call_without_contract` @ the call | B |

Not a pin, listed so it is not forgotten: a call of `vlibc_strlen`/`vlibc_memcpy` (the six `vlibc_` twins the shim declares with the same
contracts, 0048) is accepted; a positive `string_vlibc_twin.c` with a twin would pin it (B, not counted below).

Twin of each pin: the `// twin:` of R1-R4 is V1 (or V10 for `memcmp`), R5-R6 V2, R7-R8 V11, R9 V11, R10 V1.
`byte_range` must exist in `src/backend/diagnostics.def` before R1-R4 can sit in the tree (`--check-headers` validates a
`cerastes-<tag>`; the self-test needs one rejected test per tag): I write them when edg-backend has added the tag, not before.

## D. S61 (c)'s fixtures into `tests/viper-smoke/memory/s61_c_*.vpr`

Copy verbatim (`cp`) from `internal/pending/m4.6/s1/s61/fixtures/s61_c_*.vpr`: 23 files (their first line is the `// expect:` line,
patched from the runs; the `// cerastes:domain-ok` and `axiom-ok` lines are in them). Timeouts: `.vpr` tests have no `// timeout:` line
(it is valid only for a `.c`/`.cpp` `verified`/`error` test); the harness gives a Silicon run ten minutes.
- `s61_c_strcmp_vacuity_fail.vpr`: **not entered as S61 wrote it, and replaced** (done, 2026-12-16). The S61 file of that name (97 s) is the
  lemma-route variant (it carries the two lemma methods and the lemma calls, and the helper without its two `ensures`), is no twin of
  `s61_c_strcmp.vpr` (the item-14 shape), and its first line says `// expect: verified` although the program ends in `assert false`
  (the other vacuity twins expect `error assert:assertion.false`): UNCLEAR whether its run verified `assert false` (a vacuous
  program) or the line was never patched; il-analyst-s61 can say. In its place I derived `tests/viper-smoke/memory/s61_c_strcmp_vacuity_fail.vpr`
  from `s61_c_strcmp.vpr` the way `s61_c_memcmp_vacuity_fail.vpr` is derived from `s61_c_memcmp.vpr` (`assert false` before `goto l_end`):
  `// expect: error assert:assertion.false @ L219`, pre-registered, never run (expected about 17 s plus the vacuity row).
- `s61_c_strcpy_strlen_nohint_fail.vpr` (46 s): **leave out.** It documents that `strlen` after `strcpy` fails without the user's
  `check`; question 616 makes `strcpy`'s `ensures` restate the ground row, so the encoder's strcpy no longer has this shape (the
  hand fixture keeps the old shape and would document a program the verifier no longer produces); V12 and T23 are the live tests.
  (The fixture stays in `internal/pending/m4.6/s1/` as the record.)
So 22 files are in the tree (21 verbatim copies, one derived). They need `--check-headers` to read (a `// expect: error assert:assertion.false @ L<n>` whose line is that
of the file as copied: verbatim copies keep every line).

## E. Counts and what I need decided

Positives 29 (V1-V29), twins 43 (T1-T43, the six `.cpp` twins included), pins 10 (R1-R10): 82 test files, plus 22 fixtures. **A-only: 27
positives + 37 twins + 6 pins = 70.** The plan says "about 75 files for V1 and V2" together; V1 alone A-only is close to it. Options:
(1) A-only (70); (2) A-only with the strcmp positives V16-V18 (arrays) merged into one file with three callers and V19-V20 into one
(the twin then changes one caller; but a strcmp caller may take 17 s or more, so a merged file takes about 50 s): about 64;
(3) all (82). **I recommend (1)**; V2's files (`string_src_*.c`, item 15's twins) follow in the next session.

Decisions needed from the orchestrator (the answers change files, not the list's shape):
1. The count above (A-only, (2) or all); whether the fixtures' 22 files count against the ~75.
2. The expected tags and lines for R5, R7 (design of items 13 and 15; vlibc-owner's refusal list): until they exist the expect
   is pre-registered as `annotation_reserved_library` (R7) and "the tag restrict has today" (R5, which I will read from a probe
   run of the current build only if the orchestrator allows a no-Silicon probe through the regeneration hook).
3. Whether `string_memset_owned_string.c` (V5, the owned atom handed to `memset`) stays: it is the one place a string atom is read as a
   range by a trusted routine AND handed back with restated value rows; if the design of shape (B) does not allow an atom's range to
   feed a byte-range call it becomes a pin.
4. `string_strcmp_and_strlen.c` (V21) fails the lint today (the lint-owner's `_string_call_problem` fix): the file may only enter the
   tree after that fix lands; it sits in the list so the fix has its consumer.
5. `trusted_contracts.txt` is in `tests/vlibc/`: I assume it is the vlibc-owner's change (the plan assigns it there), not mine.

## F. Status at the end of test-mutator-2's work (2026-12-16): what is in the tree [R: `ls`], what waits

Priority A only (the orchestrator's choice, option (1)). Generators: `build/m4.6/s3/test-mutator/gen/genv1.py`, `gen_v1.py`, `gen_v1_pending.py`. Nothing was run; every verdict is reasoned from the contract text of vlibc `fd179cd` (`git show fd179cd:include/vlibc/string.h`), the S61 (c) numbers and the Part B precedents named in each header. One string call per caller (question 614), except V12 and the `.cpp` strcpy file (strcpy then strlen of the copy: question 616's own shape, one caller by necessity).

Differences from section A and B: V10 has no string-parameter prefix caller (kept to three callers); T7, T15, T27, T34's `string_strcmp_string_wrong.c` (kept: invariant 2 needs a twin of V20), T36-41 as `string_cxx_*_wrong.cpp`; T9 (`memset` short) is `uninitialized` at the read; T30 to T32 and T23 use the function's `ensures` (postcondition at the return), not a `check`; the twins that cut an array short drop a constant index past the new bound (the front end rejects it).

### In the tree: positives (`tests/vlibc/`)

- `string_cxx_memcmp.cpp`: verified
- `string_cxx_memcpy.cpp`: verified
- `string_cxx_memset.cpp`: verified
- `string_cxx_strcmp.cpp`: verified
- `string_cxx_strcpy.cpp`: verified
- `string_cxx_strlen.cpp`: verified
- `string_memcmp_sites.c`: verified
- `string_memcpy_adjacent.c`: verified
- `string_memcpy_port.c`: verified
- `string_memcpy_sites.c`: verified
- `string_memset_class_high.c`: verified
- `string_memset_class_negative.c`: verified
- `string_memset_class_zero.c`: verified
- `string_memset_owned_string.c`: verified
- `string_memset_sites.c`: verified
- `string_memset_symbolic.c`: verified
- `string_strcmp_differ.c`: verified
- `string_strcmp_equal.c`: verified
- `string_strcmp_range.c`: verified
- `string_strcmp_same.c`: verified
- `string_strcmp_string.c`: verified
- `string_strcpy_array.c`: verified
- `string_strcpy_range.c`: verified
- `string_strcpy_string.c`: verified
- `string_strlen_after_strcpy.c`: verified
- `string_strlen_sites.c`: verified

### In the tree: twins and the one pin (`tests/vlibc/negative/`)

- `string_cxx_memcmp_wrong.cpp`: error check @ L16
- `string_cxx_memcpy_wrong.cpp`: error check @ L16
- `string_cxx_memset_wrong.cpp`: error check @ L15
- `string_cxx_strcmp_wrong.cpp`: error postcondition @ L16
- `string_cxx_strcpy_wrong.cpp`: error postcondition @ L17
- `string_cxx_strlen_wrong.cpp`: error postcondition @ L15
- `string_memcmp_equal_wrong.c`: error check @ L16
- `string_memcmp_too_long.c`: error permission @ L15
- `string_memcmp_unequal_wrong.c`: error check @ L25
- `string_memcpy_overlap.c`: error permission @ L15
- `string_memcpy_port_wrong.c`: error check @ L16
- `string_memcpy_range_wrong.c`: error postcondition @ L16
- `string_memcpy_short_dest.c`: error permission @ L15
- `string_memcpy_short_source.c`: error permission @ L15
- `string_memcpy_string_wrong.c`: error postcondition @ L24
- `string_memset_c_too_big.c`: error precondition @ L15
- `string_memset_class_high_wrong.c`: error check @ L22
- `string_memset_class_negative_wrong.c`: error check @ L15
- `string_memset_class_zero_wrong.c`: error check @ L15
- `string_memset_owned_string_zero.c`: error postcondition @ L16
- `string_memset_range_wrong.c`: error postcondition @ L24
- `string_memset_short.c`: error uninitialized @ L16
- `string_reject_strcat.c`: rejected cerastes-call_without_contract @ L14
- `string_strcmp_differ_wrong.c`: error postcondition @ L16
- `string_strcmp_equal_wrong.c`: error postcondition @ L16
- `string_strcmp_range_unterminated.c`: error out-of-bounds @ L17
- `string_strcmp_same_wrong.c`: error postcondition @ L15
- `string_strcmp_string_wrong.c`: error postcondition @ L15
- `string_strcpy_overlap.c`: error permission @ L24
- `string_strcpy_range_wrong.c`: error postcondition @ L16
- `string_strcpy_short_dest.c`: error permission @ L16
- `string_strcpy_string_short.c`: error permission @ L16
- `string_strcpy_unterminated_src.c`: error out-of-bounds @ L16
- `string_strlen_after_strcpy_wrong.c`: error postcondition @ L17
- `string_strlen_range_unterminated.c`: error out-of-bounds @ L23
- `string_strlen_string_wrong.c`: error postcondition @ L30
- `string_strlen_unterminated.c`: error out-of-bounds @ L15
- `string_strlen_wrong.c`: error postcondition @ L15

### Waiting (written, under `build/m4.6/s3/test-mutator/pending/tests/vlibc/`, not in the tree)
- `string_strcmp_and_strlen.c` and `string_strcmp_and_strlen_wrong.c` (V21/T35): enter after the lint-owner's fix (the orchestrator says). Their `twin:` lines carry the pending path: `sed -i 's#build/m4.6/s3/test-mutator/pending/##'` when moving.
- `string_reject_byte_range_int.c`, `string_reject_byte_range_uchar.c` (R1, R2): need `byte_range` in `src/backend/diagnostics.def` (`--check-headers` validates the tag); the tag name and the line (the call) are the design's, to be confirmed by a no-Silicon probe on V1's binary.
- Not written, to write after V1's binary exists, tag read from a no-Silicon probe (regeneration hook): R7/R8 (a user definition of `strlen` and the others; design of item 15's `annotation_reserved_library`), R10 (fortified glibc, `platform: linux`), R3/R4 (B).
- R5/R6 (a user's `restrict`): not written. A user's `restrict` keeps its verdict and `restrict_reject_declaration.c`, `restrict_reject_redeclared.c`, `reject_restrict_cpp.cpp`, `restrict_reject_spellings.c` already pin it in both languages; item 13's acceptance is exercised by `string_strcpy_array.c` (glibc's `strcpy` declaration has `restrict`), `string_memcpy_*` and `string_memset_*` (their declarations too); the refusal branch (a `restrict` parameter of a library routine that no atom names) cannot be reached from a program: the shim is the only library source and the script refuses such a header first (a user trusted declaration is not a library routine, `user_trusted_declaration.c`).


Update (same session): `byte_range` appeared in `src/backend/diagnostics.def` (uncommitted edit of edg-backend-v1), so R1 and R2 (`string_reject_byte_range_int.c`, `string_reject_byte_range_uchar.c`) are now in `tests/vlibc/negative/` (`rejected cerastes-byte_range @ the call`, pre-registered; the first run on V1's binary confirms the line and that no other diagnostic stands beside it). Still waiting under `pending/`: V21/T35 only.
