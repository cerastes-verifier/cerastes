# test-mutator-x2 report 2: the pins and every file's front end and encoding against frozen/x2 (no Silicon)

2026-12-15 (about 14:40 UTC). Method [R]: each of my 85 files through `frozen/x2/cerastes verify <file> --std=c++20 --cerastes_verify_selftest=silicon_timeout` (at most 2 at a time via `xargs -P 2`; the driver exits 3 with "Silicon did not finish within 0 seconds" when it got as far as Silicon, exit 2 with diagnostics when the reader refuses); outputs under `build/m4.5f3/s6/test-mutator-x2/x2run/<path>.out/.rc`, compared with the expectations by `build/m4.5f3/s6/test-mutator-x2/cmp.py`. No run_tests.py run, no Silicon, no process left.

## Result
After my corrections (below) **67 of 85 files agree with frozen/x2** on this check: every positive and every `error` twin that does not touch the three known-pending shapes reaches Silicon (exit 3, no diagnostic), and the refusal pins named below match. This check says nothing about verdicts (Silicon not run). The 18 that do not agree:
- **15 wait for x3 (named by the orchestrator)**: ghost local/assignment of the class (`seq_class_ghost_loop`, `seq_class_ghost_loop_wrong_element`, `seq_class_lemma`, `seq_class_lemma_precondition`: `cerastes-ghost` "initializer of a kind this version cannot read"); `cerastes_old_value` of a class getter (the pred_seq files: `pred_seq_class_push`, `pred_seq_nodes_get_sum_class`, `pred_seq_stack_reverse_class`, and negative `pred_seq_class_{nodes_get_sum_no_add,peek_empties,push_no_bound,push_swapped,seq_sum_no_guard,stack_reverse_not_reversed,stack_reverse_swapped}`: `cerastes-unsupported_annotation` at the `ensures`/`invariant`/`decreases` line).
- **3 findings for the orchestrator (NOT corrected: the reader's behaviour looks wrong against the design)**, below; plus `seq_class_reject_null_constants.cpp` which cmp.py shows as a mismatch only because the driver prints EDG's numbers (`#415` x3, `#349`): lines 13 to 16 are exactly the pre-registered ones, and the harness validates `<diag>` names against numbers as for every `rejected` front-end test (not a difference) [R].

## Per pin: expected vs x2
| pin | expected | x2 | action |
|---|---|---|---|
| `seq_class_reject_local` | sequence @ L13, L18 | same | none |
| `seq_class_reject_member` | sequence @ L11 | same | none |
| `seq_class_reject_global` | sequence @ L10 | same | none |
| `seq_class_reject_parameter_result` | sequence @ L12, L18 | same | none |
| `seq_class_reject_element_type` (bool, int*, enum) | sequence x3 | same | none |
| `seq_class_reject_specialization` | sequence @ L20 | same | none |
| `seq_class_reject_in_code` | spec_call_in_code @ L12 | same | none |
| `memory/negative/pred_seq_class_reject_old` | unsupported_expression @ L32 | **`cerastes-sequence` @ L32**, "an operator applied to a sequence ... (M8, record 0074 item 2)" | **finding F3**, unchanged |
| `seq_class_reject_pointer_reference` | sequence @ L11, L17 | sequence @ L11 (text: "a class cerastes::seq that is not the header's empty class"); **`unsupported_type` @ L17** ("type `const cerastes::seq<int> &` is not supported", the existing reference rule) | L17 corrected to `unsupported_type`: the file's own pre-registered note already expected "today's reader says unsupported_type"; the reference is refused as every reference is (decisions 0012, 0018, 0043), at the right line; reason in the header |
| `seq_class_reject_member_body` | sequence @ L19 | sequence at the call (`s.size()`, "no member of the class `<cerastes.h>` declares") **and** `unsupported_declaration` at the user's out-of-class body's `{` ("a function body for a template or a specialization ... decision 0012") | added the second line (the user's body is refused, intended and correct); all lines shifted by one (now L13 and L20), reason in the header |
| `seq_class_reject_user_seq` | unsupported_declaration @ L22, L38, L54, L65 | those four and ten more, each user class template refused at its declaration (`a template` @ the `template` line, `a class template` @ the class line, the member template @ `size()`; for the derived struct `a struct with a base class` @ its line) | expect lines extended to the 14 refusals (all correct, decision 0012, all precede the use); file lines shifted by ten, `// <- here` markers added on each; reason in the header. Note the pin now shows the user's template is refused at its declaration, not that the identification skips it [I] |
| `seq_class_reject_const_element` | sequence @ L11, L18 | sequence @ L11 ("a sequence of a qualified element type (cerastes::seq<const T>) (M8, record 0074 item 12)"); **`cerastes-pure_function` @ L18** ("`const_result` cannot be read as a pure function: it does not return bool, an integer, an enumeration or a sequence") | **finding F1**, unchanged |
| `seq_class_reject_sizeof_array` | sequence @ L13 (`sizeof`), L18 (array) | array @ L18 as expected; **`sizeof(cerastes::seq<int>)` at L13 is not refused** (probe `build/m4.5f3/s6/test-mutator-x2/probes/sizeof_only.cpp`: exit 3, reaches Silicon) | **finding F2**, unchanged |
| `seq_class_reject_null_constants` (front end) | #415 x3 @ L13-15, #349 @ L16 | same | none |

## Findings (not corrected)
- **F1 `seq<const int>` as a result.** The parameter is refused `sequence` (right text), the result of `const_result` is refused `pure_function` with the text "does not return bool, an integer, an enumeration or a sequence", which is misleading for a class that is a sequence of a qualified element (design: tag `sequence`, record 0074 item 12 (c)). The result check fires before the class is classified. Expect to stay `sequence @ L18` until the reader orders the checks the other way.
- **F2 `sizeof` of the class is accepted.** `return (int)sizeof(cerastes::seq<int>);` in an ordinary function encodes and reaches Silicon. The design's refusal list ("sizeof, decltype in code") has it refused; the value is EDG's folded constant, so it is a true number (the size of the header's empty class), not an unsound read [I]; but it is a use of the class's value layout that the record says is refused. Expect stays `sequence @ L13`; the pin fails until the reader refuses it, or the orchestrator retires that half of the pin (a change of an expectation I leave to you).
- **F3 `cerastes::old(node_values(n))`.** Refused `sequence` "an operator applied to a sequence" rather than the design's `unsupported_expression` (decision 0069 item 10's text for `old` of a non-getter). The refusal is at the right line, only the tag and a misleading text differ. Expect stays `unsupported_expression @ L32`.
- Minor: the pointer pin's text at L11 says "a class cerastes::seq that is not the header's empty class" (it is the header's class; the use is a pointer).

## One test-structure fix (not an expectation)
`negative/seq_class_size_argument_unbounded.cpp` had only `pure` functions with no body-carrying caller: the driver says "nothing to verify (no function with a body ...)" (exit 2). I appended `void use_as_argument(void) { CERASTES_CHECK(as_argument(cerastes::seq<int>(7)) == 1); }` after line 18 (as the sibling `seq_class_size_return_unbounded.cpp` has); the expectation `conversion @ L17` and the line numbers are unchanged. It now reaches Silicon.

## Also seen [R]
The five files that use the mixed `c_seq()` macro route (`seq_class_c_seq_macros` and its four twins) and `seq_class_mixed_spelling` and its twin all reach Silicon on x2: the reader does not refuse the mixed form (the finding I registered as a risk did not occur). The subseq(i) files, the five rewritten class-only reverse files' non-old parts, and every other non-ghost, non-old file also reach Silicon.

## Next
Wait for the orchestrator's message naming x3; then `--check-headers` and the full run of the 85 files at -j 5, and report 3. Native, tc, front-end (frozen/base) checks of the edited files are clean again (`native_real.sh`, `tc.py`, `chk_lines.py`).
