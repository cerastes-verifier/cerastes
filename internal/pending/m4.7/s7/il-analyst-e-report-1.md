# il-analyst-e report 1, M4.7 session 7: the fixes of Audit S2 (questions 834, 835; called-only; `p - buf`)

**Outcome.** Both fixes are built as two patches. In the survey against `$S/base`, 834+835 alone changes nothing, and with S2 the only change to an existing test is `tests/memory/static_local_ext_live_no_output.c` (`verified` -> `rejected cerastes-unsupported_declaration`, c23 and c++20), as expected. Two points differ from the briefing and one older hole is wider than the record says; see 'Decisions for you'. The patches are not audited.

## Decisions for you
1. **Where the 834 walk runs** (section 1): at the end of `Encoder::run`, only when nothing else was refused, not in `spec_routine_clean`. There it changed 13 rejection lines of existing tests.
2. **The older global hole was wider** than "constants and initializers" (references, bindings, range-for, lambdas, VLA dimensions, `asm`): I refuse all of them, and `asm`, lambdas and VLA dimensions are not in record 0076 item 8's sentence. A sentence is proposed below.
3. **The flip** `static_local_ext_live_no_output.c` is the only one; it is not in the patch.
4. **Unrelated, for the record:** an unread `pure` function or predicate that uses `assert`, `errno`, `__builtin_unreachable` or `__builtin_trap` is now refused (a read body refuses them too). No test or doc example has one.

## Patches (in `$S` = `.claude/worktrees/m4.7/build/m4.7/s7`), made against `5b4471598e`; they apply cleanly to HEAD `5e91b32caa`
| Patch | Content |
|---|---|
| `$S/part-834.patch` (360 lines, `src/backend/encode.cpp`) | 834 and 835, without S2. Also adds `definition_runs`, which S2 then uses |
| `$S/part-s2.patch` | S2 on top of part-834, with its two fixes (called-only, `p - buf`) and 2 new self-test cases |

- [R] `part-834` then `part-s2` apply in that order to a `git archive` of HEAD `5e91b32caa` (questions 832 and 833 committed). `$S/il-analyst-e/fs2/` is that tree, and `fs2/build/` holds the final binaries: built there, self-test 5225 lowering and 1618 rejection cases, 0 problems; the drafts and the auditor's probes as below.
- [R] On the B2 snapshot (`refs/tmp/m4.7-s7-b2`) everything applies but `src/viper/selftest.cpp`: add `#include "selftest_cases97.inc"` after the last case include and `define_static_leaks();` after the last `define_*();` call (as I did on B1).
- [R] `format.sh --check` conforms in both trees.

## 1. Question 834: what a specification function's body mentions (`encode.cpp`)
**Where it runs: at the END of `Encoder::run`, only when nothing else was refused** (`reject_mentions_in_spec_bodies`), not in `spec_routine_clean` as the briefing and the record's plan of place had it. Reason [R]: in `spec_routine_clean` it refused the body before its reader ran, and 13 rejection lines of existing tests changed (`sequence` -> `call_in_annotation` in `seq_class_reject_*.cpp`, `predicate` -> `call_in_annotation` in `fnptr_pred_reject_clause*.c`, `fnptr_forall_reject_designator.c`). The program's verdict is the same either way: a diagnostic is refused or it is not (all 102 diagnostics are `error` severity [R: `diagnostics.def`]). The older global scan in `spec_routine_clean` is unchanged, byte for byte.

**The rule as built.** For every `pure` function and predicate with a body in a verified file (`spec_bodies_`, filled in the run loop's `is_spec_routine` branch): a mention of a routine that is neither `is_spec_routine` nor a lemma is `call_in_annotation` (the read body's tag and text, with "(the body of a pure or predicate function, read or not, names no other function: another file can call it; record 0076 item 8)"). A mutable global or read-only block mentioned by any route is `unsupported_expression` (the older texts). Two walks: `traverse_statement` with constants and dynamic inits (`process_non_dynamic_constants`), plus the function scope's `vla_dimensions`; and `walk_routine_scope_il` over every entry of the body's memory region.

**Forms that are not in the record, refused (your decision whether the record names them):** a lambda (`unsupported_expression`; a read body refuses it too), an `asm` statement (`unsupported_statement`), a VLA dimension, a `cleanup` function, `new`/`delete`, a mention in a folded operand (`sizeof(count())`).

**More than the record said: the older global scan was blind in more ways than initializers** [R: base `frozen/base` accepted each, `il-analyst-e/base834c.txt`, `base834e.txt`]: `int &r = gx;`, `auto &[x, y] = gs;`, range-for over a global array, `(long)&gx`, a compound literal, `&gx` in a default argument of a spec function, `__builtin_memcpy(&gx, ..)`, a write in a lambda, `sizeof(int[++gx])`, an `asm` that names it. All are refused now. One confirmed wrong program on the base, clang and gcc -O0/-O2 all exit 1 against `verified`: `il-analyst-e/nat/g1` (`static int gx; pure peek() { int *p = &gx; *p = 5; }`, called by another file's `tick`; `CHECK(gx == 3)` verified).

**vlibc and builtins** [R: `il-analyst-e/pb.txt`, `new834.txt`]:
- Refused (every routine that is no specification function, as a read body refuses it): vlibc functions (`strlen`, `abs`, `abort`, `qsort`, `atexit`), system functions (`printf`), builtin routines (`__builtin_abs`, `_popcount`, `_clz`, `_bswap32`, `_memcpy`, `_add_overflow`(`_p`), `_object_size`, `_LINE`, `_constant_p`, `_unreachable`, `_trap`), `operator new`/`delete`, and what a macro calls (`assert` -> `__assert_single_arg`, `errno` -> `__errno_location`).
- Accepted: the routines of `<cerastes.h>`, `pure` functions, predicates, lemmas, and builtin OPERATIONS that call nothing (`__builtin_offsetof`, `__builtin_types_compatible_p`, `__builtin_choose_expr`, `_Generic`, `INT_MAX`, `stdin`, `sizeof (__builtin_va_list)`).
- Not covered: the operand of `typeof`/`decltype` written as a TYPE is walked only where the front end records it as an expression; it emits no code. A default argument of the spec function itself and its `noexcept` operand are not part of its body (accepted: `c_defarg`, `c_noexcept`).

**Is there another body that is compiled and not encoded?** I found none [R: the `continue`s of the run loop, probes `il-analyst-e/p/m_*`, `c_*`]:
| `continue` | What makes it safe |
|---|---|
| reserved library routine; reserved name; declared through a contract type | refused with a report |
| vlibc `void *` heap/byte shape | a library file (trusted) or a definition read by `recognize_byte_shape` |
| library declaration without contract; `body == nullptr && !declared_here` | no body in a verified file (`verified_body` is null for a system file's body: trusted platform) |
| lambda body (`covered`) | refused where the lambda is written: in an ordinary body by the reader, in a spec body now by this walk; at file scope by the global's refusal; in a default argument emitted only at a call, which is read |
| compiler-generated | refused (not `covered`) |
| template / specialization | refused at the template (`c_template*`, even unused); a specialization of a system template is not `covered` and is refused |
| member function | refused at the class (`m_static_member`, `m_out_of_line`, `m_union`, `m_friend`) |
| specification function | the walk above |
| weak, `constexpr`/`consteval`, bodiless internal or inline, refused signature, bodiless lemma | refused |

## 2. Question 835
`definition_runs(r)` false and a body and not a lemma (specification functions take the earlier branch): `unsupported_declaration` at the declaration, "a C `inline` function with external linkage (... write `static inline` ...)". The body is still verified. `check.cpp` does not refuse (as you said); `definition_runs` stays in `keeper`'s callers `call()` and `keeps_result`. [R] `i1` to `i4`, `a2`, `w4` to `w7`, `k31`, `orch/p5/p5.c` refused (`p5_control.c` as before); `static inline`, `CERASTES_PURE`, C++ `inline` accepted.

## 3 and 4. S2's two fixes
- **Called-only**, case (2) only: `vir::called_functions(p)` (`calls_in_stmt` over every body, the dispatchers included), used by `refuse_handed_out_static` and `check.cpp`; `static_leak_refused_on` takes `bool called`. Case (1), 824's test and (A) to (C) unchanged. **Every way into a method without a body is a `Call` node** [R: code]: a direct call is a `Call`; a call through a pointer is a `Call` of the dispatcher, whose body `write_dispatcher` builds from a `Call` of each implementer and of `k.ext`; global initializers are call-free; `pure` bodies and contracts hold `Apply`, not calls of methods.
- **`p - buf`:** `Expr::Kind::PtrDiff` uses both operands in place.
- Self-test (`selftest_cases97.inc`): new `static_leak_ok_ptr_diff`, `static_leak_ok_uncalled` (+ a helper `leak_make`); `static_leak_rej_output` and `_result_block` now CALL the declared function (uncalled, they would be accepted: the rule's intent). No expected result of an existing landed case changed. [R] 5207 lowering, 1608 rejection cases, 0 problems; the 7 `static_leak_ok_*` pass under Silicon; `lint_viper` 7 files clean.
- No self-test case for 1 and 2: both are decided in the encoder; the VIR cannot show them.

## Survey
[R] `$S/il-analyst-e/survey.sh`, `compare.py`, against `$S/base` (generated at `6064d2edf2`); outputs `il-analyst-e/survey834/`, `surveyS2/`, `compareS2.txt`.

| What | 834+835 alone (`h834`, HEAD `61e4ea2629`) | 834+835+S2 (`5b4471598e`, B1 in it) |
|---|---|---|
| Viper of tests and doc examples (31068 / 31064 files in both) | 0 changed, 0 gone, 0 new | 0 changed; gone: only the 4 files of `static_local_ext_live_no_output.c`; new: only B1's tests |
| long tier (152 files) | 0 changed | 0 changed |
| VIR self-test files (10400) | 0 changed | 0 changed; 50 new (B1's and the 7 `static_leak_ok_*`) |
| `rejections.txt` (8280 lines) | 0 changed | 0 changed in any test that HEAD did not add or rename |
| rejection texts (5880), other rejected tests' texts (114) | 0 differ | 0 differ (6 gone and 34 new are B1's renames and new tests) |

- The only verified/error test that no longer regenerates with S2 is the flip (`surveyS2/regen.log`: 2 missing, its two modes).
- Not rerun on `5e91b32caa`: the survey. Its 12 new or changed tests have no `inline` and no specification function; the 834 walk runs only when nothing else was refused, so it cannot change a refused test.
- The `string_src_inline_strlen.c` and `lemma_reject_inline.c` rejections are unchanged: the two C `inline` definitions the advisor found are the only ones, and neither line moves.

## Auditor's probes [R: `il-analyst-e/audit-final2.txt`, no Silicon]
Every blocking and older one refused (`q*`, `s01` to `s10`, `i1` to `i4`, `a2`, `q5`); `o11`, `x2`, `x3`, `o14` accepted. Still accepted as stated open: `c1_callback`, `c2_main_again`, `w10` (C++ one-definition rule). The predecessor's 192 probes: the same class each.

## Test drafts for the test-mutator: `$S/il-analyst-e/tests/` (19 files, written by `il-analyst-e/gentests.py`; twins not written)
- Rejected (each reports exactly one error and no warning, in every mode it names): `spec_body_pure_call` (q8), `_pure_converts` (q14), `_escaped_by_pure` (q5), `_function_initializer` (c1), `_global_address`, `_global_vla`, `_global_lambda.cpp`, `_asm`, `_cleanup`; `c_inline_giver` (i1), `c_inline_tick_owning` (i3), `c_inline_tick` (a2), `c_inline_callback` (p5).
- Verified ([R] under Silicon, c23 and c++20): `spec_body_calls_spec`, `c_inline_static_beside_static_local`, `static_local_leak_uncalled_decl` (o11), `_uncalled_param` (x2), `_uncalled_block` (x3), `_ptr_diff` (o14).

## Not built (M8)
- `int *p = c ? &a : &b;` used in place still lets the address out (auditor's should-fix 2).
- `extern inline` (or a plain external definition written with `inline`) is refused although this file's definition is the external one.
- A spec body with an ordinary call that is never compiled into anything (`sizeof (count())`, dead code) is refused: more than needed.

## Sentences for the record, if you want them (item 8, after "the scan for global variables looks at the same places")
"A lambda, an `asm` statement and a VLA's dimension are looked at too (a lambda and an `asm` are refused whole); the walk runs after everything else and reports only where nothing else was refused, so a body that is read keeps its reader's words."

## Runs
12 jobs without Silicon (surveys, probes), at most 3 verifier runs, probes and Silicon through `memrun` (the surveys use the regeneration hook, which starts no Silicon). No run was killed for memory. One survey of mine stopped by me (TaskStop) to change the code; no process left. Side trees of mine (git worktrees, to remove after landing): `$S/il-analyst-e/{h834,head,fs2}`.
