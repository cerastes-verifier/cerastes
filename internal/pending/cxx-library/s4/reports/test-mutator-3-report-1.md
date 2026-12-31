# test-mutator-3, report 1: the new conditions of frozen/b2
**Outcome: all three remaining commands green on b2 (no red row); every new condition that changes an outcome is now held by a test. No hole found in b2.**
Commands: build_check runs 51/0; suite.py 16 OK (1 skip); TwoReadings x3 + LemmaAnchor 22 OK. With the new files: 64 passed, 0 failed; --check-headers 16701 ok, 0 orphans.
## Mutants (39 in one build, TM3_MUTANT; test-mutator-3/{mutants,judge,suite}.py, run.sh, mutants.out): 26 killed
| condition | killed by |
|---|---|
| `#if` / `#ifdef` / `#ifndef` / `#else` | under_cerastes_nested / under_cerastes etc. / _else / _else (old) |
| `#elif`; outer group only; comment-split condition | NEW under_cerastes_elif; _inner; _comment (innermost only: old _nested) |
| group closed before / opened after the line; unrelated names refused | NEW build_check_other_names (verified + native-ok) |
| chain: own file, one up, line of the `#include` | under_cerastes*, header_under_cerastes (old) |
| chain: two up; group in a middle header | NEW two_up_under_cerastes; mid_under_cerastes |
| `#undef` live and skipped | undef_switch/abi/after (old); in a header: NEW undef_in_header; comment-split: NEW undef_comment |
| push_macro; pop_macro (skipped group) | NEW push_macro; pop_macro |
Survivors (13): s_none, s_expanded, s_written change only the message, which no .cpp expect line holds: they need 3 assertions in scripts/test_build_check.py (not my file), below.
Equivalent/redundant: s_group (an unread name on an unexpanded line is skipped, so in a group); e_erase (each refused place also has a record that the record hook refuses, both include orders; NEW one_inclusion_of_two pins the outcome);
c_/r_linewords (narrow tokens are a subset of the full ones); c_/r_reading1 (other readings differ only at a stray quote: probes refused by preprocessor_state_change); u_notfound, u_preinclude, u_first_seq, u_wfile (unreachable: the driver has no preinclude option). `#elifdef`: refused by ambiguous_source_text.
Assertions (probes s_{skip,spanned,unwritten}.cpp, confirmed against the mutants): "the preprocessor skips here" IS in `#if 0 / CHECK(16);`, NOT in `#ifdef __linux__ / ID(\n CHECK(16);\n )`, NOT in `#if 0 / CHECK(16u);`.
## New files (add to the landing list; tests/annotations/)
build_check_other_names.cpp; negative/build_check_{under_cerastes_inner,under_cerastes_elif,under_cerastes_comment,two_up_under_cerastes,mid_under_cerastes,one_inclusion_of_two,push_macro,pop_macro,undef_in_header,undef_comment}.cpp; headers/build_check_{mid,mid_group,undef}.h
## Not run / left
No check.sh, lints or test_run_tests beyond the four classes. Left for cleanup: worktree s4/test-mutator-3/wt (mutant patches), s4/frozen/test-mutator-3. No counsel call.
Round 2 (orchestrator): the 3 assertions are in scripts/test_build_check.py (test_the_message_of_a_skipped_line); 16 -> 17 tests, OK (1 skip) on b2; s_none, s_expanded, s_written each red on its own case.
Round 3 (Audit B2): negative/build_check_define_{abi_same,debug_skipped,check_macro,static_assert,builtin_strcmp,helper}.cpp, all verify on b2 (prover); other_names extended (own name/value/library/x macros), green on b2. test_build_check 17 -> 19 tests: compile-under-the-switch test green; message test red on b2 (3 subtests).
Round 4 (b3): build_check 71/0 (prover), suite 19 OK (1 skip), check-headers ok. 17 mutants of the new code (mutants3.py, names3, mutants3.out), all killed:
own_macro_change (define/undef/push/pop, skipped groups) by define_*, undef_*, push_/pop_macro; build_check_names (own name, follow, one level, static_assert, strcmp, `_` names only, params, string words) by define_{check_macro,helper_deep(NEW),static_assert,builtin_strcmp} and other_names (params, message words: cases added);
skipped_check order (no __CERASTES__ question, own file only, first inclusion only, no recursion) by the message test (cases skipped_chain, skipped_twice added). Not mutated: the helper filter's flags and path check (a program macro of such a name is refused by the name itself).
Round 5 (measured names): PINNED holds 5 + 27 (= the header's 32), new test for ALTERNATE_STRING_LAYOUT not listed, host g++ 15 added to builds_of; 19 -> 20 tests, OK (1 skip), 14 s on b3; a header copy without _LIBCPP_ABI_NO_ITERATOR_BASES or _GLIBCXX_USE_POSIX_SEMAPHORE is red (test_the_list_is_read_from_the_header).
