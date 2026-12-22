# test-mutator-667 report 2: question 667's tests (phase 2), probed on frozen/base only

Outcome: 54 new test files + 2 doc examples written, the two re-expected tests of question 673 done, `--check-headers` green
(10989 of 10989). **Nothing has run on c1 or c2** (told to wait for `frozen/c2/README` and the orchestrator's word). Probed on
`frozen/base` through `wrap_run_tests.py`: 4 runner invocations (51 files at -j 3; 5 files; 1; 1), no other process left (checked `ps`).
The base outcomes are the expected escape (table below); three problems found in my own files and fixed (below).

## Answers to the orchestrator's questions
1. **Does the harness accept a `twin:` target that is itself `rejected`? NO.** `scripts/run_tests.py:975` (`twin_problem`):
   "`twin: <path>` is not a positive test (its outcome is `rejected`; need golden or verified)". So I re-pointed the `twin:` line of the
   seven pins (`lit_reject_has_{include_pasted,include_pasted_code,include_pasted_header,include_pasted_operand,include_next_pasted,embed_pasted,include_cmdline}`)
   and of `lit_has_paste_not_a_file_query_wrong.c` to `tests/scalar/config_own_macro_ifdef.c` (a `twin:` line is not an `expect:` line; nothing else in them changed).
   The positive is no longer positive, so the memory-area "every positive has an error twin" rule no longer applies to it. [R] `--check-headers` green after.
   `native-ok` is allowed beside `rejected` (pp_cmdline_counter.c has both): **I kept `native-ok` on `lit_has_paste_not_a_file_query.c`**
   (the program builds natively, and the base run's four native-ok compiles PASS).
2. **The re-expected pair** (question 673 (a)): both now have `// expect: rejected cerastes-config_macro_read @ L9` and `@ L15`
   (two `rejected` lines are allowed; the second `expect:` line moved the file down one line, so the c1 build's L8 and L14 are L9 and L15 here;
   the header says so and carries the question-673 sentence). Base: the positive verifies, the `_wrong` reports its postcondition (now at L23): the expected escape.
3. **How the grammar writes a rejection with no position: it does not.** `_REJECTED_RE` needs ` @ L<n>`; `compare_diags` treats a diagnostic with no file
   as "unexpected error (in no file)" (`run_tests.py:1687`). So **`-DX=__EDG_VERSION__` with `#if X` and E1e (`-DX=__OPTIMIZE__`) cannot be written as passing tests**
   (the command line's own error has no position). Drafts (single expectation, the `#if` line) are in `build/m4.6/s10/test-mutator-667/held/config_read_command_line{,_undefined}.c`,
   NOT in `tests/`. Needs a harness form (`rejected <tag> @ none`?, run_tests.py + a self-test in test_run_tests.py: not my files) or the driver giving that error a position. Decision wanted.
   The used-`#define M __EDG__` shape (two errors, definition line and use line) is expressible: `config_read_macro_body_used.c`.
4. **`verify-options:` scan** (the comments my stripped scan could not see): 211 option lines in `tests/` and `doc/.../examples/` checked against
   the 86 names + the tainted names + `__has_keyword`: **0 hits** (script inline in the session; `scan/` holds the name lists).

## Files (all new unless marked)
tests/scalar/negative/ (rejected, `mode: c23, c++20`, twin = a positive below):
`config_read_fortify_if, optimize_ifdef, edg_defined, edg_code, macro_body_unused, macro_body_used (two errors), paste_undefined, paste_defined, paste_three_levels,
paste_va_opt, through_system_macro (linux), gnuc_ifdef, has_builtin, elif, linux_ifdef, tainted_ifdef (linux), tainted_prereq (linux), tainted_has_builtin (linux),
splice_ifdef, splice_if, splice_code, splice_after_undef, define_body_same_line, undef_then_ifdef, pragma, skipped_group, include_guard, linux_identifier
(expects EDG's #40 `exp_identifier`: already an error of the front end, this rule adds nothing), macro_parameter, char_literal, pp_number, stdc_hosted, flt_eval_method (linux)`.
tests/annotations/negative/ (`mode: c++20`): `config_read_cpp_{has_builtin, has_feature, has_cpp_attribute, exceptions, gxx_rtti, libcpp_version, libcpp_clang_ver (linux), raw_string}.cpp`, twin `tests/annotations/config_own_macro_cpp.cpp`.
Positives (all `native-ok`; the scalar ones `twin-exempt:` since the area counts only `error` twins): `tests/scalar/config_own_macro_ifdef.c`, `config_own_macro_defined.c`
(`verify-options: -DMY_FAST_PATH=1`, defaulted with `#ifndef` for the native compile), `config_names_in_comments_and_strings.c` (includes <stdlib.h>, <string.h>, c2 names in a comment),
`config_define_operand.c`, `config_define_operand_digraph.c` (`%:undef`/`%:define`), `config_define_in_macro_argument.c` (a `#define` of a listed name inside a macro argument; EDG accepts it, clang-21 and gcc accept it too: checked), `tests/annotations/config_own_macro_cpp.cpp`.
tests/vlibc/negative/ (E4, **platform macos, cannot run here; CI after the owner's push is their first run**, said in their headers):
`string_reject_fortify_define_macos.c` (`#define _FORTIFY_SOURCE 2` before <string.h>, `memcpy` call: `rejected cerastes-call_without_contract @ L16` and `frontend-warning bad_macro_redef @ L7`: EDG #47)
and `string_reject_fortify_undef_macos.c` (`#undef _FORTIFY_SOURCE`: `call_without_contract @ L15`). C only (`c-only:`: Apple's secure header is C only). Both UNSURE: the warning's tag name (`bad_macro_redef` from `error_msg.txt`)
and whether EDG accepts the `#undef` of a command-line macro silently. Both are `#define`/`#undef` operands: never `config_macro_read`.
doc/modules/ROOT/examples/verifying/: `config_macro_rejected.c` (`#ifdef __OPTIMIZE__`, `expect: rejected cerastes-config_macro_read @ L10`, `tag=source`), `config_macro_fixed.c` (`MY_FAST_PATH`, `verified`, `native-ok`).
tests/README.md: one sentence in the `scalar/` row. Re-expected: `tests/memory/lit_has_paste_not_a_file_query.c`, `.../negative/lit_has_paste_not_a_file_query_wrong.c`; re-pointed twin lines: the seven pins.
Not written (no cheap shape or out of scope): `__has_feature` in C, the UCN spelling, `#line`, computed includes, group F/G pins (stated residuals; a `verified` pin of an unsound residual seemed wrong to me: say if you want one).
Scratch: `build/m4.6/s10/test-mutator-667/{scan,gen,probe,held,base-run*.log,base-table.txt}`. The generator `gen/gen.py` is stale for two edited files (names_in_comments, paste_va_opt): never rerun it with `--force`.

## The "UNSURE" expectations (written from the record, to be confirmed by c2)
Lines for: `paste_undefined` (the `#if` line: pieces are arguments there), `paste_va_opt` (L8, the `#if`), the three `splice_*` (the line where the name starts), `char_literal`, `pp_number`, `cpp_raw_string` (the `#define` line; the record says those runs are reads),
`pragma` (the `#pragma` line), the digraph and macro-argument positives (they verify only if the scan treats `%:` and a `#` inside a macro call as directives), `linux_identifier` (EDG's #40), `cpp_libcpp_clang_ver`/`tainted_*`/`flt_eval_method` (route (a), measured on Linux), `string_reject_fortify_*_macos`.
`config_read_through_system_macro`/`tainted_prereq`: both `__GNUC_PREREQ`; `through_system_macro` uses (4, 0), `tainted_prereq` (5, 0) (different expansion results only).

## Base outcomes (frozen/base = 6e27aaf7, both modes the same unless stated) [R: base-run.log, base-run-2.log, base-table.txt]
* **Verified (no refusal), the escape the item closes** (expected `rejected` fails): doc `config_macro_rejected`; cpp `has_builtin, has_cpp_attribute, libcpp_clang_ver, libcpp_version, raw_string`;
  scalar `char_literal, define_body_same_line, edg_code, elif, flt_eval_method, fortify_if, has_builtin, include_guard, macro_body_unused, macro_body_used, macro_parameter, optimize_ifdef, paste_three_levels, paste_undefined, paste_va_opt, pp_number, pragma, skipped_group, splice_after_undef, splice_code, splice_ifdef, stdc_hosted, tainted_has_builtin, tainted_ifdef, undef_then_ifdef`; and `memory/lit_has_paste_not_a_file_query.c`.
* **Verified with the program's own postcondition error** (the branch under cerastes is the wrong one: the program is wrong under cerastes' value; `error postcondition` on base): cpp `exceptions, gxx_rtti, has_feature`; scalar `edg_defined, gnuc_ifdef, linux_ifdef, paste_defined, splice_if, tainted_prereq, through_system_macro`; `memory/negative/lit_has_paste_not_a_file_query_wrong.c` (L23). (A rejected test must be wrong on base: fine; they do show the rule's job.)
* **PASS on base (as designed, they must stay passing)**: `config_macro_fixed`, `config_own_macro_cpp`, `config_own_macro_ifdef`, `config_own_macro_defined`, `config_define_operand`, `config_define_operand_digraph`, `config_names_in_comments_and_strings` (after fix), `config_define_in_macro_argument`, `config_read_linux_identifier` (EDG #40). All native-ok compiles (clang and GCC) PASS: 38+.
* macOS pins: skipped on Linux (`runs on macos only`).

## Problems found in my own files and fixed
1. `config_names_in_comments_and_strings.c` first version initialised local `char[]` from string literals: **Silicon timed out (300 s, exit 3) on the base in both modes**. Rewritten with the names in comments and in unused macros' string/char literals; passes on base. (Worth knowing: a string-literal array initialiser can take > 300 s: not this item's concern, [I] not investigated.)
2. `config_read_paste_va_opt.c` first version (`a ## __VA_OPT__(...)`) is already refused on the base by `preprocessor_state_change` at the `#define` line (a paste whose right operand is `__VA_OPT__`), so the listed name is never reached. Rewritten with `__VA_OPT__(a) ## b` (left): base verifies it. [R]
3. `config_define_in_macro_argument.c` lacked `native-ok` (the policy refused it); clang-21 and gcc accept the shape, so `native-ok` is on it now.

## Observations for the owner/orchestrator
* Table has 86 names; the c2 list has 106; my `config_names_in_comments_and_strings.c` comment lists 8 of the 20 added names (nothing depends on it).
* The seven `lit_reject_has_*` pins' twin target is now a positive of another area (`tests/scalar/`): the harness does not care; the semantic partner ("the same program without the refused shape") is no longer the paste test. A cheaper-looking alternative, a new positive `tests/memory/` `__has_`-paste neighbour with a NON-listed pasted word, does not exist (every `__has_*` is a file query or listed).
* c1 ran nothing of mine. When c2 is frozen and you give the word I run all of the above (one runner, -j 3) and report each outcome against its `expect:` line, correcting a line only with the reason in its header (question 160).
