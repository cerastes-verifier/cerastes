# edg-backend report 7 (Task 3b: record 0065 item 2 as amended by question 474), 2026-12-02

Snapshot **refs/tmp/e2-edg06** (parent refs/tmp/e2-edg04; `src/backend/encode.cpp` only; the working tree's encode.cpp equals it; gate closed; formatted, Mac `-Werror` build ok).
(e2-edg05 was the first of this work; e2-edg06 differs from it in one line, the text below in "1", and is the one that was proved last.) 29 changed lines.

## 1. What changed in encode.cpp
1. `pointer_arithmetic_position()`: `cx_.const_depth <= cx_.addr_const` instead of `== 0`. An address constant that the front end folds (`ga + 2`, `&g + 1`) is read from its original
   expression (`const_depth == addr_const`), and a folded INTEGER constant (const_depth above addr_const) keeps the gate closed. In the folded-integer case the refusal text is
   TODAY'S (`describe_operation`: "pointer arithmetic, `p + i` (M4.5e2, decision 0059 item 1)"), as the amended item says "keeps today's rejection and text"; the text of Part A's first
   version ("in an expression the compiler folded...") is gone.
2. Row parameters: `pointer_pointee_ok(operand, what, row_ok)`. A pointer to an array whose operand is a bare parameter/variable is a row parameter; `row_ok` is passed only by `pointer_offset` for `+`
   (`m + i`, `i + m`). `m - i`, `m1 - m2` and the ordering of two row pointers go through the same function without `row_ok` and are rejected at their C line as **unsupported_expression**
   ("... on a row parameter (of a row parameter only `m + i` is built: M8, decision 0065 item 2)"); arithmetic or an ordering on any other pointer to an array: unsupported_expression
   ("... on a pointer to an array that is not a row parameter (M8, decision 0065 item 2)"). (Part A's first version said `unsupported_type`; the record says `unsupported_expression`.)
3. `m + 1 != NULL`, `if (m + 1)`: see 3 below; no code change.

## 2. Proof, gate closed (lane edg, HEAD 5e250afccc, `git status --short` empty)
- `scripts/rejections.py ... --base build/e2-rejected-base.txt -j 4`: 2736 runs, 4144 lines, **0 changed, 0 removed**, 16 added (Commit 1's files); `cmp` of the record with e2-edg04's: **identical**.
  Same on e2-edg05 (the earlier snapshot).
- `regen_vpr.py -j 4` (7643 expected, 7643 written, 0 missing, 85 s) and `vprdiff.py` against the Step 0 baseline: **7643 identical, 0 differences**.

## 3. Probes (lane work, tree refs/tmp/e2-a03 = e2-il07 + e2-edg06's encode.cpp with kPointerArithmetic true + the Part A/B tests of that moment; probes in lane `build/e2-probe-3b/`, outputs in `out/`; each run with the new binary and with the frozen one)
**(1) The amended rule.**
- `static int ga[4]; static int g, h;` **C and C++**: `int *q = ga + 2; return *q;` and `int *e = &g + 1; return e == &h;` in function bodies (address constants): now READ and VERIFIED over their
  original expressions (frozen: rejected "pointer arithmetic, `p + i` (M4.5e2...)"). Printed: `p1c_addr_const_cpp.cpp:11: error: permission: reads `*q` without owning it...` and `:17: error: pointer-comparison:
  compares `e` and `&h`, which may point into different objects, one of them one past its end` (C++); the same two lines in C (probe p1b_addr_const.c, c23).
- **Flips A's program is NOT reached: C++ `if (&g + 1 == &h)` (tests/memory/negative/global_address_arith_cpp.cpp, probe p1_flipA.cpp) is still rejected**, same tag, same line (L12), same text as the frozen
  binary: `unsupported_expression: pointer arithmetic, `p + i` (M4.5e2, decision 0059 item 1)`. Reason, read from the code: in C++ the front end folds the WHOLE comparison `&g + 1 == &h` to an integer
  constant (record 0041 item 6, audit B2), so its original expression is read at `const_depth 1, addr_const 0`: it is the folded-INTEGER case the amended rule keeps closed, not an address constant (the
  operand `&g + 1` is not folded by itself). **Under the amended rule as written the test keeps its expect row `rejected unsupported_expression @ L12` and needs no Flip; only its Pins comment
  ("until M4.5e2") is stale. In C the same program (`in_cond` of probe p1b_addr_const.c, c23) is not folded and verifies to `pointer-comparison` at L22.** For C++'s program to reach
  `pointer-comparison`, the integer fold's inner `padd` AND `&g` (a scalar global's address, today refused at `const_depth > addr_const` in `address_of`) must be opened inside a folded integer constant: a
  rule the record does not state (it would also reach folded constants in `case` labels, array bounds, `static_assert` and global initializers, which encode the original expression). **Not built; the choice
  is yours: (A) leave it (fail closed; Flips A's global_address_arith_cpp.cpp row stays), or (B) a narrow opening, `padd`/`psubtract` plus `&g` of a scalar global only, in a folded integer constant inside a
  function body, `pdiff` and orderings staying closed (I would guess ~15 lines plus tests of the contexts above).**
- Folded INTEGER constants over addresses, probe p2_folded.c (= ptr_arith_reject_folded.c's three functions), both modes, new vs frozen: **identical tag, line AND text for all three**:
  L21 `&ga[1] < &ga[2]` and L31 `&gs.x < &gs.y`: unsupported_expression "taking an address in a contract, an invariant or a measure, or in an expression the compiler folded to a constant";
  L26 `&ga[3] - ga`: unsupported_expression "a difference of pointers, `p - q` (M4.5e2, decision 0059 item 1)".
- A caveat found on the way: in C, `&a[3] - &a[1]` of a LOCAL array is also folded to an integer constant (not only global objects, the record's "Folded forms"): it is rejected at its line in c23 (report 6, ptr_arith_diff.c `span`), verified in c++20.
**(2) Row parameters** (probe p3_rows.c, both modes, new): `m - i` L20: unsupported_expression "pointer arithmetic, `p - i`, on a row parameter (of a row parameter only `m + i` is built: M8,
decision 0065 item 2)"; `m1 - m2` L26: unsupported_expression "a difference of pointers, `p - q`, on a row parameter ..."; `m1 < m2` L31: unsupported_expression "a pointer to a row (a parameter `int a[][3]`) used as a
value ... a comparison ... M8, decision 0064 item 13" (record 0064 item 13's existing rule, it never reached the new code). Frozen: `m - i` L20 etc. "pointer arithmetic, `p - i` (M4.5e2...)" / `p - q`; `m1 < m2` the same item-13 text.
**But `m + i` itself, built as a value, has NO consumer in Part A:** `first(m + 1, n - 1)` (call argument) is rejected L15 `unsupported_type` "type `int (*)[3]` (a pointer to a type other than bool, an integer...)"; `*(m + i)` as a
row is not read (`(*(m + i))[0]`: unsupported_expression "an element of an array that is not a local, a global or a `static` local array..."; frozen says the same: item 13 of 0064 rejects `*a`, and `row_of_decay` wants a
subscript node). The only consumers of a pointer-to-row value that exist are `a[i]` (indexing the parameter) and the whole parameter passed to a pointer-to-row parameter; `m + 1` as an argument would also need
Part C's atom at an offset (`owns_range(m + 1, n - 1)`). **So the registered pin ptr_arith_add_param.c `row_step` (`(*(m + i))[0]`, expects verified) cannot verify with what the record builds; the record says "`m + i` is `&m[i]`"
and `&m[i]` as a value is rejected (unsupported_type, M8) today. Needs your decision: either the record lists the consumers of `m + i` (then `row_of_decay` must read `indirect(padd(row, i))` and the lowering must treat it as `m[i]`) or the pin
`row_step` is cut / expects a rejection.** (Same question for `addr_of_deref`'s C++-only L53, `&*(p + i)`: report 6.)
**(3) `m + 1 != NULL` / `if (m + 1)`** (probe p3b_rowtruth.c, c23 and c++20, new vs frozen): **it already is `array_address_null_test`, as `&m[1]` is, with no change**: `index_address` takes `padd`/`psubtract` operands
(since Part A's encoder half) before any pointee test; `m + 1 != NULL` (L27) gives the one error `array_address_null_test`, exactly as `&m[1] != NULL` (L14) does. In a truth test (`if (m + 1)` L19, `!(m + 1)` L32) it gives
`array_address_null_test` AND a second error at the same line, `unsupported_type` ("type `int (*)[3] ...`": the pointer-to-row value used as a condition), **identically to `if (&m[1])` (L6) and `!&m[1]` (L37) in the same binary, and in the frozen
binary**: so `m + 1` is rejected "as `&m[1]` is", double error included. A registered row that lists only the `array_address_null_test` at a truth test of a row would not match the run (shapes: `m + 1 != NULL` only is registered, L114).
(In the frozen binary `m + 1 != NULL` etc. said "pointer arithmetic, `p + i` (M4.5e2...)": the detector for `padd` is new with Part A.)

## 4. Proof, gate open (lane work; `rejections.py` against the closed record, tree e2-a04 = e2-a03 minus three test files whose headers the tool refuses: ptr_arith_reject_int_minus_ptr.c, ptr_arith_reject_pointee.c, ptr_step_reject_pointee.c are `.c` tests under tests/memory with a single `// mode:` and no `// c-only:`, `rejections.py` exits 2 on them: the test-mutator's)
`rejections.py build/e2-a03o-rej.txt --base build/e2-closed5-rej.txt -j 6`: 2746 runs, 4177 lines. EVERY difference in an existing test (the added entries are the new Part A/B tests, listed below):
1. `array_reject_pointer_arith.c` [c23, c++20]: L12, L17, L22 `unsupported_expression` -> verification errors: L12 `lifetime` and `null-dereference`; L17 `lifetime` (twice) and `pointer-comparison`; L22 `lifetime` (twice) and `pointer-comparison`. (Flip A's rows.)
2. `global_array_reject_expressions.c` [c23, c++20]: L37 (`g + i` in code) `unsupported_expression` gone, nothing in its place (Flip A's row).
3. `reject_struct_member_arith.c` [c23, c++20]: L15 `unsupported_expression` -> `pointer-comparison` at L16 (a verification error).
4. `global_address_arith_cpp.cpp`: **unchanged** (see 3 (1)).
Added (new tests, tags as the tool recorded them; they are the test-mutator's, I do not judge them): ptr_arith_reject_folded.c [both] L21, L26, L31 `unsupported_expression`; ptr_arith_reject_int_minus_ptr.cpp L11 `expr_not_arithmetic_or_unscoped_enum`, L16 `incompatible_operands` (front end);
ptr_arith_reject_shapes.c [both] one error L94 `spec_call_in_code` (the `use_pure` function: a front-end error that hides the rest; the current file's rows are all unreached: report 6, section 3 (c)); ptr_step_reject_bool.cpp L10; ptr_step_reject_strict_uninit.c L20, L28, L36, L45; ptr_step_reject_unsequenced.c L12, L18, L25 (all
`unsupported_expression`: Part B is closed here, so these are not Part A's). The tool's MISMATCH list (12 runs) is exactly these plus the four Flip A rows above.
Nothing else in 2746 runs changed. No exit 3.

## 5. Needs the orchestrator (all fail closed)
(a) Flips A's `global_address_arith_cpp.cpp`: not reached; leave or option B (3 (1)). (b) `m + i` has no consumer in Part A; `row_step`'s pin (3 (2)); report 6's `ptr_arith_add_param.c` L45 and L53 are the same question.
(c) `&a[3] - &a[1]` of a local array folds to an integer constant in C: `ptr_arith_diff.c` `span` verifies in C++ only (report 6).
(d) Three new tests have header defects the tools refuse (4 above).
