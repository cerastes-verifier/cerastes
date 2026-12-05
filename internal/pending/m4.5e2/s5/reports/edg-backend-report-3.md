# edg-backend report 3 (H1 encoder patch applied, built; regen proof and rejection proof done)

## Result
Patch applied, built (-Werror), `VIR_CASES_MIN` moved, self-test 4162 cases 0 problems and identical to the baseline, regeneration: the 8,188 existing entries
are byte-identical (0 differences), rejection proof: no existing rejection removed or changed. TWO things found, one fixed (a bug in my own patch), one is a
QUESTION (10 new regen entries missing: 5 new tests refused by the documented `ref_to_uninit` read rule, see "Open" below).
`src/backend/encode.cpp` now md5 `9026cbb92e53458b7005a14ed33d6a96` (= the patch's `d4c585ed...` plus the fix below). `scripts/format.sh --check`: 102 files conform.

## Steps (commands and results)
1. `md5sum src/backend/encode.cpp` = `c1efb9dc...` (HEAD's); patch md5 `983dcfc8...`; `patch -p1 < build/m4.5e2/s5/edg/h1-encode.patch` applied clean; result md5 = `d4c585ed88b9634b07dd7393813def88` (the scratch copy's). Ran.
2. Build: `flock ... cmake --build build/cmake -j16`: rc 0, 7.6 s, encode.cpp compiled with no warning (-Werror). `Builder::counted_block_atom` needed no change. Log build/m4.5e2/s5/build-D.log.
3. `scripts/check.sh`: `VIR_CASES_MIN=4111` -> `4162` (only that line).
4. Self-test (`flock ... build/cerastes-vir-selftest build/vir-selftest`, log build/m4.5e2/s5/selftest-D.log, 11.5 s):
   `cerastes-vir-selftest: 4162 lowering cases written to build/vir-selftest, 751 rejection cases checked, 0 problems`.
   `diff -rq build/m4.5e2/s4/final/vir build/vir-selftest | grep -v '^Only in build/vir-selftest'` printed nothing.

## FIX in my patch (found by the first regen; encode.cpp only)
The first regen (`python3 scripts/regen_vpr.py --out build/m4.5e2/s5/regen -j8`) lost 14 entries (7 new tests). Two tests (`heap_array_count_types.c` lines 51, 60: a
`unsigned long long n` and a `long long n`; `negative/heap_array_count_ll_unbounded.c` line 13) were refused "an allocation size that is not `count * sizeof(T)`".
Cause (IL, probe build/m4.5e2/s5/edg/probe2/p2.c): with a count wider than `size_t`'s type, EDG converts the folded constant: the operand is `constant 4ULL` whose
original expression is a compiler-generated cast of a SECOND constant `4UL`, whose original is the `enk_sizeof` node. My `folded_sizeof` looked one level only
(the probe of report 2 used `sizeof(unsigned long long)`, which needs no conversion, so it did not show this). Fix: `folded_sizeof(n, depth = 0)` peels generated
conversions of the original and recurses into a constant (depth < 4). Never looks through a written cast; the sizeof's type is still checked against the pointee, so
nothing new is accepted except the wider-count spellings. After the fix: `heap_array_count_types.c` verified in both modes (4.0 s / 4.5 s, load low);
`heap_array_count_ll_unbounded.c`: `error: overflow: unsigned `unsigned long` multiplication may overflow (cerastes does not wrap)` at line 13 in both modes, the expected row.

## 5. Regeneration proof (second run, after the fix)
`flock ... python3 scripts/regen_vpr.py --out build/m4.5e2/s5/regen -j8` (log build/m4.5e2/s5/regen-D.log; 53 s): expected 8284 files, written 8274, 10 missing (below).
`python3 scripts/vprdiff.py build/m4.5e2/s4/final/regen build/m4.5e2/s5/regen`:
```
86 entries only in new (new tests; not compared, see --strict-new)
compared 8274 entries (8188 in both): 8188 identical, 0 differences
0 allowed, 0 unexpected
```
So every existing test's Viper and map is byte-identical (the one-object path and every other path are unchanged). 86 new entries (8274 - 8188), the new tests' Viper and maps.

## 6. Rejection proof
`flock ... python3 scripts/rejections.py -j8 build/m4.5e2/s5/rejected-h1.txt --base build/m4.5e2/s5/base/rejected.txt` (log build/m4.5e2/s5/rejections-D.log, 20 s; rc 1 only
because of the MISMATCH list below). 2881 runs, 4548 lines (the base record has 4477, so 71 new). With `LC_ALL=C sort` + `comm`: lines in base and not in new: 0; lines new: 71, in 34 new test
files (none is in the base record, none tracked at HEAD): heap_array_{bool, calloc_count_variable, char16(.cpp), count_assign, count_call, count_increment,
count_volatile_global, count_volatile_param, enum, float, not_converted, signed_char, size_bare_int, size_call, size_count_product, size_count_product_cast,
size_extra_factor, size_long_long_vs_long, size_other_type, size_sizeof_paren_expr, size_sum, unsigned_char, vlibc_malloc_count, wchar(.cpp)}, reject_malloc_count_{char,
const_four, pointer, sizeof_first, sizeof_obj_first, sizeof_obj_last, struct}, reject_owns_block_{element_address, pointer_plus}, reject_strict_init_malloc_count.
The five size pins keep category and line (`unsupported_expression` @ L11, both modes; run by `build/cerastes verify`, output build/m4.5e2/s5/pins-D.txt). Their new messages:
- reject_calloc_size_count (`calloc(2, sizeof(int))`): `` `calloc` of a count (the zero line of a counted block: M8, decision 0065 item 1): 8 bytes converted to a pointer to `int` (4 bytes) ``
- reject_malloc_size_array (`malloc(2 * sizeof(int))`): `` a constant allocation size other than `sizeof(T)` (a literal count: M8, decision 0065 item 1; a count in a variable: write `n * sizeof(T)`): 8 bytes converted to a pointer to `int` (4 bytes) ``
- reject_malloc_size_wrong_constant (`malloc(8)`): the same text (8 bytes ...); reject_malloc_size_zero (`malloc(0)`): the same text with "0 bytes converted to a pointer to `int` (4 bytes)"
- reject_malloc_size_variable (`malloc(n)`): `` an allocation whose size is a bare variable or a call: write `n * sizeof(T)` for the pointer's type `T` (decision 0065 item 1; the other spellings of an allocation size: M8) ``
(each followed by ` is not supported by "cerastes verify" (decision 0012)`). The other re-pointed texts (heap_call, ordering, describe_operation, item 18) are listed in report 2.
MISMATCHes of the new tests' headers (7 runs; the test-mutator's files, not mine to edit; the tool lists them, rejections themselves are as follows):
- `heap_array_count_assign.c` (both modes): an unexpected WARNING `set_but_not_used @ L10: parameter "n" was set but never used` (the test's header does not list it).
- `heap_array_count_volatile_param.c` (c++20): unexpected warning `volatile_func_param_deprecated @ L10`.
- `heap_array_float.c` (c23 and c++20): unexpected `cerastes-unsupported_type @ L14` and `@ L17`: `float *` is refused where it is declared, earlier than the malloc (the header expects the malloc line).
- `heap_array_not_converted.c` (both modes): expected `unsupported_expression @ L13`, got it at L14 (the `free` of `void *`), plus an unexpected `cerastes-unsupported_type @ L13` (`void *` local refused where declared).
These are all the test-mutator's to correct (their first-run corrections); category and refusal are fail closed in each.

## 7. The first emitted counted view (build/m4.5e2/s5/regen/tests/memory/heap_array_fill_read.c.c23.vpr, identical in c++20)
```
// C/C++ function `malloc`
// cerastes:trusted-contract vlibc: malloc returns NULL or the start of a new allocation of size bytes, its contents indeterminate (C23 7.24.3.6); typed view: an array of int (4 bytes each), a count n of them, decisions 0047 and 0065 item 16
method f_malloc__1(p_n__0: Int) returns (res: Ref)
  requires (0 <= p_n__0) && (p_n__0 <= 18446744073709551615)
  requires 0 <= p_n__0
  ensures (res == null) || (((res == loc(block_of(res), offset_of(res))) && (0 <= offset_of(res))) && (offset_of(res) <= len(block_of(res))))
  ensures (!(res == null)) ==> ( ... && (len(block_of(res)) == p_n__0)) && (forall k: Int :: { loc(block_of(res), k) } ((0 <= k) && (k < p_n__0)) ==> acc(loc(block_of(res), k).v_int))) && (forall k ... ==> acc(loc(block_of(res), k).d_int))) && (forall k ... ==> (loc(block_of(res), k).d_int ==> (((-2147483648) <= loc(block_of(res), k).v_int) && (loc(block_of(res), k).v_int <= 2147483647)))))
  decreases _
```
The count's type is `size_t`: the first `requires` is the type range `0 <= n && n <= 18446744073709551615` (the parameter's range, as for every Int parameter), the second is the view's own `0 <= n`.
The caller (lines 59 to 63 of the .vpr): `assert !((v_n < 0) || (18446744073709551615 < v_n))` (the count's conversion to `size_t`), `assert !(((v_n * 4) < 0) || (18446744073709551615 < (v_n * 4)))` (the product's overflow row), the conversion row again (the view's argument), `assert 0 <= v_n`, then `t__0 := f_malloc__1(v_n)`: record 0022's rows come before the view (trap T9).
The `ensures` has no `owns_block` as a name: the lowering emits the block's atoms (`len(block_of(res)) == n`, per-slot `v_int`/`d_int` access and the int range of defined slots); the lint-owner reads those lines.

## OPEN (orchestrator decides; nothing in my files)
Q1. FAIL CLOSED (documented rule, nothing unsound). Five NEW tests are refused by the existing `ref_to_uninit` rule of record 0042 item 6 (memory.adoc lines ~348 to 360: "`*p` in
the `ensures` of a `ref_to_uninit` parameter are rejected; ... in a `requires` ... rejected"): `heap_array_borrow.c` line 12 (`ensures ... q[0] == 9` on `int *q CERASTES_REF_TO_UNINIT`),
`merge_sort_array.c` lines 21 and 22, `negative/merge_sort_array_flip.c` (22, 23), `merge_sort_array_leak.c`, `merge_sort_array_wrong.c` (`tmp CERASTES_REF_TO_UNINIT`, whose `requires` reads
`tmp[k - 1]` and `cerastes_forall(sorted_at, tmp, k)`, and `ensures` has `cerastes_forall(sorted_at, tmp, n)`). Output, e.g.:
`line 12: error #cerastes-unsupported_annotation: a postcondition that reads q[0], which cerastes::ref_to_uninit on q says may hold no value on return (only must_init promises one) (decision 0042 item 6) is not supported by "cerastes verify" (decision 0037)`.
This is NOT the H1 patch (I did not touch it; the tests carry the marker because a malloc'd block's cells are uninitialized). For the borrow test `must_init` would allow the `ensures` read (a `must_init` pointer's `ensures` may read), but that marker is on the pointee `*q`, I did not try it on a range. The merge sort's `requires` reads
`tmp[k - 1]` of a partly filled block: the existing rule has no way to say "cells [0, k) are initialized" (record 0065 item 19 and the borrow line is the session's row; whether the rule must be extended is the orchestrator's/auditor's call). What I would do: test-mutator changes the borrow test to `must_init` (if the rule applies to a range) and the merge sort's design is re-looked at; I do nothing in encode.cpp. These 10 regen entries (5 tests x 2 modes) are therefore not in build/m4.5e2/s5/regen; every other new test emitted Viper.
Q2. FACT. Report 2's fact "the volatile pins see the declaration's earlier rejection" is confirmed by the rejection run: `heap_array_count_volatile_global.c` and `..._volatile_param.c` are rejected (the first with no header mismatch; the second with the extra C++ warning above).
Q3. FACT. The item-18 rows (`reject_owns_block_element_address.c`, `reject_owns_block_pointer_plus.c`) produce `unsupported_annotation @ L11` (so report 2's question 4 is answered for these two; their message text I did not paste, run `build/cerastes verify` on them if the lint/pages need it). `reject_owns_block_local_address` (a local object's address) has no file among the 34 (the tests-wanted row may not exist).

## Not run
`run_tests.py` over tests/ (test-mutator's next), `scripts/check.sh` (the orchestrator's, once), Silicon on the new tests beyond the two `verify` runs above (heap_array_count_types.c, ..._ll_unbounded.c), the doc build. No process of mine is running; the run lock was held only for the runs above; build/m4.5e2/s5/edg-backend-3-state.md is current.
Files I changed: src/backend/encode.cpp (patch + the `folded_sizeof` fix), scripts/check.sh (one line). Probe: build/m4.5e2/s5/edg/probe2/p2.c (+ .il).
