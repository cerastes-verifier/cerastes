# Step 0: base (pin 9a224d16f2) against tip (fork 27b2162025), cerastes 96b99e7772

Lists and raw outputs: `S/step0/{base,tip}/`, `diff-*.txt`, `detail-*.tsv`, `probes.tsv`, `masked*.txt`, `wrong-rows.tsv`.

## What was compared

| what | base against tip |
|---|---|
| VIR self-test files | 11382 identical |
| .vpr and .map (17909 files each) | 35818 identical |
| exit, stdout, stderr of every verified and error test (17909 runs, silicon_timeout hook) | identical, all exit 3 at both |
| rejection record (6720 runs) | 9 test files differ (rows below) |
| raw rejection texts (6720 runs) | 18 differ (9 diag, 9 text) |
| other rejected and front-end runs (195) | identical |
| golden and frontend-* tests (run_tests.py, 505 files) | 1230 passed, 0 failed at both |
| walker listing (25023 runs) | 4 differ |
| walker oracle (136 goldens, 1924 facts) | 0 failed at both |
| two readings, raw annotated and erased (25023 runs each) | 3 tests differ; comparison result equal at both for them |
| probes (1476 files; verify and walker) | 0 newly accepted; 141 newly refused; see counts below |
| 62 wrong programs | base accepts 33, tip accepts 0 |
| cerastes --cerastes_dump_configuration | build time only |

No .vpr differs, so no Silicon run was needed or made.

## (i) Harness-visible: the test's `expect:` lines would fail at the tip

| file | mode | base | tip | fork commit (my guess) | note |
|---|---|---|---|---|---|
| tests/memory/negative/const_stat_reject_constant_dropped.cpp | c++20 | exit 2: unsupported_expression L30 L42 L55 L67 L80 L93 L106 L120 L129 L142 L155 L168 L182 | exit 2: terse_static_assert L169 only (#2784) | 0036 9e8bb66e3a | NOT in half A's FLIPS (test came with main's merge). static_assert(g.x == 2) fails now (compare is 1). Each unit alone is still refused at its line; L168's unit by #2784@L169 |
| tests/scalar/negative/attr_dropped_using_enum_linkage.cpp | c++20 | exit 2 (errors as expected) | exit 2, same errors, plus 2 unlisted warnings #1847-D attributes are not allowed here L20, L22 | 0039 7f1982a3cb | half A FLIPS 1 |
| tests/scalar/negative/reject_constant_dropped_bound_wrong.cpp | c++20 | exit 2: unsupported_expression L22 L35 L48 L60 L72 L83 | exit 2: subscript_out_of_range L36 only (#175, the front end) | 0036 9e8bb66e3a | half A FLIPS 2. Units alone: L22 L72 unchanged; L35 #175@L36; L48 and L83 gain unsupported_type on the next line; L60 (typedef char Row[DIFF]) is EXIT 3 unsupported_expression + internal_inconsistency (0035) |
| tests/scalar/negative/reject_constant_dropped_converted_wrong.cpp | c++20 | exit 2: 15 x unsupported_expression | exit 2: L156 is case_not_in_enumeration; L239 not reported | L156: 0036 9e8bb66e3a (value -1) on 0035 fe443d74f1; L239: 0035 fe443d74f1 | half A driver flips. L239 alone is still refused (unsupported_expression L239); every other line's unit keeps its line (L156: case_not_in_enumeration) |
| tests/scalar/negative/reject_constant_dropped_loop_wrong.cpp | c++20 | exit 2: L25 43 60 79 95 | exit 2: the same plus unsupported_expression L12 | 0035 fe443d74f1 | half A driver flips |
| tests/scalar/negative/reject_constant_dropped_sizeof_wrong.cpp | c++20 | exit 2: unsupported_expression L12 | exit 2: the same plus unsupported_declaration L12 (VLA) | 0035 fe443d74f1 | half A driver flips |
| tests/scalar/negative/reject_mode_query_dropped_bound_wrong.cpp | c++20 | exit 2: unsupported_expression L13, L14 | exit 2: unsupported_expression L15 only | 0035 fe443d74f1 | half A driver flips (one function) |
| tests/scalar/negative/reject_mode_query_names.cpp | c++20 | exit 2: unsupported_expression L24..49, 54, 55, 63, 69, 73 | exit 2: L54, L55, L69, L73 missing; L56 new | 0035 fe443d74f1 | half A driver flips. Units alone: each of L24..L63 refused (L54/55 as L56), L69 and L73 still refused at their lines: the name checks run only when nothing else failed |
| tests/scalar/negative/reject_statement_expression_dropped.cpp | c++20 | exit 2: unsupported_expression L12, L19 | exit 2: unsupported_expression L12, L20 | 0035 fe443d74f1 | half A driver flips |

## (ii) Message text only (same exit, category, line)

| file | mode | base | tip | fork commit | note |
|---|---|---|---|---|---|
| tests/memory/negative/system_pragma_macro_tail_operand_macro.c | c23 and c++20 | exit 2: preprocessor_state_change L19 (the driver's split-operator check: "_Pragma does not stand with its whole operand") | exit 2: preprocessor_state_change L19 ("the macro SF_OP (its expansion uses _Pragma)...") | event 8f77e97627 [inferred] | not in half A's lists; same category and line |
| tests/scalar/negative/reject_constant_dropped_address_wrong.cpp | c++20 | exit 2: unsupported_expression L21 (constant ... without keeping) | exit 2: unsupported_expression L21, other message text | 0035 fe443d74f1 | same category and line |
| tests/scalar/negative/reject_constant_dropped_case_wrong.cpp | c++20 | exit 2: unsupported_expression L22 (constant ... without keeping) | exit 2: unsupported_expression L22, other message text | 0035 fe443d74f1 | same category and line |
| tests/scalar/negative/reject_constant_dropped_label_converted_wrong.cpp | c++20 | exit 2: unsupported_expression L21 (constant ... without keeping) | exit 2: unsupported_expression L21, other message text | 0035 fe443d74f1 | same category and line |
| tests/scalar/negative/reject_constant_dropped_value_wrong.cpp | c++20 | exit 2: unsupported_expression L31 (constant ... without keeping) | exit 2: unsupported_expression L31, other message text | 0035 fe443d74f1 | same category and line |
| tests/scalar/negative/reject_mode_query_contract.cpp | c++20 | exit 2: unsupported_expression L11 (query of compile-time evaluation) | exit 2: unsupported_expression L11, other message text | 0035 fe443d74f1 | same category and line |
| tests/scalar/negative/reject_statement_expression_argument_order_wrong.cpp | c++20 | exit 2: unsupported_expression L14 (statement expression) | exit 2: unsupported_expression L14, other message text | 0035 fe443d74f1 | same category and line |
| tests/scalar/negative/reject_statement_expression_no_semicolon_wrong.cpp | c++20 | exit 2: unsupported_expression L13 (statement expression) | exit 2: unsupported_expression L13, other message text | 0035 fe443d74f1 | same category and line |

## (iii) Anything else

| file | mode | base | tip | fork commit |
|---|---|---|---|---|
| walker listing: tests/memory/negative/const_stat_reject_constant_dropped.cpp | c++20 | exit 0 | exit 2, static_assert L169 | 0036 9e8bb66e3a |
| walker listing: tests/scalar/negative/attr_dropped_using_enum_linkage.cpp | c++20 | exit 0 | exit 0, warnings #1847-D L20, L22 | 0039 7f1982a3cb |
| walker listing: tests/scalar/negative/reject_constant_dropped_bound_wrong.cpp | c++20 | exit 0 | exit 0, warning: subscript out of range L36 | 0036 9e8bb66e3a |
| walker listing: tests/scalar/negative/reject_constant_dropped_loop_wrong.cpp | c++20 | const 2 at L60, L79, L95 | const 1 | 0036 9e8bb66e3a |
| two readings (annotated, erased): const_stat_reject_constant_dropped.cpp | c++20 | annotated: vlibc spec_marker errors (preprocess mode) | static_assert L169 error instead; comparison result 0 = equal at both | 0036 9e8bb66e3a |
| two readings: attr_dropped_using_enum_linkage.cpp | c++20 | exit 0 | warnings L20, L22 in both readings; comparison equal at both | 0039 7f1982a3cb |
| two readings: reject_constant_dropped_bound_wrong.cpp | c++20 | 1 error | 2 errors (#175 L36) in both readings; comparison equal at both | 0036 9e8bb66e3a |

## The 62 wrong programs (`planning/wrong/`, C++20): rows whose exit, category or line differ

36 rows differ; the other 26 keep exit, category and line (all 62 refused at the tip).

| row | name | base | tip | fork commit |
|---|---|---|---|---|
| 21 | K/z21 | exit 2: unsupported_expression@L12[a constant that the front end computed without keeping what was writte] | exit 2: 175-D@L12 | 0036 9e8bb66e3a [heuristic] |
| 22 | K/z14 | exit 2: unsupported_expression@L12[a constant that the front end computed without keeping what was writte] | exit 2: 175-D@L12 | 0036 9e8bb66e3a [heuristic] |
| 23 | K/z18 | exit 2: unsupported_expression@L12[a constant that the front end computed without keeping what was writte] | exit 2: unsupported_expression@L12[an expression of kind enk_sizeof]; unsupported_declaration@L12[a variable length array] | 0035 fe443d74f1 / 0044 [heuristic] |
| 26 | N/c09 | accepted | exit 2: unsupported_expression@L12[a member function call]; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| 27 | N/d14 | accepted | exit 3: unsupported_expression@L12[a member function call]; internal_inconsistency@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| 28 | N/g15 | accepted | exit 2: unsupported_expression@L13[a member function call]; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| 29 | N/d15 | accepted | exit 3: unsupported_expression@L12[a member function call]; internal_inconsistency@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| 30 | N/b03 | accepted | exit 2: unsupported_expression@L11[a member function call]; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| 31 | N/d13 | accepted | exit 2: unsupported_expression@L12[a member function call]; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| 32 | N/c22 | accepted | exit 2: unsupported_expression@L12[a member function call]; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| 33 | N/c08 | accepted | exit 2: unsupported_expression@L13[a member function call]; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| 34 | N/m06 | accepted | exit 2: unsupported_expression@L11[a member function call]; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| 35 | N/f05 | accepted | exit 2: side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| 36 | N/k02 | accepted | exit 2: side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| 37 | N/u01 | accepted | exit 2: unsupported_type@L12[type "std::__1::conditional_t<false, long, int> (a template instance w]; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| 41 | R/a01 | accepted | exit 2: unsupported_expression@L17[a member function call]; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 42 | R/a02 | accepted | exit 2: unsupported_expression@L17[a member function call]; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 43 | R/a07 | accepted | exit 2: unsupported_expression@L17[a member function call]; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 44 | R/a11 | accepted | exit 2: unsupported_expression@L17[a struct temporary used as anything but an argument, a returned value,]; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 45 | R/a12 | accepted | exit 2: unsupported_expression@L17[a member function call]; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 46 | R/a20 | accepted | exit 2: unsupported_expression@L17[a member function call]; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 47 | R/b02 | accepted | exit 3: unsupported_expression@L17[a member function call]; internal_inconsistency@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 48 | R/b03 | accepted | exit 3: unsupported_expression@L17[a member function call]; internal_inconsistency@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 49 | R/b12 | accepted | exit 2: unsupported_expression@L17[a member function call]; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| 50 | R/b15 | accepted | exit 2: side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 51 | R/e05 | accepted | exit 2: unsupported_expression@L18[a member function call]; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 52 | R/e01 | accepted | exit 2: unsupported_expression@L18[a member function call]; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 53 | R/e04 | accepted | exit 2: unsupported_expression@L18[a member function call]; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 54 | R/e09 | accepted | exit 2: unsupported_expression@L19[a member function call]; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| 55 | R/e12 | accepted | exit 2: unsupported_expression@L18[a member function call]; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 56 | R/e13 | accepted | exit 2: unsupported_expression@L18[a member function call]; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 57 | R/e14 | accepted | exit 2: unsupported_expression@L18[a member function call]; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 58 | R/e15 | accepted | exit 2: unsupported_expression@L18[a member function call]; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 59 | R/e17 | accepted | exit 2: unsupported_expression@L18[a member function call]; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| 60 | R/x01 | accepted | exit 2: unsupported_expression@L19[a member function call]; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| 61 | R/x03 | accepted | exit 2: unsupported_expression@L19[a member function call]; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |

## Probes (not tests): every verify row that differs

Classes: diag 132, exit 9, newly-refused 141, text 81 (exit = exit status differs; newly-refused = accepted at base). Commit column is a heuristic for il-analyst.

| class | file (under internal/pending, __ for /) | base | tip | fork commit |
|---|---|---|---|---|
| diag | m5b-keep-written__a1__probes-audit-m2__k1.cpp.c++20 | exit 2 unsupported_declaration@L29 | exit 2 unsupported_expression@L22; unsupported_expression@L23; unsupported_expression@L26; unsupported_expression@L28; unsupported_declaration@L29; unsupported_expression@L30 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-m2__k2.c.c23 | exit 2 unsupported_expression@L21; call_without_contract@L25; unsupported_declaration@L28 | exit 2 unsupported_expression@L20; unsupported_expression@L21; unsupported_expression@L24; call_without_contract@L25; unsupported_expression@L26; unsupported_expression@L27; unsupported_declaration@L2 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-m2__p13.c.c23 | exit 2 int_in_truth_context@L10; unsupported_expression@L12; unsupported_expression@L13; call_without_contract@L14; unsupported_expression@L19; int_in_truth_context@L22; constant_logical_operand@L22;  | exit 2 unsupported_expression@L7; unsupported_expression@L9; unsupported_expression@L10; unsupported_expression@L11; unsupported_expression@L12; unsupported_expression@L13; call_without_contract@L14;  | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-m2__p2.cpp.c++20 | exit 2 unsupported_declaration@L4; unsupported_declaration@L6; unsupported_type@L8; unsupported_declaration@L9; unsupported_declaration@L10; unsupported_declaration@L11; unsupported_declaration@L12; u | exit 2 unsupported_declaration@L4; unsupported_declaration@L6; unsupported_type@L8; unsupported_declaration@L9; unsupported_declaration@L10; unsupported_declaration@L11; unsupported_declaration@L12; u | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-m2__p7.cpp.c++20 | exit 2 unsupported_declaration@L3; unsupported_expression@L3; unsupported_expression@L4; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_expression@L6;  | exit 2 unsupported_declaration@L3; unsupported_expression@L3; unsupported_expression@L4; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_expression@L5; unsupported_declaration@L6;  | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-m__t26.c.c23 | exit 2 unsupported_declaration@L6; unsupported_expression@L7; unsupported_expression@L10; unsupported_attribute@L11; unsupported_type@L18; unsupported_expression@L20; unsupported_type@L25; unsupported | exit 2 unsupported_expression@L4; unsupported_expression@L5; unsupported_expression@L6; unsupported_declaration@L6; unsupported_expression@L7; unsupported_expression@L8; unsupported_expression@L9; uns | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-m__t27.c.c23 | exit 2 unsupported_expression@L4; call_without_contract@L8; unsupported_expression@L9 | exit 2 unsupported_expression@L3; unsupported_expression@L4; unsupported_expression@L5; unsupported_expression@L6; call_without_contract@L8; unsupported_expression@L9 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__a1__probes-audit-m__t29.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L2 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-m__t31.cpp.c++20 | exit 2 unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L8; unsupported_expression@L9 | exit 2 unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L4; unsupported_expression@L7; unsupported_expression@L8; unsupported_expression@L9; u | 0035 fe443d74f1 / 0044 [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__gcc38.cpp.c++20 | exit 3 cerastes: error: internal error in the front end (the program was not checked) | exit 2 2352@L11; 3032@L11 | crash fixes 0037/0038/0039 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__gcc39.cpp.c++20 | exit 2 cerastes: error: <R>/internal/pending/m5b-keep-written/a1/probes-audit-x/gcc39.cpp: nothing to verify (no function with  | exit 2 "<R>/internal/pending/m5b-keep-written/a1/probes-audit-x/gcc39.cpp", line 2: warning #1847-D: attributes are not allowed | 0039 7f1982a3cb [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__dyn.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__enumb.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__g1.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__gt.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__hi.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__intneg.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__lo.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__lt.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__sc.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__scuc.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__unspec.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__unspecx.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__k36__wc.cpp.c++20 | exit 2 70@L4 | exit 2 70@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__ke.cpp.c++20 | exit 2 unsupported_declaration@L17; unsupported_declaration@L23; unsupported_declaration@L25; unsupported_declaration@L26; unsupported_declaration@L27 | exit 2 unsupported_declaration@L17; unsupported_declaration@L23; unsupported_declaration@L25; unsupported_declaration@L26; unsupported_declaration@L27; unsupported_expression@L43; side_effect_not_eval | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__ke2.cpp.c++20 | exit 2 unsupported_declaration@L22; unsupported_declaration@L28; unsupported_declaration@L30; unsupported_declaration@L31; unsupported_declaration@L32; unsupported_declaration@L79; unsupported_declara | exit 2 unsupported_declaration@L22; unsupported_declaration@L28; unsupported_declaration@L30; unsupported_declaration@L31; unsupported_declaration@L32; unsupported_expression@L48; side_effect_not_eval | 0035 fe443d74f1 / 0044 [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__m2__x1.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_expression@L8; unsupported_expression@L9; | exit 3 unsupported_declaration@L1; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_expression@L8; unsupported_expression@L9; | 0035 fe443d74f1 / 0044 [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__m4__y1.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_expression@L7 | exit 3 unsupported_declaration@L1; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_expression@L7 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__m5__u1.cpp.c++20 | ACCEPTED  | ACCEPTED  | 0035 fe443d74f1 / 0044 [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__m5__u2.cpp.c++20 | exit 3 "<R>/internal/pending/m5b-keep-written/a1/probes-audit-x/m5/u2.cpp", line 2: internal error #2656: assertion failed at:  | exit 2 unsupported_declaration@L2 | crash fixes 0037/0038/0039 [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__m5__u3.cpp.c++20 | exit 3 "<R>/internal/pending/m5b-keep-written/a1/probes-audit-x/m5/u3.cpp", line 3: internal error #2656: assertion failed at:  | exit 2 1847@L3 | crash fixes 0037/0038/0039 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__m5__u4.cpp.c++20 | exit 2 1866@L3; 1866@L4 | exit 2 1847@L3; 1847@L4 | 0039 7f1982a3cb [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__m5__u5.cpp.c++20 | exit 3 "<R>/internal/pending/m5b-keep-written/a1/probes-audit-x/m5/u5.cpp", line 4: internal error #2656: assertion failed at:  | exit 2 unsupported_attribute@L4 | crash fixes 0037/0038/0039 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__m5__u6.cpp.c++20 | exit 2 1866@L3; 1866@L3 | exit 2 1847@L3; 1847@L3 | 0039 7f1982a3cb [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__m7__c1.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_type@L4; unsupported_declaration@L5; unsupported_type@L5; unsupported_declaration@L6; unsupported | exit 2 unsupported_declaration@L1; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_type@L4; unsupported_declaration@L5; unsupported_type@L5; unsupported_declaration@L6; unsupported | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__m8__a6.cpp.c++20 | exit 2 unsupported_declaration@L2; unsupported_declaration@L3; unsupported_type@L3 | exit 2 unsupported_declaration@L2; unsupported_declaration@L3; unsupported_expression@L3; unsupported_type@L3 | 0035 fe443d74f1 / 0044 [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__m9__r37.c.c23 | exit 3 cerastes: error: internal error in the front end (the program was not checked) | exit 2 cerastes: error: <R>/internal/pending/m5b-keep-written/a1/probes-audit-x/m9/r37.c: nothing to verify (no function with a | crash fixes 0037/0038/0039 [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__m9__r38.cpp.c++20 | exit 3 cerastes: error: internal error in the front end (the program was not checked) | exit 2 unsupported_type@L1; unsupported_attribute@L1 | crash fixes 0037/0038/0039 [heuristic] |
| exit | m5b-keep-written__a1__probes-audit-x__m9__r39.cpp.c++20 | exit 3 "<R>/internal/pending/m5b-keep-written/a1/probes-audit-x/m9/r39.cpp", line 2: internal error #2656: assertion failed at: | exit 2 unsupported_declaration@L2 | crash fixes 0037/0038/0039 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__m9__r39b.cpp.c++20 | ACCEPTED  | ACCEPTED  | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__defarg.cpp.c++20 | exit 3 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L7; unsupported_declaration@L8; unsupported_type@L8; unsup | exit 3 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L5; unsupported_expression@L6; unsupported_expression@L7;  | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__enum.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsupported_statement@L12; unsupp | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsupported_statement@L12; unsupp | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__enum2.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsupported_statement@L12; unsupp | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsupported_statement@L12; unsupp | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__lamdef.cpp.c++20 | exit 3 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L7; unsupported_declaration@L8; unsupported_type@L8; unsup | exit 3 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L5; unsupported_expression@L6; unsupported_expression@L7;  | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__lenum.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__lenumk.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__scoped.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsupported_statement@L12; unsupp | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsupported_statement@L12; unsupp | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__sdm.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsup | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsup | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__str.cpp.c++20 | exit 3 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L7; unsupported_declaration@L8; unsupported_type@L8; unsup | exit 3 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L5; unsupported_expression@L6; unsupported_expression@L7;  | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__szdef.cpp.c++20 | exit 3 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L7; unsupported_declaration@L8; unsupported_type@L8; unsup | exit 3 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_expression@L5; unsupported_expression@L6; unsupported_expression@L7;  | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__mx__tref.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsup | exit 2 unsupported_declaration@L1; unsupported_declaration@L2; unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L8; unsupported_type@L8; unsupported_expression@L8; unsup | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__a1__probes-audit-x__p3.cpp.c++20 | exit 2 unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_expression@L8; unsupported_expression@L10; unsupported_type@L12; unsupported_expression@L13; unsu | exit 2 unsupported_declaration@L3; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_expression@L8; unsupported_expression@L9; unsupported_expression@L10; unsupported_type@L12; unsup | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__r3__l1.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L4; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L8; unsupported_declaration@L9; unsupported_declaration@L | exit 2 unsupported_declaration@L1; unsupported_declaration@L4; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L8; unsupported_declaration@L9; unsupported_declaration@L | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__r5__f1.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L8; unsupported_declaration@L | exit 2 unsupported_declaration@L1; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L8; unsupported_declaration@L | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__a1__probes-audit-x__r6__f1.cpp.c++20 | exit 2 unsupported_declaration@L1; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L8; unsupported_declaration@L | exit 2 unsupported_declaration@L1; unsupported_declaration@L4; unsupported_declaration@L5; unsupported_declaration@L6; unsupported_declaration@L7; unsupported_declaration@L8; unsupported_declaration@L | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__a1__tables__f3__g2.c.c23 | ACCEPTED  | exit 2 unsupported_expression@L6 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__a1__tables__f3__h1.c.c23 | ACCEPTED  | exit 2 unsupported_expression@L7 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__a1__tables__f3__h2.c.c23 | ACCEPTED  | exit 2 unsupported_expression@L6 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-i__b__b4.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__a1.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__a13.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a2.cpp.c++20 | exit 2 unsupported_declaration@L6 | exit 2 unsupported_declaration@L6; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a3.cpp.c++20 | exit 2 unsupported_expression@L11; call_without_contract@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a3b.cpp.c++20 | exit 2 unsupported_expression@L11; call_without_contract@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a4.cpp.c++20 | exit 2 unsupported_declaration@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a4b.cpp.c++20 | exit 2 unsupported_declaration@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a5.cpp.c++20 | exit 2 line_directive_in_verify@L12 | exit 2 unsupported_expression@L1; line_directive_in_verify@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a5b.cpp.c++20 | exit 2 line_directive_in_verify@L12 | exit 2 unsupported_expression@L1; line_directive_in_verify@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__a7.cpp.c++20 | exit 2 unsupported_declaration@L11 | exit 2 unsupported_declaration@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a8.cpp.c++20 | exit 2 unsupported_expression@L11; call_without_contract@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__a9.cpp.c++20 | exit 2 unsupported_declaration@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__c1.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__c1b.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__c2.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_declaration@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__c2m.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_declaration@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__c2s.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__c2v.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__c3.cpp.c++20 | exit 2 unsupported_declaration@L6 | exit 2 unsupported_declaration@L6; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__c3b.cpp.c++20 | exit 2 unsupported_declaration@L6 | exit 2 unsupported_declaration@L6; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__c3c.cpp.c++20 | exit 2 unsupported_declaration@L6 | exit 2 unsupported_declaration@L6; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__c3d.cpp.c++20 | exit 2 unsupported_declaration@L6 | exit 2 unsupported_declaration@L6; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__c3e.cpp.c++20 | exit 2 unsupported_declaration@L6 | exit 2 unsupported_declaration@L6; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__c4.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__c6.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__c7.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__c8.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__c9.cpp.c++20 | exit 2 unsupported_expression@L6; unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__h1.cpp.c++20 | exit 2 unsupported_expression@L4 | exit 2 unsupported_expression@L4 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__h2.cpp.c++20 | exit 2 system_header_pragma_in_verify@L1 | exit 2 system_header_pragma_in_verify@L1; unsupported_expression@L2 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__x12.cpp.c++20 | exit 2 unsupported_expression@L16 | exit 2 unsupported_expression@L16 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__y13.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12; unsupported_declaration@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__z1.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__z13.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 175-D@L11 | 0036 9e8bb66e3a [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__z14.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 175-D@L12 | 0036 9e8bb66e3a [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__z15.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 175-D@L12 | 0036 9e8bb66e3a [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__z18.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12; unsupported_declaration@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__z19.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_declaration@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__z20.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 175-D@L12 | 0036 9e8bb66e3a [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__z21.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 175-D@L12 | 0036 9e8bb66e3a [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__z3.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-k__p__z4.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 145@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__z5.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__z6.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__z7.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__z8.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-k__p__z9.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__a01.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__a02.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__a27.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__b01.cpp.c++20 | exit 2 side_effect_not_evaluated@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__b02.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__b03.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__b04.cpp.c++20 | exit 2 side_effect_not_evaluated@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__b06.cpp.c++20 | exit 2 unsupported_type@L11; side_effect_not_evaluated@L11 | exit 2 unsupported_type@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__b07.cpp.c++20 | exit 2 side_effect_not_evaluated@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__b08.cpp.c++20 | exit 2 side_effect_not_evaluated@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__b09.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11; unsupported_type@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__b17.cpp.c++20 | exit 2 side_effect_not_evaluated@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__b18.cpp.c++20 | exit 2 side_effect_not_evaluated@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__b19.cpp.c++20 | exit 2 side_effect_not_evaluated@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__b20.cpp.c++20 | exit 2 unsupported_type@L11; side_effect_not_evaluated@L11 | exit 2 unsupported_type@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__base.cpp.c++20 | exit 2 unsupported_expression@L9 | exit 2 unsupported_expression@L9 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__c01.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__c02.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c03.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L10; side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__c05.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__c07.cpp.c++20 | exit 2 unsupported_expression@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c08.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c09.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__c10.cpp.c++20 | exit 2 unsupported_expression@L12; unsupported_expression@L12; unsupported_expression@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c13.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L10; side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c14.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L10; side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__c15.cpp.c++20 | exit 2 unsupported_expression@L12; unsupported_expression@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c16.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__c17.cpp.c++20 | exit 2 unsupported_expression@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__c18.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c19.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c20.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c22.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c23.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__c24.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d01.cpp.c++20 | exit 2 side_effect_not_evaluated@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d02.cpp.c++20 | exit 2 side_effect_not_evaluated@L20 | exit 2 unsupported_expression@L20; side_effect_not_evaluated@L20 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d03.cpp.c++20 | exit 2 side_effect_not_evaluated@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d04.cpp.c++20 | exit 2 unsupported_expression@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d05.cpp.c++20 | exit 2 side_effect_not_evaluated@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d06.cpp.c++20 | exit 2 side_effect_not_evaluated@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d07.cpp.c++20 | exit 2 side_effect_not_evaluated@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d08.cpp.c++20 | exit 2 side_effect_not_evaluated@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__d09.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d10.cpp.c++20 | exit 2 side_effect_not_evaluated@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d11.cpp.c++20 | exit 2 side_effect_not_evaluated@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d12.cpp.c++20 | exit 2 side_effect_not_evaluated@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__d13.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__d14.cpp.c++20 | ACCEPTED  | exit 3 unsupported_expression@L12; internal_inconsistency@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__d15.cpp.c++20 | ACCEPTED  | exit 3 unsupported_expression@L12; internal_inconsistency@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__d16.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d17.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__d18.cpp.c++20 | ACCEPTED  | exit 3 unsupported_expression@L12; internal_inconsistency@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d19.cpp.c++20 | exit 2 side_effect_not_evaluated@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__d20.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d23.cpp.c++20 | exit 2 side_effect_not_evaluated@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__d24.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__d25.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__d26.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d27.cpp.c++20 | exit 2 unsupported_expression@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d28.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__d29.cpp.c++20 | exit 2 unsupported_expression@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__e03.cpp.c++20 | exit 2 side_effect_not_evaluated@L12 | exit 2 missing_decreases@L12; unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__e05.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 missing_decreases@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__e06.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 missing_decreases@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__e07.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 missing_decreases@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f02.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f04.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f05.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__f07.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 side_effect_not_evaluated@L11; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f09.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f10.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f11.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f13.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f15.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f16.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f17.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__f18.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g07.cpp.c++20 | exit 2 side_effect_not_evaluated@L6 | exit 2 unsupported_expression@L4; side_effect_not_evaluated@L6; unsupported_expression@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__g09.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g10.cpp.c++20 | exit 2 side_effect_not_evaluated@L6 | exit 2 unsupported_expression@L4; side_effect_not_evaluated@L6; unsupported_expression@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__g12.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__g13.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g14.cpp.c++20 | exit 2 side_effect_not_evaluated@L13 | exit 2 2784@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__g15.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g16.cpp.c++20 | exit 2 unsupported_expression@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g17.cpp.c++20 | exit 2 unsupported_expression@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__g18.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g19.cpp.c++20 | exit 2 side_effect_not_evaluated@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g20.cpp.c++20 | exit 2 side_effect_not_evaluated@L13 | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__g21.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__g22.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L13; side_effect_not_evaluated@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g23.cpp.c++20 | exit 2 unsupported_expression@L14 | exit 2 unsupported_expression@L14; side_effect_not_evaluated@L14 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__g24.cpp.c++20 | exit 2 unsupported_expression@L14 | exit 2 unsupported_expression@L14; side_effect_not_evaluated@L14 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__i12.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__i15.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 144@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k02.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__k03.cpp.c++20 | exit 2 side_effect_not_evaluated@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__k04.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k05.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k09.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k10.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k11.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k12.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k14.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k16.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L11; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k17.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L11; unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k18.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k19.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10; unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__k20.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10; unsupported_type@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__m01.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__m02.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__m03.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__m04.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__m05.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__m06.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__m07.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__m09.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__m10.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__m11.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__m12.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__n01.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__n02.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__n03.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__n04.cpp.c++20 | exit 2 side_effect_not_evaluated@L10 | exit 2 unsupported_expression@L10; side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__n05.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__n08.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10; side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__n09.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__n13.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__n15.cpp.c++20 | exit 2 side_effect_not_evaluated@L10 | exit 2 unsupported_expression@L10; side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__n16.cpp.c++20 | exit 2 unsupported_expression@L10 | exit 2 unsupported_expression@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__n17.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-n__p__n18.cpp.c++20 | exit 2 side_effect_not_evaluated@L11 | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t01.cpp.c++20 | exit 2 unsupported_type@L13 | exit 2 unsupported_type@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t02.cpp.c++20 | exit 2 unsupported_type@L13 | exit 2 unsupported_type@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t03.cpp.c++20 | exit 2 unsupported_type@L13 | exit 2 unsupported_type@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t04.cpp.c++20 | exit 2 unsupported_type@L13 | exit 2 unsupported_type@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t06.cpp.c++20 | exit 2 unsupported_expression@L13; unsupported_type@L13 | exit 2 unsupported_expression@L13; unsupported_type@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t07.cpp.c++20 | exit 2 unsupported_type@L13 | exit 2 unsupported_type@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t08.cpp.c++20 | exit 2 unsupported_type@L13 | exit 2 unsupported_type@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t09.cpp.c++20 | exit 2 unsupported_type@L13 | exit 2 unsupported_type@L13 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t10.cpp.c++20 | exit 2 unsupported_type@L14 | exit 2 unsupported_type@L14 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__auditor-n__p__t11.cpp.c++20 | exit 2 unsupported_declaration@L9; unsupported_type@L14 | exit 2 unsupported_declaration@L9; unsupported_type@L14 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__u01.cpp.c++20 | ACCEPTED  | exit 2 unsupported_type@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-n__p__u02.cpp.c++20 | ACCEPTED  | exit 2 unsupported_type@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__a01.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__a02.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__a04.cpp.c++20 | exit 2 side_effect_not_evaluated@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__a05.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__a06.cpp.c++20 | exit 2 unsupported_expression@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__a07.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__a08.cpp.c++20 | exit 2 unsupported_declaration@L17 | exit 2 unsupported_expression@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__a09.cpp.c++20 | exit 2 unsupported_expression@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__a10.cpp.c++20 | exit 2 unsupported_expression@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__a11.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__a12.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__a13.cpp.c++20 | exit 2 unsupported_expression@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__a17.cpp.c++20 | exit 2 unsupported_expression@L17 | exit 2 unsupported_declaration@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__a20.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b01.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b02.cpp.c++20 | ACCEPTED  | exit 3 unsupported_expression@L17; internal_inconsistency@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b03.cpp.c++20 | ACCEPTED  | exit 3 unsupported_expression@L17; internal_inconsistency@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b04.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b05.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b06.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b07.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b08.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b09.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b10.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b11.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b12.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__b13.cpp.c++20 | exit 2 unsupported_expression@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__b14.cpp.c++20 | exit 2 unsupported_expression@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__b15.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__b16.cpp.c++20 | exit 2 side_effect_not_evaluated@L17 | exit 2 2784@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__b17.cpp.c++20 | exit 2 side_effect_not_evaluated@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__b18.cpp.c++20 | exit 2 side_effect_not_evaluated@L17 | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c01.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c02.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c03.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c04.cpp.c++20 | exit 2 side_effect_not_evaluated@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c05.cpp.c++20 | exit 2 side_effect_not_evaluated@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c06.cpp.c++20 | exit 2 side_effect_not_evaluated@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c07.cpp.c++20 | exit 2 side_effect_not_evaluated@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c08.cpp.c++20 | exit 2 side_effect_not_evaluated@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c09.cpp.c++20 | exit 2 side_effect_not_evaluated@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c10.cpp.c++20 | exit 2 side_effect_not_evaluated@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c11.cpp.c++20 | exit 2 unsupported_expression@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c15.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c16.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c18.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c19.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c20.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c22.cpp.c++20 | exit 2 side_effect_not_evaluated@L14 | exit 2 unsupported_expression@L14; side_effect_not_evaluated@L14 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c24.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b-keep-written__planning__wrong__auditor-r6__p__c26.cpp.c++20 | exit 2 side_effect_not_evaluated@L19 | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c27.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c28.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c29.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__c30.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e01.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e02.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e03.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e04.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e05.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e06.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e07.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e08.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e09.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e10.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e12.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e13.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e14.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e15.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e16.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e17.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e18.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e19.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__e20.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w01.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w02.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w03.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w04.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w05.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L21; side_effect_not_evaluated@L21 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w06.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w07.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w08.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w13.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w15.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w16.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w17.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w18.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w19.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__w20.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L18; side_effect_not_evaluated@L18 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__x01.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__x02.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__x03.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L19; side_effect_not_evaluated@L19 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b-keep-written__planning__wrong__auditor-r6__p__x12.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L17; side_effect_not_evaluated@L17 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__edg-backend-j__u5__clamp.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__edg-backend-j__u5__gcd.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__edg-backend-j__u5__max.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__edg-backend-j__u5__mid.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__edg-backend-j__u5__min.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__edg-backend-j__u5__shl.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b-keep-written__planning__wrong__edg-backend-j__u5__sub.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b__p1__probes__a1.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b__p1__probes__c09.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b__p1__probes__dropped_case.cpp.c++20 | exit 2 unsupported_expression@L9 | exit 2 unsupported_expression@L9 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b__p1__probes__f05.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b__p1__probes__open-1616__b03.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L11; side_effect_not_evaluated@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b__p1__probes__open-1616__c09.cpp.c++20 | ACCEPTED  | exit 2 unsupported_expression@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b__p1__probes__open-1616__d14.cpp.c++20 | ACCEPTED  | exit 3 unsupported_expression@L12; internal_inconsistency@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b__p1__probes__open-1616__f05.cpp.c++20 | ACCEPTED  | exit 2 side_effect_not_evaluated@L10 | 0035 fe443d74f1 / 0044 [heuristic] |
| newly-refused | m5b__p1__probes__open-1616__u01.cpp.c++20 | ACCEPTED  | exit 2 unsupported_type@L12; side_effect_not_evaluated@L12 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b__p1__probes__order_max.cpp.c++20 | exit 2 unsupported_expression@L11 | exit 2 unsupported_expression@L11 | 0035 fe443d74f1 / 0044 [heuristic] |
| text | m5b__p1__probes__x9_find.cpp.c++20 | exit 2 unsupported_expression@L7 | exit 2 unsupported_expression@L7 | 0035 fe443d74f1 / 0044 [heuristic] |
| diag | m5b__p1__probes__z21.cpp.c++20 | exit 2 unsupported_expression@L12 | exit 2 175-D@L12 | 0036 9e8bb66e3a [heuristic] |

## Probes: walker listings that differ (51)

- m5b-keep-written__a1__probes-audit-m2__p2.cpp.c++20
- m5b-keep-written__a1__probes-audit-m2__p7.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__gcc38.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__gcc39.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__dyn.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__enumb.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__g1.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__gt.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__hi.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__intneg.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__lo.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__lt.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__sc.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__scuc.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__unspec.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__unspecx.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__k36__wc.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m5__u1.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m5__u2.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m5__u3.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m5__u4.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m5__u5.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m5__u6.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m9__r37.c.c23
- m5b-keep-written__a1__probes-audit-x__m9__r38.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m9__r39.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__m9__r39b.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__mx__defarg.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__mx__lamdef.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__mx__str.cpp.c++20
- m5b-keep-written__a1__probes-audit-x__mx__szdef.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-k__p__a7.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-k__p__z13.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-k__p__z14.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-k__p__z15.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-k__p__z20.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-k__p__z21.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-k__p__z4.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__e03.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__e05.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__e06.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__e07.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__g07.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__g09.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__g10.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__g14.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__g15.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-n__p__i15.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-r6__p__a20.cpp.c++20
- m5b-keep-written__planning__wrong__auditor-r6__p__b16.cpp.c++20
- m5b__p1__probes__z21.cpp.c++20
