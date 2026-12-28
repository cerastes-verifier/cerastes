# Corrections to drafts after their first run (question 160), test-mutator-B2

Program changes (the draft's program was refused by an older rule that has nothing to do with record 0084; each older refusal checked on frozen/base):
- constant_written_forms.{c,cpp} and both twins: `BIG = 4294967295u` is outside int (0018 item 2) -> `2147483647u`; `MINUS = '\xff'` gives `conversion` at the base ("may not fit in char") -> `'\x7f'`, 127; `char t[sizeof s]` / `[sizeof a]` as a bound is refused (`enk_sizeof`) -> `[sizeof a / sizeof a[0]]`, 3; `get` needed a `requires` (overflow); C++: `int()` and `P p = P{}` are "struct temporary" refusals -> `int{}`, `E{}`, `P p {}`, plus `zero_label` (`case int{}:`) and `no_pointer` (`return P{}`). The C++ twin's line: L25 -> L27.
- reject_constant_dropped_compare_bound_wrong.cpp: `return sizeof a / sizeof a[0]` -> `return a[2] + 2` (the sizeof of an array whose bound is refused reported a second time).
- reject_constant_selected_braced_list_wrong.c: rewritten at file scope (the block forms are refused by 0044; at file scope the BASE VERIFIES them, dev3 refuses): reports at the definitions, L13 to L15.
- reject_constant_miss_path_wrong.cpp: the literal operator and the class-valued default argument are refused by themselves (0044 item 2 for the latter, at base too): both taken out.
- reject_constant_generic_enumerator_wrong.c: the bit-field struct (unsupported_declaration) hid every report: h1 taken out.
- reject_constant_member_default_left_out_wrong.cpp: default member initializers are M7: namespace-scope struct, `unsupported_declaration`.
- reject_constant_function_name_length_wrong.cpp and func_name_length_wrong.c: the forms that only the last gate sees moved to a NEW file reject_constant_array_length_computed_wrong.c (3 x unsupported_expression); beside another refusal the gate is silent.
- reject_array_bound_operand_*: `return sizeof b...` -> a constant; lambda `[]{return 1;}()` -> `[] {}` (a call is refused for its side effect first); `std::string()` (a function type) -> `std::string {}`.

Expect lines changed, and why the new line is right:
- file_length: unsupported_expression -> unsupported_type (L27 unsupported_declaration): the report is the gate over an array type in sizeof / from a string, not C1's note. The base accepts L21-26 and L28-30, so the lines still pin Commit 2.
- func_/function_name_length: per form, the older type/declaration gates (same at base).
- template_argument: unsupported_type (templates are M5: C3's template arm has no program today).
- enumerator_dropped: unsupported_declaration (an enumeration in a block, 0018 item 2; at file scope nothing is dropped): does NOT pin C1 (d)/(f).
- explicit_bool: unsupported_declaration (constructor, M7) + unsupported_attribute (0011 item 7): pins no reader.
- reject_array_bound_operand_run_time_bound: unsupported_type added (the same operand outside a bound gives both).

## The rule table of test-mutator-B (-rules.md), what changes
- Pinned by a must-fail that the base verifies and dev3 refuses: C1 (a) (the 62 rows' files, generic_enumerator), (e) (selected_braced_list L13-L15), (g) (miss_path_c), C3 (ii)/(iii) (file_length L21-L26, L28-L30; array_length_computed L9-L11), C6 (generic_keyword).
- NO pinning must-fail, because the program is refused by an older rule first: C1 (c) (member default: M7), C1 (d) and (f) (block enumeration: 0018 item 2), C3 (i) and (iv) (older type gates / func_name_bytes is refused at the base too), C6's `noexcept` arm (every noexcept of a call is side_effect_not_evaluated, and a surviving eok_noexcept is unsupported), C3's template arm (M5), C4 (see report). For viper_mutate / decision 0067 these rest on the fork's tests and Audit E.
- Line shifts: constant_written_forms.cpp +2 after L19.
