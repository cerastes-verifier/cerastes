# edg-backend-e, report 2: the pin c8a18a5c47 against the tip 9a224d16f2 on cerastes 6be6ba957d

Marks: [R] run or read in this session; [I] inferred. Lists under /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/edg-backend-e/lists/; outputs under /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/edg-backend-e/out/.

## Outcome
- No must-fail test would verify at the tip. No verified or error test is refused but the three fnptr_typedef_repeated* (c23 and c++20). No rejection of a test vanishes but the approved reject_pragma_gcc_diagnostic.c. No .vpr differs. [R]
- **One difference beyond §1's table (a question for the owner):** tests/annotations/negative/forall_function_template_decltype.cpp (L10) and doc/modules/ROOT/examples/annotations/errors/forall_decltype_parameter.cpp (L9) lose BOTH expected lines: cerastes-annotation_substitution_error becomes bad_attribute_template_substitution AND the second expected line, cerastes-unsupported_annotation_expression on the same line, is gone (EDG's error ends the run before the encoder). §1 says "the other lines stay": there is no other line left. Both stay rejected at that line. [R: rej-out, extra, run_tests failures] The two _plain_param, _unused files match §1 exactly. I would ask: remove the second line in both (the refusal stays, at EDG). The page doc/modules/ROOT/pages/annotations.adoc L2586-2589 names both errors and must change with it.
- The other 15 of the 17 files come out exactly as §1 says.

## Totals [R]
| What | pin | tip against pin |
|---|---|---|
| regen_vpr.py / vprdiff.py --strict-new | 17226 files, 0 missing | 17220 written, all identical, 6 missing (fnptr) |
| rejections.py, 6402 runs | 8954 lines | 8950; 15 runs differ from their header, all approved flips but the one above |
| rejtexts.py, 6402 runs | | 71 differ: 54 diagnostic numbers only, 17 otherwise |
| other rejected and front-end runs, 189 | | 4 differ (decltype doc example, p3d, two number-only) |
| walker listing, 12982 files | | 20 differ (all listed below) |
| walker oracle | 136 goldens, 1924 facts, 0 failed | 0 failed |
| two readings, 24016 runs | 0: 23910, 2: 82, 3: 24 | identical |
| run_tests.py, 626 files that say golden or frontend-* | not run | 1472 passed (1444 + 28 Silicon), 8 failed (below), 3 skipped (macOS), native-ok clang/GCC 381 each |
| probes, 2384 programs (1 time limit at both) | 58 accepted | 63 accepted; 56 differ beyond numbers |
| --dump_configuration | | build date, tree path, two "not defined" lines |

The 8 run_tests failures: the four decltype (three tests, one doc example), generic_lambda_pack_in_template_contract, lemma_reject_call_in_code_before_lemma, lemma_reject_call_later_lemma, p3d_diag_pragmas. Silicon on the one newly accepted test (no .vpr differs): reject_pragma_gcc_diagnostic.c verified at the tip, c23 and c++20 [R: edg-backend-e/silicon/]; rejected at the pin. tests/long is in the regeneration (94 .vpr each) and has no rejected test.

## Every test and page difference (causes are the il-analyst's; named only where the rehearsal named them)
| File | mode | pin | tip | expect: changes? |
|---|---|---|---|---|
| annotations/negative/forall_function_template_decltype.cpp | c++20 | annotation_substitution_error @ L10 col 143 + unsupported_annotation_expression @ L10 | #1867 bad_attribute_template_substitution @ L10 col 82 alone | yes: **beyond §1** (second line gone) |
| doc .../errors/forall_decltype_parameter.cpp | c++20 | both cerastes errors @ L9 col 82 | #1867 @ L9 col 21 alone | yes: **beyond §1** |
| annotations/negative/forall_function_template_decltype_plain_param.cpp, _unused.cpp | c++20 | cerastes-annotation_substitution_error @ L9 | #1867 bad_attribute_template_substitution @ L9 | yes, §1 |
| annotations/negative/generic_lambda_pack_in_template_contract.cpp | c++20 | 4 errors, L12 | 3: expansion_contains_no_packs gone | yes, §1 |
| annotations/negative/lemma_reject_unanchored_hand_assert_{deprecated,extension}.c (c23, c++20), _extern_c.cpp | | cerastes-ghost @ L14, L14, L10 | #3656 spec_only_not_alone, same line (column moves) | yes, §1 (5 runs) |
| annotations/negative/lemma_reject_call_in_code_before_lemma.c (L16), lemma_reject_call_later_lemma.c (L18) | c23 | cerastes-ghost | #3640 spec_only_redeclares, same line; warnings #223-D (L13, L15) and #159-D (L16, L18) unchanged | yes, §1 |
| memory/negative/reject_qualified_pointer_init.c (L13), _arg.c (L18) | c23 | cerastes-unsupported_expression | #144-D bad_initializer_type, #167-D incompatible_param, same lines | yes, §1 |
| scalar/negative/reject_pragma_gcc_diagnostic.c | both | #1675 @ L8, L13 | accepted, verified | yes, §1 |
| il/m3/p3d_diag_pragmas.cpp | c++20 | six warnings | the warning at L17 gone | yes, §1 |
| memory/fnptr_typedef_repeated.c | both | verified | #3607 @ L12 | yes, §1 (a must-verify lost) |
| memory/negative/fnptr_typedef_repeated_plain_first.c, _requires.c | both | error check @ L18, error precondition @ L25 | #3607 @ L12 | yes, §1 |
| memory/negative/reject_const_laundering_{arg,init}.cpp | c++20 | #167-D, #144-D (walker: exit 0, warnings) | #167, #144 (EDG's own error; walker exit 2) | no (rejection record identical) |
| annotations/negative/template_predicate_returns_int.cpp | c++20 | | listing gains eok_bool_cast in each instance's contract | no |
| 54 rej-out + 2 extra runs | | diagnostic numbers 3617-3629 | +22 (3639-3651); pp_value_wraps #3634 to #3657 (+23) | no; page numbers in annotations.adoc do (rehearsal row) [I] |

## Probes: outcome changes (classes: lists/pin-tip-probe-classes.txt)
- Rejected at the pin, accepted at the tip (9 programs): GCC ivdep before a loop (remade/ivdep/{between,direct}.{c,cpp}: the known "Owed" 1, unsound without the refusal by name); __remove_pointer as statement, first parameter, functional cast, under sizeof (remade/tt: 4, known); GCC diagnostic (lane-probes p13). s1 p01 also shows GCC unroll and GCC novector silent at the tip (#1675 at the pin), so the closed list is what refuses them.
- Accepted at the pin, refused at the tip (4): p744 td_ptr.{c,cpp}, fork-asks fp1.c, fp2.c: #3607, question 744's rule.
- Refused at both with another diagnostic, groups: GCC loop pragmas now silent, another refusal follows (p01 to p03c: missing_decreases, unrecognized edg::r_* test attributes, #20); qualifier conversions now EDG's own #513/#144/#167/#120 (needs/n1_*, p07*); ghost in a constant context EDG's #28 (m1-item2/*, ce/if_constexpr); __remove_extent now unsupported_declaration VLA (tt/extent_*, d3, d3b); spec-only names now #3650/#3640/#3649 instead of cerastes-ghost or #308 (s3/k01/*, 7 programs); thread-local templates, array size [2] to [1] in unsupported_type (fd/c2) and warnings only (fd/b4, b5, p08, p10, p17); 744 alias (s1b) now #3607 instead of "a template is not supported"; s1b/audit-1010/g1 one more error; #2656 internal errors (b14, b15, b19, i1) the same at both but for EDG's source lines.
- The one time limit (audit-pa/internal_CC_2719.c, 400 s) is the same at both.

## Event log (CERASTES_EVLOG; the rows of report 3, /home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/p1/edg-backend-e/out/evlog-rowPcA/<step>/ev-XXXXXX, one file per run that reaches the back end, i.e. EDG reported no error)
Tab-separated lines:
- `F <primary source as given on the command line> <verify|walk>`
- `A <family> <namespace> <name> <kind> <file> <line> <seq> <column> <orig_seq> <orig_column> <system 0/1> <class>`: one per IL attribute entry. family is an_attribute_family (il_def.h:2849: 0 internal, 1 std, 2 gnu, 3 declspec, 4 alignas, 5 has_attribute); kind is an_attribute_kind's number (il_def.h ~2900). class: own | library | system | walk | none.
- `E <kind> <family or -1> <namespace> <name> <file> <line> <seq> <column> <orig_seq> <orig_column> <system> <class> <has_entry 0/1> <from_header 0/1> <chain> <defs>`: one per event. kind: 0 counter_expansion, 1 pragma_operator, 2 microsoft_pragma_operator, 3 unregistered_attribute. has_entry: an IL entry of the same name (with __x__ folded to x) at the same seq, column, orig_seq, orig_column. from_header: a macro of include/cerastes.h is in the chain. chain: "outer > inner" or "-"; defs: "name=definition file|..." or "-" (command line and built-ins: "-").
- The primary file name does not say the mode; .c runs are c23 or c11 as the test says [I].

## Not run
- Silicon on any test but reject_pragma_gcc_diagnostic.c and the 28 golden/frontend runs that reach it; no full check, no lint, no fork suite. run_tests.py at the pin.
