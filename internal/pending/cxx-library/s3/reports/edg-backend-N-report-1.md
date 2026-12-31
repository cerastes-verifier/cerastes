# edg-backend N, report 1: the names part of rule (6), on 647a0f9f3f. Built and green on what ran; nothing committed.
S = W/build/cxx-library/s3. Diff: S/n.diff (82 files; applies to W now, part S's uncommitted edits included). Tree: S/n-wt.
Binaries: S/frozen/n2 is current (kept-back order). S/frozen/n1 is stale (before that order).
## Built
- Merge tree 0ba06f256f: src, scripts, tests, q2040 measurement files. internal/encoding.md NOT taken: its "rule for pasting" bullet
  and the paste clauses must be cut when you take it.
- Cut: report_pasted_spellings, PasteFacts, WrittenCalls, macro_pastes_suffix, pp_offset_of, line_markers and the `)` `,` `##` `...`
  tokens, their self-test rows, the 13 tests. Comment lines of 4 ordinary tests no longer name exemptions (no expect: line changed).
- Presence tests: ConfigWhere::beyond_presence for 6 names (__cpp_constexpr, deduction_guides, nontype_template_args, static_assert,
  structured_bindings, unicode_characters); new q2040/features.py + names-features.tsv feed the generator; PpHazards::presence_operands
  (by position, intersected over readings); stdlib_macros.py stays red if a reader stops defining one of them.
- Your order: the reads of groups I, F, O are kept back (VerifyOutput::kept_reads -> PipelineOptions::refusal; run_pipeline then
  writes and runs nothing, exit 2). The written groups report as before. About 70 lines added or changed (over your 60 by ~10).
  reject_operand_type_overloaded_call.c keeps its two expect: lines and passes.

## Ran
- -Werror build; format.sh --check; config_macros_table.py --check; selftest 5835 (2284 HEAD + 3526 merge + 18 rule-6 rows - 6 paste
  rows + 12 presence rows + 1 kept-error row). test_stdlib_macros 35 OK. test_check_parts 83 OK and stdlib_macros.py 0 differences
  (both before the order change, which touches no script).
- n2, 132 affected files (all that expect config_macro_read, the 52 config_differ_*, the tgmath test): prover 336/0, clang and GCC
  native-ok 52 each; hook, libc++: 4 "differ" only because my script passed --stdlib twice.
- libstdc++ wide (n1 against expect:, 27180 runs): 1 difference, the tgmath test, fixed by the order change. Not re-run whole.
- libc++ wide (base against n2, 13926 C++ runs): no flip on an existing test. New refusals are the 6 config_differ negatives; the other
  30 text differences are paths compiled into the two builds (same rc, line, category, but one vlibc fixture that reads only its tree).
- X7's everyday programs (100 files): 82 accepted by base, the same 82 by n1: none newly refused.
- Not run: check.sh, mutants, docs, libc++ for the everyday programs.

## For the test-mutator (presence)
config_differ_feature_presence.cpp (verified, native-ok, c++20): #ifdef, #ifndef + #error, `#if defined X && !defined Y`, #elif defined,
the claim depending on the arms; _wrong twin (postcondition). Rejected: `#if defined(__cpp_constexpr) && __cpp_constexpr >= 201907L`;
`#define H defined(__cpp_constexpr)`; `#ifdef __cpp_template_auto`; `#ifdef __cpp_coroutines`; `#define D defined` + `#if D(__cpp_constexpr)`.
(`#elifdef`/`#elifndef` in a skipped group are refused by an older rule.) Order: a program a later gate and group I both refuse shows the
later gate's category.

## Item 4 (`enum { bit_DE = 1 }` without <cpuid.h>): not built
Possible and cheap at run time (includes_file exists): refuse such a name only where a header that defines it was read. Not from the
committed data: names-cpp.tsv cuts header lists ("(+9)"), "predefined" (313 names) and "after a prefix only" (74) must stay
unconditional, and the list must hold every header that defines the name for gcc or clang, not for the front end. Needs a re-measurement;
a missed header is a hole, the refusal is fail-closed. I would leave it.

## For the record (sentences)
The names that GCC's and clang's own headers or predefinitions, or a build with -O, define differently are refused where a verified file
reads them (groups I and F) or tests them in a condition (group O and the names written in code), a pasted name where a reading holds it as
a token; a program's own #define/#undef of one of the 82 names headers are written with, and its own entity of a public -O name followed by
`(`, too. A presence test of the six __cpp_* macros that every reading defines is read; their values are not. These refusals come behind
record 0084's deferred ones and every other refusal. Open, unsound: a paste or `#` that shows the text of one of the 419 names with another
spelling or of an -O name (question 2154's programs: all 13 removed tests are accepted again), and (6)'s "not closed" list.
Refused beyond need: <tgmath.h>'s macros, an own bit_DE without <cpuid.h>, presence tests of static_assert, thread_local, FLT_ROUNDS and
_mm_* names, and of the six inside a macro's replacement list.
 No counsel call.
