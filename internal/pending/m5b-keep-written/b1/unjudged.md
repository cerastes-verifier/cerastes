# TAKEN and not JUDGED (throwaway build, frozen/unj; edg-backend-C2)

**How.** TAKEN: every constant with an expression behind it whose value a reader asked for (`meets_c1` from outside C1, `integer_text`, `constant_text`, a list judged by `judge_list`), by source line.
JUDGED: every node given to `expr`, `expr_node`, `place_address`, `value_as`, `struct_value`, `check_condition`, `bound_form`, `reject_computed_sizeof_operand`, `null_expression`, `address_as_written`, and `fn_source`'s and `is_array_decay_constant`'s matched expressions.
Printed at the end of a run where the constant's root expression is not in JUDGED. The gate (C3) is not a reader.

**Runs.** All 17,909 verify runs of the tree, no prover (`dev-run/unjudged-regen.log`, 189 lines; `.vpr`/`.map` equal to `step0/base`, 0 differences).
The 62 wrong programs, `orch/f0`, S15's p2018 (`dev-run/unjudged-wrong.log`, 40 lines): every run with a line there ends refused, so none of them is a case.

**The pairs of the accepted runs (four classes, none open).**
| reader | expression root | lines | verdict |
|---|---|---|---|
| `judge_list` over an aggregate | variable (`t = u`), temporary / initializer (`S{1,2}`, `S()`) | 48 | harmless: C1 (e), the expression is read by `ReadThroughExpression` (the written list is judged, its leaves too since `judged_leaves`, and compared; or all zero). Programs: tests/memory/const_obj_local_copy.c 24, struct_value_cpp.cpp 27 |
| `switch_statement`, `case` value (3 lines) | compiler-generated `eok_cast` | 28 each | harmless: the cast's operand is encoded (`enum_case_value`), the prologue proves it equal to the label's value. Program: tests/scalar/enum_case_cast.c 13 |
| `constant_int128` (classification of operands) | compiler-generated `eok_cast` | 11 | harmless: it only chooses a diagnostic; the operand is encoded by the comparison itself. Program: tests/scalar/enum_order.c 12 |
| `static_assertion_condition` | several | 15 | harmless: record 0020 item 5's exception (the condition calls a library function or is skipped, 0024 item 3); nothing is assumed from it. Program: tests/scalar/static_assert_skipped.cpp 9 |

**What the comparison did not and cannot see:** a leaf of a written list whose folded twin is read (no expression on the twin): closed by `judged_leaves`, not by this comparison.
It saw, and these are closed: the computed null (question 2018), the picked address as an initial value (2020), the member read (2021).

**Kept:** the instrumentation patch as `dev-run/unjudged-instr.py` (applies to the source of frozen/unj's time, not to the final text: its anchors moved). **Not rerun** on the final build (frozen/dev16), nor over Audit E's programs.
Counsel (report `counsel-edg-backend-C2-1.md`): keep it out of the product; "given to `expr`" does not show that the value taken is the value encoded, and it does not see a definition behind a judged use.
