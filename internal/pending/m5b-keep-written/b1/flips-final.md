# The nine existing tests whose `expect:` lines change (S/step0/differences.md (i)); all c++20. Nothing here is edited.
Columns: **today** = the file's expect lines (the pin); **Commit 1** = measured on S/frozen/c1, no prover; **dev14** = a preview
on edg-backend-C2's latest development build (NOT final); **Commit 2 final** = to fill. UE = cerastes-unsupported_expression.
Only the lines that differ between columns are tabled. Rebuild the table: `python3 -I S/flips_table.py "Commit 1 (c1)=<bin>" ...`.

## What each file would become (to be confirmed by the last column)
1. const_stat_reject_constant_dropped.cpp: its program no longer reaches the units (the front end refuses `static_assert(g.x == 2)`). Replace by
   the TWO files under drafts/replacements/ (`== 1`): 8 + 5 lines, all UE, measured exact on c1 and dev14. In one file the 5
   namespace-scope units are not reported once a unit in a function is refused, so a one-token edit would lose them.
2. attr_dropped_using_enum_linkage.cpp: the same two errors and warning, plus two new lines, `frontend-warning invalid_attribute_location` at L20 and L22 (the harness's own name).
3. reject_constant_dropped_bound_wrong.cpp: the front end's error 175 at L36 hides all six. Replace by
   drafts/tests/scalar/negative/reject_constant_dropped_compare_bound_wrong.cpp (the six units kept, plus row 22): 7 lines, exact on dev14 (c1 exits 3 at its typedef).
4. reject_constant_dropped_converted_wrong.cpp: L156 category to case_not_in_enumeration (unless Commit 2 reports UE again); L239 goes (the unit
   alone is still refused at L239; in one file it is not reported).
5. reject_constant_dropped_loop_wrong.cpp: one line added, UE @ L12.
6. reject_constant_dropped_sizeof_wrong.cpp: one line added, unsupported_declaration @ L12 (the variable length array).
7. reject_mode_query_dropped_bound_wrong.cpp: L13 and L14 go, UE @ L15 (the file's warning at L14 stays).
8. reject_mode_query_names.cpp: L54 and L55 become one UE at L56; L69 and L73 are no longer reported beside the others (each still refused alone).
9. reject_statement_expression_dropped.cpp: the second line moves from L19 to L20.
For 4 and 8 a line that is no longer reported loses nothing only if the unit is refused alone: Step 0 checked that on the tip; recheck on the final build.

## Measured

### memory/negative/const_stat_reject_constant_dropped.cpp

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L30 | UE | - | - | |
| L42 | UE | - | - | |
| L55 | UE | - | - | |
| L67 | UE | - | - | |
| L80 | UE | - | - | |
| L93 | UE | - | - | |
| L106 | UE | - | - | |
| L120 | UE | - | - | |
| L129 | UE | - | - | |
| L142 | UE | - | - | |
| L155 | UE | - | - | |
| L168 | UE | - | - | |
| L169 | - | terse_static_assert | terse_static_assert | |
| L182 | UE | - | - | |

### scalar/negative/attr_dropped_using_enum_linkage.cpp
Unchanged in all columns: L24 attributes_ignored (warning), unsupported_attribute

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L20 | - | invalid_attribute_location (warning) | invalid_attribute_location (warning) | |
| L22 | unsupported_attribute | invalid_attribute_location (warning), unsupported_attribute | invalid_attribute_location (warning), unsupported_attribute | |

### scalar/negative/reject_constant_dropped_bound_wrong.cpp

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L22 | UE | - | - | |
| L35 | UE | - | - | |
| L36 | - | subscript_out_of_range | subscript_out_of_range | |
| L48 | UE | - | - | |
| L60 | UE | - | - | |
| L72 | UE | - | - | |
| L83 | UE | - | - | |

### scalar/negative/reject_constant_dropped_converted_wrong.cpp
Unchanged in all columns (same diagnostic): L36, L51, L66, L81, L96, L111, L126, L141, L171, L186, L201, L216, L231

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L156 | UE | case_not_in_enumeration | case_not_in_enumeration | |
| L239 | UE | - | - | |

### scalar/negative/reject_constant_dropped_loop_wrong.cpp
Unchanged in all columns (same diagnostic): L25, L43, L60, L79, L95

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L12 | - | UE | UE | |

### scalar/negative/reject_constant_dropped_sizeof_wrong.cpp

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L12 | UE | UE, unsupported_declaration | UE, unsupported_declaration | |

### scalar/negative/reject_mode_query_dropped_bound_wrong.cpp

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L13 | UE | - | - | |
| L14 | UE, is_constant_evaluated_in_nonconstexpr_context (warning) | is_constant_evaluated_in_nonconstexpr_context (warning) | is_constant_evaluated_in_nonconstexpr_context (warning) | |
| L15 | - | UE | UE | |

### scalar/negative/reject_mode_query_names.cpp
Unchanged in all columns (same diagnostic): L24, L29, L34, L39, L44, L49, L63

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L54 | UE | - | - | |
| L55 | UE, if_consteval_in_nonconstexpr_function (warning), if_consteval_nonstandard (warning) | if_consteval_in_nonconstexpr_function (warning), if_consteval_nonstandard (warning) | if_consteval_in_nonconstexpr_function (warning), if_consteval_nonstandard (warning) | |
| L56 | - | UE | UE | |
| L69 | UE | - | - | |
| L73 | UE | - | - | |

### scalar/negative/reject_statement_expression_dropped.cpp
Unchanged in all columns: L12 UE

| line | today | Commit 1 (c1) | dev14 (preview) | Commit 2 final |
|---|---|---|---|---|
| L19 | UE | - | - | |
| L20 | - | UE | UE | |
