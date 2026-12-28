# Step 0: causes of the differences, checked (il-analyst, 2026-12-27)

Method: cerastes 96b99e7772 (tip-wt, unchanged) built against the fork at each first-parent commit after the pin
(il-analyst-1/build-pt.sh: af87a2a638 = +0035, a8fafbf1ee = +written, 8f77e97627 = +event, 6c15c3f392 = +0036,
3f2897e5ce = +0037..0039, 65975fd99e = +0044, 59dcfb6e98 = +0045, frozen/tip = +origins), every differing run repeated at
each (front end and silicon_timeout hook; attr.py -> tables.jsonl, probes.jsonl, rest.jsonl). IL: il_display of the
user's functions, pin against tip (ilx.py -> ilx-tables.jsonl, ilx-nr.jsonl). 0045, "written" and origins change no row.

## (i) `expect:` rows (all under tests/)
| file | guess | TRUE cause | IL evidence |
|---|---|---|---|
| memory/negative/const_stat_reject_constant_dropped | 0036 | **0035 and 0036** (WRONG/incomplete): 0035 removes L129, 142, 155, 168, 182; 0036 removes L30..120, adds #2784@L169 | +0035: 264 new entries in user functions, 16 eok_dot_member_call, 8 local-expr-node-ref; +0036: #2784 stops the back end (no function IL) |
| scalar/negative/attr_dropped_using_enum_linkage | 0039 | 0039 (point +0037..0039) | user functions' IL identical; only warnings #1847-D L20, L22 |
| reject_constant_dropped_bound_wrong | 0036 | **0035 then 0036** (incomplete): 0035 adds unsupported_type L37/49/84, internal_inconsistency L60 (exit 3); 0036 replaces all with #175@L36 | 234 new: enk_sizeof, local-expr-node-ref, eok_dot_member_call; 0036: integer_value 2 -> 1 in f |
| reject_constant_dropped_converted_wrong | 0035 (L239), 0036 (L156) | confirmed | 534 new, switch-case-entry, eok_dot_member_call; 0036: sub_long 0 -> -1, mod_size 0 -> 1 |
| reject_constant_dropped_loop_wrong | 0035 | 0035 (L12) | 177 new, local-expr-node-ref, enk_sizeof. (0036 changes values only: 2UL -> 1UL, 5 times) |
| reject_constant_dropped_sizeof_wrong | 0035 | **0036 (WRONG)**: the added unsupported_declaration@L12 appears at +0036; 0035 changes only the message of L12 | +0036: integer_value 3UL gone, vla-dimension new |
| reject_mode_query_dropped_bound_wrong | 0035 | confirmed | enk_statement, eok_dot_member_call, local-expr-node-ref |
| reject_mode_query_names | 0035 | confirmed | 251 new, calls of __builtin_constant_p, __builtin_object_size, is_constant_evaluated |
| reject_statement_expression_dropped | 0035 | confirmed | enk_statement, local-expr-node-ref |

## (ii) message only
| file(s) | guess | TRUE cause | IL evidence |
|---|---|---|---|
| system_pragma_macro_tail_operand_macro.c (c23, c++20) | event 8f77e97627 (inferred) | confirmed: changes exactly at +event | il_display pin and tip identical (--c23; it does not print the event's extent): IL line UNCLEAR, bisection only |
| reject_constant_dropped_{address,case,label_converted,value}_wrong | 0035 | confirmed | new eok_dot_member_call under switch-case-entry / local-expr-node-ref |
| reject_mode_query_contract; reject_statement_expression_{argument_order,no_semicolon}_wrong | 0035 | confirmed | new __builtin_constant_p call / enk_statement |
(converted, sizeof and bound also change text at +0035.)

## (iii) walker listing and two readings
All confirmed: const_stat listing stops at +0036 (exit 2, #2784); attr_dropped warnings at +0037..0039; bound_wrong
"subscript out of range" L36 at +0036; loop_wrong `const 2 -> const 1` at L60, 79, 95 at +0036. The three two-readings
rows are these diagnostics (not re-run as readings).

## 62 wrong programs (36 rows differ)
- Rows 21, 22 (K/z21, z14): guess 0036 (heuristic): confirmed.
- Row 23 (K/z18): guess 0035 / 0044: **0036 (WRONG)**.
- The other 33 rows (N/, R/): **0035**; 0044 has no part.

## Probes
- 141 newly refused: **137 0035, 4 0044** (m-side t29.cpp, tables/f3/g2.c, h1.c, h2.c). Guess "0035 / 0044" otherwise.
- 9 exit changes: 7 (gcc38, m5/u2, u3, u5, m9/r37, r38, r39) at +0037..0039 (not split further); **2 (m2/x1, m4/y1,
  exit 2 -> 3) 0035**: internal_inconsistency "an expression with a side effect would be encoded twice".
- The diag and text probe rows were not re-attributed.
