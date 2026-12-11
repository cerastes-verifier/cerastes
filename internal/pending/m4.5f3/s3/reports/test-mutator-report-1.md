# test-mutator report 1 (M4.5f3 session 3: Task 1 done, Task 2 drafted), 2026-12-11 13:49 UTC

**Outcome.** Task 1: the 7 Part E files (6 pins and ghost_e_macro_define.c) are in `tests/annotations/negative/ghost_e_*.c` (check-headers 6 of 6 ok; not run). Task 2: **74 drafts** (13 verify, 26 error twins, 35 pins) under `build/m4.5f3/s3/test-mutator/g/tests/`, nothing in `tests/` yet. Nothing was run on a verifier (only compiler invocations: gcc-16 and clang-21 for the native check, and `run_tests.py --check-headers` on the 6 pins). No process left running. No harness, `src/` or existing test touched.

## 1. Things the orchestrator must know (read first)

1. **The sweep reports every spec-only thing, not only the first.** [R] `src/backend/annotation_checks.cpp` (the edg-backend's uncommitted work, `refuse_ghost_code`): every spec-only routine, every spec-only variable and every marked expression statement is reported, each at its own position. The briefing's "refusal at the first" is not what the code does, so I pre-registered `ghost_e_assign.c` (declaration L13 and assignment L14) and `ghost_e_lemma_call.c` (lemma L11 and call L15) with TWO lines each, and said so in their headers. If the edg-backend changes the sweep, those two files change by count (a hand correction with the reason in the header, question 160).
2. **A raw-attribute verify test cannot be native-ok.** [R] gcc-16 and clang-21 both reject `[[cerastes::ghost(...)]]` under `-Wall -Wextra -Werror` (unknown scoped attribute; also the harness's own canary and tests/README.md "Ordinary compilers"); I compiled `ghost_e_local_raw.c` and `ghost_e_global.c` to confirm (FAIL, both modes, both compilers), and the macro forms (OK). The policy (`policy_problem`, scripts/run_tests.py:777) requires native-ok of every positive that includes <cerastes.h> or sits in tests/annotations, tests/memory. So "the raw attribute and the macro side by side" as a **verified** test has no home there. I drafted it as `tests/ghost_raw/ghost_raw_local.c` + `ghost_raw_local_wrong.c` (no `#include <cerastes.h>`, raw `[[cerastes::requires/ensures/ghost/check]]`, no native-ok) and held it back from the mover script. **Question:** is a new directory `tests/ghost_raw/` acceptable (the harness walks all of tests/; the area is outside `NATIVE_POLICY_DIRS` and `TWIN_AREAS`; I put a must-fail twin beside it anyway), or do you prefer to drop the raw verify test and rely on the `ghost_e_local_raw.c` pin's lift (Part G then re-expects that file to verify, which cannot be native-ok either)? Not built until you say.
3. **74 files, not "about 40".** The refusal list of the briefing is long (35 pins); I kept one file per form and bundled only where one cause class repeats with independent errors (unbraced `if`/`else`/loop; `constexpr`/`consteval`/lambda; `x++`/`--x`; the typedef and `if` bad forms). Say which to drop; `mv_g.sh` copies by directory and I can exclude any.
4. **Existing test that flips with Part G (not mine to edit):** `tests/memory/negative/pred_seq_reject_check_getter.c` (`rejected cerastes-unsupported_annotation @ L80`, "home: Part G ... item 17") stops being refused when item 17 is built. `tests/memory/ghost_getter_check.c` is its lifted form (the same program, with the `check` verifying). When Part G builds item 17: `rm` that pin (a retired test is deleted, never `git rm`) on your word; it is not in the plan's Flips list, so this is a stop-and-ask by the rules. Likewise the Part E pins `ghost_e_local_macro.c`, `ghost_e_local_raw.c`, `ghost_e_assign.c` are lifted by Part G (rm, replaced by the ghost_* tests); `ghost_e_lemma.c` and `ghost_e_lemma_call.c` stay until Part L (at Part G the call line may stay refused with the lemma: unchanged expectation) and `ghost_e_global.c` stays (M8).
5. **Native check under -Wpedantic.** [R] `scripts/test_run_tests.py:18777` (`SequenceHeaderPedanticTests`) already compiles the sequence surface under `-Wall -Wextra -Wpedantic -Werror` with its canary and a stray-`;` twin, but its PROBE has no `CERASTES_GHOST` / `CERASTES_LEMMA`. [R] I compiled every verify draft and `ghost_e_{lemma,lemma_call,assign,local_macro}.c` under `-Wpedantic` with gcc-16, g++-16, clang-21, clang++-21 (C23 and C++20): all silent. **Proposal (asking before touching the harness):** add the two macros to PROBE (a file-scope `CERASTES_LEMMA(void l(int x) CERASTES_REQUIRES(x >= 0) { })` and `CERASTES_GHOST(int g = 0);` / `CERASTES_GHOST(g = g + 1);` in a function body), with `MACROS` naming them, the same probe-plus-CANARY twin keeping it non-vacuous. Needs your OK for `scripts/test_run_tests.py`.
6. **Goto and switch twins** (item 15's owed tests) are pre-registered as `error check` (the encoder leaves the skipped local unassigned); item 15 allows a refusal (`rejected cerastes-ghost` at the declaration or the `goto`): if Part G builds a refusal, both are corrected by hand with the reason in the header. Pre-registration cannot decide this.

## 2. Part E pins (in tests/annotations/negative/; modes c23, c++20; twin: seq_in_check.c or seq_in_function_contract.c)
| file | pre-registered | native-ok | lifted by |
|---|---|---|---|
| ghost_e_local_macro.c | rejected cerastes-ghost @ L12 | yes | Part G |
| ghost_e_local_raw.c | rejected cerastes-ghost @ L11 | no (raw attribute) | Part G |
| ghost_e_assign.c | rejected cerastes-ghost @ L13 and @ L14 | yes | Part G |
| ghost_e_lemma.c | rejected cerastes-ghost @ L10 | yes | Part L |
| ghost_e_lemma_call.c | rejected cerastes-ghost @ L11 and @ L15 | yes | Part L |
| ghost_e_global.c | rejected cerastes-ghost @ L9 | no (raw attribute) | stays (M8) |
| ghost_e_macro_define.c | frontend-error cerastes-annotation_macro_changed @ L9 | yes | stays (protected name `ghost`) |
Every header says: pre-registered before any run and before the edg-backend reported; the first run may correct the FORM of a line (tag spelling, count), never the verdict, with the reason in the header (question 160).

## 3. Part G drafts: the list (also in `build/m4.5f3/s3/test-mutator/g/filelist.md`; each file's header says "Pre-registered from record 0074 (Part G), before any run")
| file (under tests/) | pre-registered expect | native | twin |
|---|---|---|---|
| annotations/ghost_cpp_local.cpp | verified | native-ok |  |
| annotations/ghost_int_chain.c | verified | native-ok |  |
| annotations/ghost_int_earlier_value.c | verified | native-ok |  |
| annotations/ghost_int_in_loop.c | verified | native-ok |  |
| annotations/ghost_nested_block.c | verified | native-ok |  |
| annotations/ghost_seq_in_loop.c | verified | native-ok |  |
| annotations/ghost_seq_local.c | verified | native-ok |  |
| annotations/ghost_seq_pure_value.c | verified | native-ok |  |
| annotations/negative/ghost_assign_dropped.c | error check @ L16 | native-ok | tests/annotations/ghost_int_chain.c |
| annotations/negative/ghost_assign_take_past.c | error out-of-bounds @ L19 | native-ok | tests/annotations/ghost_seq_pure_value.c |
| annotations/negative/ghost_check_snapshot_follows.c | error check @ L17 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_check_wrong_constant.c | error check @ L17 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_cpp_local_wrong.cpp | error check @ L19 | native-ok | tests/annotations/ghost_cpp_local.cpp |
| annotations/negative/ghost_goto_past_local.c | error check @ L19 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_init_at_end.c | error out-of-bounds @ L18 | native-ok | tests/annotations/ghost_seq_pure_value.c |
| annotations/negative/ghost_init_callee_requires.c | error precondition @ L18 | native-ok | tests/annotations/ghost_seq_pure_value.c |
| annotations/negative/ghost_init_drop_negative.c | error out-of-bounds @ L18 | native-ok | tests/annotations/ghost_seq_pure_value.c |
| annotations/negative/ghost_init_element_range.c | error conversion @ L12 | native-ok | tests/annotations/ghost_seq_pure_value.c |
| annotations/negative/ghost_init_overflow.c | error overflow @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_init_take_past.c | error out-of-bounds @ L18 | native-ok | tests/annotations/ghost_seq_pure_value.c |
| annotations/negative/ghost_loop_no_increment.c | error invariant-preserved @ L16 | native-ok | tests/annotations/ghost_int_in_loop.c |
| annotations/negative/ghost_loop_weak_invariant.c | error check @ L22 | native-ok | tests/annotations/ghost_int_in_loop.c |
| annotations/negative/ghost_nested_block_wrong_sibling.c | error check @ L22 | native-ok | tests/annotations/ghost_nested_block.c |
| annotations/negative/ghost_reject_array.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_assign_deref.c | rejected cerastes-ghost @ L15 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_assign_element.c | rejected cerastes-ghost @ L15 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_assign_global.c | rejected cerastes-ghost @ L14 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_assign_param.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_assign_real_local.c | rejected cerastes-ghost @ L13 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_attribute_inside.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_bad_form.c | rejected spec_only_bad_form @ L13; rejected spec_only_bad_form @ L14 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_bool.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_chained_assign.c | rejected cerastes-ghost @ L14 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_compound_assign.c | rejected cerastes-ghost @ L13 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_const.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_constexpr_lambda.cpp | rejected spec_only_in_constexpr @ L14; rejected spec_only_in_constexpr @ L20; rejected spec_only_in_constexpr @ L27 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_enum.c | rejected cerastes-ghost @ L14 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_float.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_init_assign.c | rejected cerastes-annotation_side_effect @ L13 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_init_call.c | rejected cerastes-call_in_annotation @ L17 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_init_incr.c | rejected cerastes-annotation_side_effect @ L14; rejected cerastes-annotation_side_effect @ L15 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_init_malloc.c | rejected cerastes-call_in_annotation @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_int_to_seq.c | rejected cerastes-sequence @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_no_init.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_pointer.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_pre_increment.c | rejected cerastes-ghost @ L13 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_static.c | rejected spec_only_static_local @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_struct.c | rejected cerastes-ghost @ L17 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_template.cpp | rejected spec_only_in_template @ L13 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_throw.cpp | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_two_declarators.c | rejected cerastes-ghost @ L12 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_unbraced_body.c | rejected spec_only_dependent_statement @ L14; rejected spec_only_dependent_statement @ L18; rejected spec_only_dependent_statement @ L20 | - | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_use_address.c | rejected spec_only_name_in_code @ L17 | - | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_use_argument.c | rejected spec_only_name_in_code @ L17 | - | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_use_condition.c | rejected spec_only_name_in_code @ L17 | - | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_use_in_expression.c | rejected spec_only_name_in_code @ L17 | - | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_use_initializer.c | rejected spec_only_name_in_code @ L17 | - | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_reject_use_sizeof.c | rejected spec_only_name_in_code @ L17 | - | tests/annotations/ghost_int_earlier_value.c |
| annotations/negative/ghost_seq_check_wrong.c | error check @ L14 | native-ok | tests/annotations/ghost_seq_local.c |
| annotations/negative/ghost_seq_loop_wrong_element.c | error invariant-preserved @ L15 | native-ok | tests/annotations/ghost_seq_in_loop.c |
| annotations/negative/ghost_switch_past_local.c | error check @ L19 | native-ok | tests/annotations/ghost_int_earlier_value.c |
| ghost_raw/ghost_raw_local.c | verified | - |  |
| ghost_raw/negative/ghost_raw_local_wrong.c | error check @ L12 | - | tests/ghost_raw/ghost_raw_local.c |
| memory/ghost_getter_assign.c | verified | native-ok |  |
| memory/ghost_getter_check.c | verified | native-ok |  |
| memory/ghost_getter_init.c | verified | native-ok |  |
| memory/ghost_loop_prefix.c | verified | native-ok |  |
| memory/negative/ghost_getter_after_dispose.c | error permission @ L69 | native-ok | tests/memory/ghost_getter_assign.c |
| memory/negative/ghost_getter_check_not_held.c | error permission @ L68 | native-ok | tests/memory/ghost_getter_check.c |
| memory/negative/ghost_getter_init_not_held.c | error permission @ L68 | native-ok | tests/memory/ghost_getter_init.c |
| memory/negative/ghost_getter_init_swapped.c | error check @ L77 | native-ok | tests/memory/ghost_getter_init.c |
| memory/negative/ghost_prefix_drop_conjunct.c | error check @ L23 | native-ok | tests/memory/ghost_loop_prefix.c |
| memory/negative/ghost_prefix_no_append.c | error invariant-preserved @ L17 | native-ok | tests/memory/ghost_loop_prefix.c |
| memory/negative/ghost_prefix_wrong_element.c | error invariant-preserved @ L17 | native-ok | tests/memory/ghost_loop_prefix.c |

## 4. Notes on the drafts
- **Tags I am unsure of (marked UNSURE in each header):** the held row of a getter in a ghost initializer or `check` (`permission`, may be `precondition`); `ghost` against `annotation_side_effect` for `++g`, `g += 1`, a chained assignment, `throw`; `sequence` for `cerastes_seq(int) s = 0`; the global-assignment pin (a file-scope variable may be refused first for its own reason); the EDG tags (`spec_only_*`) are the fork's `ec_*` names in `third_party/edg/src/error_msg.txt` minus `ec_` and must be checked against what the front end prints (the harness validates them as EDG tags in `--check-headers`: not run for the drafts, since their twins do not exist in tests/ yet).
- **Overflow rows:** the loop-weakening twin (`ghost_loop_weak_invariant.c`) keeps `0 <= steps && steps <= i` rather than dropping the conjunct, because dropping it makes `steps = steps + 1` overflow too (a second error). Same care in `ghost_prefix_drop_conjunct.c` (no arithmetic on the ghost: one error).
- **Items covered:** item 13 (b) macro (every verify test), raw (tests/ghost_raw, held back), a ghost local in a nested block (`ghost_nested_block`) and a `.cpp` (`ghost_cpp_local`); item 15 (integer and sequence locals, a prefix kept by a loop named in the invariant with length and elements: `ghost_loop_prefix`; a ghost assignment as a loop write: `ghost_int_in_loop`, `ghost_seq_in_loop`; the owed goto/switch twins; the attribute inside the declaration; `throw`); item 17 (a getter in a `check`, a ghost initializer, a ghost assignment; the held row at the statement's line: three twins); the must-fail list of the briefing: wrong `check`, loop invariant omitting the effect (two twins), `_at`/`_take`/`_drop` rows at the statement's line (three initializers, one assignment), `_of` conversion, getter not held; the pins list of the briefing, one per form, except those noted below.
- **Not drafted (reported, not built):** a ghost declaration after a label (`L: CERASTES_GHOST(...)`: the encoder's reaction is item 15's "refused or a failure"; the goto/switch twins cover the jump itself); a `case` label real-code use (C++ optional); a `volatile` local (the `const` pin stands for the qualified type); `thread_local`/`extern` storage (the fork's one error `spec_only_static_local` is pinned by the `static` file); a lemma call pin of Part G (the same verdict as `ghost_e_lemma_call.c`, which stays); the ghost statement leading attribute (`CERASTES_GHOST([[maybe_unused]] int g = 0)`: the fork's `spec_only_starts_with_attribute`, covered by the fork's own tests); a predicate loop that keeps a ghost sequence (too many rows to pre-register blind).
- **Survivors (the Silicon mutation check, decision 0067):** nothing has been mutated yet; `viper_mutate.py` runs per part's end on the new must-fail tests only after the first runs (budget 5 workers, own `--vpr-dir`). The rows these twins exercise: the `_of` conversion row, the `_at`/`_take`/`_drop` rows, callee precondition, overflow, the invariant-entry/preserved rows and a check at the statement's line, the held row of a getter. A row of Part G's encoding that none of the 26 error twins exercises will surface then.

## 5. Moving and running
- \`build/m4.5f3/s3/test-mutator/g/mv_g.sh\` (from the worktree root; \`cp -n\`, never overwrites) copies the drafts into \`tests/\` on your word that Commit 4 is cut; \`GHOST_RAW=1\` adds \`tests/ghost_raw/\`. Generator (one-shot): \`build/m4.5f3/s3/test-mutator/g/gen_g.py\` (do not re-run over edited drafts).
- Run budget: 5 verifier runs; asked for none yet. When a frozen build is named: Part E's pins first (6 files, both modes: ~12 front-end runs, no Silicon: the refusal precedes it), then Part G's after Part G lands (the verify tests need Silicon: 13 + 26 files x 2 modes; I will ask with the exact list and `-j`).
- A request: the front-end-only pass (the `silicon_timeout` regeneration hook, as session 2 did for the pins) on the 35 Part G pins and the 13 verify drafts in scratch once a build with Part G exists, before the real run.

## 6. State
Files created: \`tests/annotations/negative/ghost_e_{local_macro,local_raw,assign,lemma,lemma_call,global}.c\`; scratch \`build/m4.5f3/s3/test-mutator/g/\` (gen_g.py, mv_g.sh, filelist.md, tests/, native/ (empty temp dir)). State file \`build/m4.5f3/s3/test-mutator-state.md\`.
