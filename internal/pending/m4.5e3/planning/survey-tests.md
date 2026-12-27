**Survey for M4.5e3.** Tree `main` at `c29229d6fd`. `P` = `doc/modules/ROOT/pages`, `N` = `tests/memory/negative`. Nothing was written, built or run.

## 1. Pins (Flips list)

**Rows the record would lift**

| File | `expect:` | Line in source | Form | Part |
|---|---|---|---|---|
| `N/forall_reject_member_array_code.c` | `rejected cerastes-unsupported_annotation @ L23` | `CHECK(forall(pos_f02, s.a, 4))` | member array, in a `check` | F2 |
| same | `rejected cerastes-unsupported_annotation @ L35` | invariant, `forall(pos_f03, s.a, 4)` | member array, in an invariant | F2 |
| same | `rejected cerastes-forall_function @ L52` | `requires owns_range(p,n) && forall(px_f07,p,n)`, body `p[i].x` | member under binder, contract | F1a |
| `N/struct_array_reject_annotations.c` | `rejected cerastes-unsupported_annotation @ L62` | `requires owns(*p) && forall(pos, p->a, 4)` | member array, contract | F2 |
| same | `rejected cerastes-unsupported_annotation @ L75` | `requires owns(*p) && pos(1, p->a, 4)` | `pure` application on a member array | F2 |
| `N/global_array_reject_expressions.c` | `rejected cerastes-unsupported_annotation @ L52` | `requires owns(g) && forall(nonneg, g, 4)` | global array, contract | F3 |
| same | `rejected cerastes-unsupported_annotation @ L57` | `requires owns(g) && first(g,4) <= 1000` | application on a global, contract | F3 |

- All three rows of `forall_reject_member_array_code.c` are lifted. Its header says "Part F retires or re-expects this staging pin".
- The other rows of `struct_array_reject_annotations.c` (L37, L39, L68) are not F. L68 is `owns_range(p->a, n)`.
- The other rows of `global_array_reject_expressions.c` (L31, L41, L47) stay.
- **No pin was found for F1b** (a member under the binder in an invariant or `check`). The nearest is self-test `selftest_cases43.inc:6000` (section 3).
- **No doc example pins any of these forms.** The `forall` error examples are `forall_not_pure.c`, `forall_arity.c`, `forall_namespace.cpp` and `forall_decltype_parameter.cpp`.

**Neighbour forms that stay rejected** (all in `N/`)

| File | `expect:` (`rejected cerastes-…`) | Form |
|---|---|---|
| `forall_reject_e_global.c` | `unsupported_expression @ L13`, `@ L17` | global named inside `f` |
| `forall_reject_base_loaded.c` | `unsupported_annotation @ L15` | `*pp` as argument (loaded pointer) |
| `const_array_reject_quantifier.c` | `unsupported_annotation @ L17` | `static const int K[3]` as argument in a **`check`**. Header: "M8: K as an argument of cerastes_forall" (0075 item 11 (b)). Relevant to F3, which is about globals in contracts |
| `ptr_spec_reject_quantifier_bases.c` | 14 rows; L43 is `forall(nonneg, g + 1, 3)` in `requires` | offsets and other bases (0065) |
| `ptr_spec_reject_apply_quantified_callee.c` | 12 rows; L80 is `firstnn(g + 1, 3)` | offset argument to a quantified callee |
| `array_rows_param_depth3_reject_pure.c` | `pure_function @ L8` | row parameter of a `pure` function. Header cites "item 14 (Part F)" |
| `reject_pure_struct_pointer_parameter.c` | `pure_function @ L13` | structure pointer parameter of a `pure` function (M4.5f1's text) |
| `forall_reject_param_type.c` | `forall_function @ L15` | `double` parameter |
| `forall_reject_check_pointer_elements.c`, `…check_deref_array_argument.c`, `…invariant_deref_array_argument.c`, `…argument_cell_by_name.c`, `…argument_reads_memory.c` | `unsupported_annotation` | question 259 and 248 narrowings |
| `static_local_ext_unread_pure_*` | `unsupported_expression` | unrelated to F |

No pin was found for `m[i][j]` under a binder, or for a row of a matrix or a member array of structures as the argument, as a test-file row. These are held by self-test cases and encoder texts.

**Diagnostic sites** (`src/backend/encode.cpp`)
- 2017, 2630: global array in `f`.
- 2037, 2694: member array in `f`.
- 2080, 2729: second index or row under a binder ("M8").
- 2140, 2785: element of a structure pointer in `f` (text cites M4.5e1e2).
- 27115: pointer argument not a variable. It reads "a structure's member: **M4.5e3**, decisions 0061 item 1 and 0065 item 10". This is the only `M4.5e3` in `src/`, `tests/` or `doc/`.
- 27503: parameter type. 27945–27948: offset and `&x` bases.
- Gate functions: `reject_named_array_in_contract` 1664, `forall_base_ok` 27086, `read_forall_function` 27386, `forall_body_ok` 27543, `forall_loop_body_ok` 27613. The old plan's line numbers are badly stale.
- `src/vir/check.cpp`: 6357 ("reads a range of structures … M4.5e1e2 part F"), 10154 ("a read in the body of a quantifier that is not `p[e]` or `*p` …"), 14636 ("is a pointer to a row (decision 0064 item 14: Part F)").

## 2. False-alarm pins (all in `N/`)

| File | `expect:` | What its header says is missing |
|---|---|---|
| `array_struct_loop_keep_false_alarm.c` | `error check @ L24` | A store to `v[i].x` reaches every place of field `x`; "a written quantified invariant is Part F's and M4.8's" |
| `range_struct_loop_keep_false_alarm.c` | `error postcondition @ L25` | A store to `p[i].x` reaches every int leaf; a written conjunct `p[1].y == 3` already keeps it. "the precise rule is M4.8's. When it is narrowed this file is retired with a positive". It does not name Part F |
| `struct_array_loop_malloc_fill_false_alarm.c` | `error uninitialized @ L29` | Flags of the array part are the loop entry's; "Part F's written quantified invariants lift it" |

- The old plan (section 5.4) says none of the three flips, since their programs write no quantified invariant. Each gets a positive beside it.
- `struct_array_loop_store_false_alarm.c` (`check @ L25`) and `struct_array_loop_cell_store_false_alarm.c` (`check @ L24`) are member-array-of-scalars loop alarms. Their headers do not mention quantifiers.
- `internal/notes/m8.md:141`: "A `must_init` filler over a range of structures that fills with a loop is a false alarm until Part F's written quantified invariants." I found no test file for this, only self-test `e1e2c1_mark_must_init_loop_pinned_fail`.

## 3. VIR self-test and count pins

- `selftest_cases36.inc:2052`, `e1e2c1_mark_must_init_loop_pinned_fail`: "a LISTED FALSE ALARM … (a quantified invariant over the members is Part F's)…", expects `postcondition` ×2.
- `selftest_cases37.inc:916`, `e1e2e_rej_rowparam_of_a_pure_function`: "is a pointer to a row (decision 0064 item 14: Part F)". It stays; only the text is stale.
- `selftest_cases43.inc:6000`, `e2c4b_rej_forall_struct_pointee`: "members and globals under a binder", over `struct P {x, y}`. It is a F1 candidate.
- Stay: `selftest_cases32.inc:899` (`fql_rej_deref_of_array_argument`), `selftest_cases43.inc:5276` (`p - c`).
- **Highest file** is `selftest_cases105.inc` (97 files). Committed tips of `m4.5e1f` and `m5b` also stop at 105. Uncommitted worktree files were not read.
- **Count floors** are `scripts/check.sh:210-211`: `VIR_CASES_MIN=5497`, `VIR_REJECTIONS_MIN=1717`.
- `scripts/test_run_tests.py:4314` and `:4318` hold only lower bounds (`VIR_CASES_FLOOR = 2448`, `VIR_REJECTIONS_FLOOR = 1571`). They need no change for new cases.
- I found no test-count pin that new test files would move.

**Branch overlap:** committed `m5b` changes `P/annotations.adoc`, `P/memory.adoc` and three `tests/annotations/negative/forall_function_template_decltype*` files.

## 4. Positives to mirror

- Scalar quantifiers: `tests/memory/forall_fill_range.c`, `forall_check_owns_range.c`, `forall_neighbours.c`, `forall_set_one_old.c` (all exist).
- Structures: `tests/memory/range_struct_loop.c`, `range_struct_forall_beside.c`, `array_struct_loop.c`, `struct_array_loop_heap_fill.c`, `struct_array_owns_array.c` (the pins' twin).
- **S48 (j)** in `tests/viper-smoke/memory/` (hand-written, not emitted by the tool or linted):
  - `s48_j_fill.vpr`: verified. A fill loop with `p[i].x` and `p[i].y` under quantifiers, trigger `loc(member(loc(block_of(p),q0),j),0)`, plus a member array `p->a` in block-term form.
  - `s48_j_fill_fail.vpr`: the loop writes 2 against an invariant of 1 (`invariant-preserved`).
  - `s48_j_vacuity_fail.vpr`: five planted false asserts, all reported.
- **S50 was never run.** There are no `s50*` fixtures, and `S50` appears only in plan text and `m8.md:155,209`.

## 5. Pages: sentences saying "not supported"

- `P/memory.adoc` 1376–1384 (`#quantifiers`, 1302): "Not supported yet… in a `forall`, … a pointer argument other than a parameter (in a contract) or a pointer variable, local array or global array (in a loop or a `check`), … structure members and array members under the quantifier, and the positions … lists."
- `P/memory.adoc` 640–642 (array members): "A contract cannot yet name part of an array member (…) or pass it to a quantifier or a `pure` function."
- `P/memory.adoc` 1689–1692 (`#global-arrays`, 1661): "A contract cannot yet name part of a global array … or pass it to a quantifier or a `pure` function (a loop invariant and a `check` can)."
- `P/memory.adoc` 3756–3758 (`#not-yet`, 3720): "an array member as the argument of a quantifier or a `pure` function anywhere, and a global array as one in a contract".
- `P/annotations.adoc` (`=== forall`, 1565):
  - 1620–1622: "A pointer argument whose elements `f` reads is a pointer parameter in a contract, and a pointer variable, a local array or a global array in a loop invariant or a `check`…".
  - 1595–1601 lists what `E` may do, with no mention of members.
- `P/annotations.adoc` 1346–1350 (pure functions, 1330): parameters are those scalar types "or pointers to them (or to pointers), and, in a getter, pointers to structures…".
- `P/tutorial/arrays.adoc` 391 ("What is next", 389): "A quantifier inside another is not supported yet; nor is a quantifier over a member of a structure or over the cells of a matrix." Related sections: "Arrays in aggregates" (190), "A fact about every element" (62).
- **`P/error-messages.adoc` has no entry for `forall_function`, `forall_argument_mismatch` or `pure_function`.** It mentions `forall` only at 16–24, 594–608 and 737. The tags are described in `annotations.adoc` (1360, 1607, 1618).

## 6. Consumers: nothing found that uses the forms

- **VeriFast ports:** only `carrays.c`, `memcmp.c` and `memcpy.c` use `forall`, all over scalar pointers. No port is narrowed or missing for want of F, as far as their headers and `m8.md` show.
- **vlibc:** `third_party/vlibc/src/string.c` invariants (52, 70, 106, 135, 171) and `include/vlibc/string.h` are all over byte pointer parameters.
- **Tutorial:** no quantifier over members.
- **`plan.md:282-292`** (acceptance): "array sum/max with a quantifier". It adds that "'Every construct' means every construct M4 builds under the consumer rule".
- **`plan.md:217-218`:** "**Moved to M8** by decision 2 of the re-plan of 2026-12-04 (fail closed…): **M4.5e3** … and **M4.5e4**". Also `plan.md:265` and `:447`. The row is still M8 there, so the planning has to move it back.
- **`m8.md:231`:** "the owner declined them for Part F (question 412); no port uses a quantifier".
- **`m8.md:136-147`:**
  - `apply_frame` and `contract_read` skip structure-pointee sites, and "Part F… starts from that".
  - "Question 416's texts were never re-pointed", and "M4.5e3's planning reads them".
- **`m8.md:153-158`:** "Estimate 2 sessions, likely 3", and "Its planning re-surveys before it relies on a line". `m8.md:209` holds the old `plan.md` row, which says "M4.8 needs it".
- **`m4.8.md:247-248`:** M4.8 "needs … M4.5e3".
- **`m4.8-triage.md:83` (F10):** "`struct_array_loop_malloc_fill`, `_owner_member_reassign`, `_partnerless` | M8 (the first is M4.5e3's, already M8)".
- `consumer-audit-2026-12-04.md` mentions quantifiers only for scalar arrays (lines 89, 143, 156-160).

## 7. Questions

- **412** (old plan line 90): "**Neither: item 14 as written**" (no member array of structures and no matrix row as the argument).
- **416** (`questions.md:139-145`): three texts name Part F for forms belonging to M4.5f1 and M4.5e2 (now M8). The record stands and the texts are to be re-pointed. `:348-356` lists it as awaiting the owner's review.
- **419** (`:74`): a global array of structures as the argument is M4.5e3's if S50 (d) passes.
- **429:** the sweep for 416's "Part F" texts was not done.

Homes of the older narrowings (`questions.md:45-48`, `m8.md:231`):

| Question | Rejected | Home |
|---|---|---|
| 253 | multi-class false alarm when only one class's term occurs | M8 |
| 255 | multi-class guard reading memory, arithmetic over two classes | M8 |
| 259 | in a `check`, unindexed reads and pointer elements; in loops and checks, `*p` or a pointer argument used as a value | M8 |
| 261 | in loops and checks, arithmetic on two reads | M8 |
| 265, 266 | `forall` naming a function with a contract; calls under a binder | M8 (266 was M4.5f2's before) |
| 287 | `must_init` filler whose invariant applies a function (internal error) | M4.8 |

**Numbers:** the highest used in `questions.md` is **1863**. `handoff.md` section 2 step 10 reserves ranges up to 1899 (MA), so **1900 upward is free**. Record 0079 and 0080 are reserved for MA.

## 8. Test counts

- **417** files under `tests/memory/` match `cerastes_forall` or `cerastes::forall` (497 under all of `tests/`). These are file matches, not strictly test cases.
- **7** of them involve a range or pointer over structures at all. This is from a regex heuristic, so treat it as approximate:
  - `range_struct_forall_beside.c` and its `_wrong` and `_unframed` negatives (the quantifier is over an `int` array beside a structure range).
  - `ptr_spec_wf_ties.c` and `_wrong`.
  - `struct_array_reject_annotations.c` and `forall_reject_member_array_code.c`.
