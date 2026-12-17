# test-mutator-v2, report 1 (phase 1; 2026-12-17). No Silicon run; hook probes only

**Outcome.** The four byte_range pins (Audit M2 S1) are written and probed; the gap table against Audit V2 section 11 and S4 is below, with two findings for the orchestrator: (1) on `frozen/s3end` three of my four pins fail today for a reason other than "the form is read": two are refused earlier under another category, which may leave a second expect line to settle after v2c's fix; (2) the four older `sizeof`/`alignof` pins and both soundness-gate macro tests already pass on today's binary (their "fails today by design" headers are stale). `run_tests.py --check-headers`: 9960 of 9960 ok. `VlibcSourceFixtureTests` 9/9. No process of mine is running. [R: commands below]

## 1. The four pins (all `tests/vlibc/negative/`, option `vlibc_source_fixture`, `// twin: tests/vlibc/string_src.c`, memset-shaped, invariant names no pointer)
Probe: `build/cerastes verify <file> --std=c23 --cerastes_verify_selftest=vlibc_source_fixture --cerastes_verify_selftest=silicon_timeout` on `frozen/s3end` (`cmp` equal to `build/cerastes`); log `build/m4.6/s4/test-mutator-v2/probe1.log`.

| file | the line (the pre-registered L) | form | pre-registered expect | on s3end today [R] |
|---|---|---|---|---|
| string_src_memset_sizeof_function_type.c | L14 `size_t z = sizeof(int (*)(typeof(__s)));` | function type naming the parameter | rejected cerastes-byte_range @ L14 | rc 3 (encoded, Silicon reached): fails by design, as pre-registered |
| string_src_memset_sizeof_array_bound.c | L14 `size_t z = sizeof(char[sizeof(__s)]);` | array bound | rejected byte_range @ L14 | rc 2 but `cerastes-unsupported_expression` (`enk_sizeof`) at L14: refused earlier, wrong category |
| string_src_memset_local_array_bound.c | L15 `char b[sizeof(__s)];` | local declaration, bound | rejected byte_range @ L15 + frontend-warning declared_but_not_referenced @ L15 | rc 2: warning #177-D L15 (as listed) and `unsupported_expression` at L15 (wrong category) |
| string_src_memset_typeof_local.c | L15 `typeof(__s) q;` (q never read) | typeof of the parameter | rejected byte_range @ L15 + the same warning | rc 2: warning #177-D L15 and `unsupported_type` at L15 ("void *" local) |

The last two sit on L15, not L14, because the unused local also draws EDG's #177-D warning, which the harness requires listed (`frontend-warning`), and that expect line shifts the body by one. Each header says PRE-REGISTERED, fails today, and says that a second error at the same line or another category first on `frozen/v2c` is corrected under question 160 with the reason in the header.
**Decision for the orchestrator (for the builder too):** today's refusals of the array-bound and `typeof` forms are `unsupported_expression` / `unsupported_type`, so the fix "byte_param_in_type default: return true" may not change what these three print (the earlier refusal can win, or both errors print). Say which you want: (a) keep `byte_range` and let the builder make the byte-parameter search run first (the briefing's instruction); (b) accept the earlier refusal and I change the expect lines to today's category at the first v2c run (question 160). I will do (a) as written and list the outcome in report 2 unless told otherwise. [I: what v2c prints is not known]

## 2. Every V2 file against today's binary (hook, no Silicon) [R: probe1.log]
- Every other `rejected` file of V2 (all but the three above) (path rule, definition rules, byte-parameter refusals, the four older S1 pins, `string_src_recursive_no_measure`, `string_src_user_tree_included` and the macro tests) print exactly the expected tags and lines. That includes the **soundness gate**: `string_src_macro_glue_inject_wrong_memcmp_helpers_true.c` (rejected program_macro_in_system_file @ L10 and L13) and `..._glue_inject_right_strlen.c` (@ L10) are refused today, as are `string_src_macro_return_twin.c`, `string_macro_while_src.c` and `string_src_macro_user_expands_definition.c` (annotation_reserved_library @ L11).
- The 13 `error` files (the seven seeded faults, the five `forms_*`, `must_init_read_before_store`) all reach Silicon (rc 3 under the hook): no Silicon verdict is known; their lines come from the first run.
- Stale headers (not edited; comment text only): the four older pins `string_src_memset_{sizeof_parameter,sizeof_dereference,sizeof_conversion,alignof_typeof}.c` still say "PRE-REGISTERED, fails today by design"; on s3end they pass (rc 2, byte_range @ L14, as `internal/pending/m4.6/s3/reports/edg-backend-m3-report-1.md:36` says). The two macro tests' pre-registered notes are stale the same way (tag now exists). Say if you want those header sentences updated (an edit of a header comment, not of an `expect:` line).

## 3. Gap table: Audit V2 section 11 (S4) and the M2 S1 item
| gap named | covered by | status |
|---|---|---|
| must-verify of `return __dest;` | `string_src_forms_return_parameter.c` (accepted form + one seeded fault) | covered |
| C implicit conversion `void *` to `char *`/`const char *` | `string_src_forms_implicit_conversion.c`; also real `src/string.c` via `string_src.c` | covered |
| `const` added at the conversion (non-const `void *` to `const char *`) | none: no body of `src/string.c` has it, and a one-fault twin with a non-const parameter that is only read does not exist in the six shapes | **gap, not pinned** (test-mutator-8 reached the same); cheap only as a macro-include unit (the audit's probe form), which the record does not name: orchestrator to say |
| a conversion inside a loop (one node, run many times) | none (8's table did not mention it) | **gap**: a twin needs the invariant to name a converted local, which would be a second conversion; a conversion-in-loop body has no pointer local to put in `cerastes_forall`, so its faults come as two errors. Not written; orchestrator to say |
| the conversion as a call argument | none | **gap**; same reason as 8: needs a byte-contract callee and a single fault; a include-unit form only |
| two `return`s | `string_src_forms_two_returns.c` | covered |
| identical repeat of the contract | `string_src_forms_repeat_contract.c` | covered |
| a call of one defined `vlibc_` function from another | `string_src_forms_call_defined.c` (least sure: Silicon time ~51 s in the audit) | covered, not run |
| `must_init`: read before first store | `string_src_must_init_read_before_store.c` | covered, not run |
| `must_init`: return without the last store | none (two errors at one line in the audit's Silicon) | gap, redundant for the one-error rule: the read case pins the marker's binding; say so in the table of rows |
| a definition that calls itself with no measure | `string_src_recursive_no_measure.c` | covered (hook: missing_decreases @ L11) |
| copy of the file in a user tree named `src/string.c`; a user header named `string.c` | `user_tree/src/string.c`, `string_src_user_tree_included.c` | covered |
| a user-file macro that expands to the definition | `string_src_macro_user_expands_definition.c` | covered |
| the option on a file outside the directory | `VlibcSourceFixtureTests` (9/9 now) | covered |
| `sizeof` of a byte parameter | 4 older pins + my function-type and array-bound pins | covered once v2c lands (see section 1) |
| definition put in a vlibc source by a program macro (S2); helper rewritten by a program macro (B1) | `string_src_macro_glue_inject_right_strlen.c`, `..._wrong_memcmp_helpers_true.c`, `string_src_macro_return_twin.c`, `string_macro_while_src.c` | covered, refused today |
| M2 S1: `sizeof(int (*)(typeof(__s)))`, `sizeof(char[sizeof(__s)])`, `char b[sizeof(__s)];`, `typeof(__s) q;` | my four pins | written; see decision in section 1 |
| N4 (a function-like macro over the header's declarator ends `internal_inconsistency`, exit 3) | none | not expressible: an internal error is no category; V1's code; list for the handoff |
| S3 (system-file relaxations at a definition site / `<../` user include) | `scripts/check_vlibc_headers.sh` covers vlibc's real text only | no test of mine; S2's refusal removes the first position; the second position is `main`'s, not V2's |
| `volatile` in the conversion; the success line's option note | not pinnable (part-v2-tests.md, "Redundant or not pinned") | unchanged |

Mutation-survivor note (0067): the new pins give the four new `byte_param_in_type` kinds (function type, array bound, declaration bound, typeof declaration) a twin each; whether Silicon's check has a survivor there is phase 2's lane.

## 4. Files
New: the four tests above; generator and probes `build/m4.6/s4/test-mutator-v2/{gen.py,probe.py,probe1.log}`; state `build/m4.6/s4/test-mutator-v2-state.md`. No existing test, `expect:` line, script or golden changed.
