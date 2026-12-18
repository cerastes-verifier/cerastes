# Re-read C1c report (the fix of re-read C1b's blocking 1 and 2; snapshot refs/tmp/m4.6-s5-c1c = e77eb144, binaries build/frozen-c1c)

**Verdict: PASS. BLOCKING: 0.** About 10 of 15 minutes (01:50Z to 02:00Z, 2026-12-18), about 95 probe runs, at most 2 at a time,
every one `timeout -k 5 170 <frozen-c1c>/cerastes verify <file> --timeout=150`. Probes and logs:
/tmp/claude-1000/s/232101199916/scratchpad/c1c/ (p/, q/, r/, u/ default arguments; h/, t/ `__has_include`; v/ system headers; out/ logs
and Viper; run1.sh the runner). Marks: [R] read in output or code I produced or read this session, [I] inferred.

## The three decisions
1. **No literal in a default argument's tree yields a block: holds on every form tried.** [R]
   - The previous blocker rebuilt (p/b1_memcmp_inc.cpp: `#include <string.h>`, `extern "C" int memcmp(const void *a, const void *b
     = "a", size_t n = 1);`, two calls `memcmp(a)`): exit 2, the (g) text at lines 7 and 8 (each call). On frozen-c1b this verified.
   - Byte-range route, all exit 2 with the (g) text at the call: the first parameter defaulted too (q/b1_memcmp_first_s.cpp); `= id("a")`
     (q/b1_memcmp_id_s.cpp); `= &"ab"[1]` (q/b1_memcmp_arr_s.cpp); a macro default, two calls on one line (q/b1_memcmp_macro.cpp); the
     default added by a second redeclaration (q/b1_memcmp_n.cpp); both arms of a conditional (q/b1_loop.cpp); two functions each calling
     once (u/h4_two_fns.cpp, lines 4 and 5); `vlibc_memcpy` and `vlibc_memcmp` redeclared with `= "a"` (r/b1_vmemcpy.cpp: lines 9, 10, 11).
   - Byte-range, refused by another rule before (g): `static_cast<const void *>("a")`, `(const char *)("a" + 0)` and `memset(void *s =
     (void *)"a")` (tag byte_range at the declaration's line 3); `memcpy` redeclared with a default (with or without `__restrict`):
     `unsupported_type "void * (a restrict-qualified pointer)"` at the redeclaration, so `memcpy` itself cannot be reached with a
     default; a block-scope redeclaration (`unsupported_declaration`, then (g)); the same redeclaration without `<string.h>`
     (`unsupported_type const void *`).
   - A default that calls a function with a literal: `same(const char *p = id("abc"), const char *q = id("abc"))` (p/b1_call_lit.cpp), a
     default of a default's callee (p/b1_spec.cpp), `int x = memcmp("a", "a", 1)` (p/b1_int_memcmp.cpp): (g) at each call. `size_t x =
     strlen("abc")`: refused as a folded call. `int x = *"a"` with `bool b = ("a" == "a")` (u/h3_deref.cpp): refused. Heap route (call()
     returns into heap_call before the flags are read, encode.cpp:24842): `malloc(size_t n = *"a")` refused with (g) at the default's
     line through the new scope in expr() (:18804); `free(void *p = (void *)"abc")` refused (const object). A template: refused.
   - Previous rounds' forms: the six pins tests/memory/negative/lit_reject_defarg_{beside_written,call,decl,offset,range,string}.cpp each
     exit 2 with tag and line of their `expect:` line; lit_defarg_explicit.cpp verifies and its twin fails at L32 (postcondition).
   - A written literal beside an unused default stays accepted: q/b1_written_ok.cpp (`memcmp(a, "a", 1)` with a default `= "zz"`
     declared) verifies.
   - Code [R]: register_literal refuses whenever default_arg_depth_ != 0, before any lookup (encode.cpp:5202); the depth is raised (a)
     in expr() for every node carrying generated_default_arg (:18804), (b) in call() around byte_argument (:24890) and around each
     argument (:24966), from flags read at :24877 before any operand is replaced. The only paths of call() that leave before :24877 are
     the folded-call refusal, the specification forms, application, predicate_use and heap_call (:24712-24870, skimmed by `return`
     lines only); heap_call probed above. [I] No other encoder of a call's operands peels a flagged operand without expr(): not read
     line by line.
2. **`__has_include`, `__has_include_next`, `__has_embed` written in a verified file are refused: holds on every written form tried.** [R]
   All exit 2, tag unsupported_expression, at the token's line, text "... a condition on which files exist on the verifying machine ...
   record 0075 item 10 (h), question 642":
   - `#if` (C and C++), `#elif` (C and C++), `#ifdef` (C and C++), `#ifndef __has_include_next`, `#elifdef`, `#if defined(...) && ...`,
     `#if defined __has_include` / nested `#if __has_include(<version>)`; `__has_include_next` in the primary file (C and C++) and in an
     own header; a function-like macro `#define HAS(x) __has_include(x)` (C and C++, refused at the `#define`), an object-like alias
     `#define HAS __has_include`, a macro body `#define C __has_include("...")`, an argument built by `STR(...)`; a line splice inside
     the name; `%:if`; a skipped group (`#if 0`); an own header by `"inc/own.h"` and by `-I` with `<own.h>`; an own header that says
     `#pragma GCC system_header`; after a line marker `# 1 "/usr/include/stdio.h" 3`; between two C23/C++ digit separators (`1'0`) and
     between two `'"'` on the `#if` line; after a comment ending in `??/` (trigraphs off, the scan agrees with the front end).
   - Not evaluated by the front end at all (so nothing to refuse): `__has_\u0069nclude` (front-end error #59), `__has_include__`
     (front-end error), a `//` comment ending in backslash-blank (the front end splices, warning #1396, and the `#if` is comment text),
     lone CR line ends (the whole file is one comment line: "nothing to verify").
   - No false refusal: the names in a comment (h/hi_comment_ok.c) and in a string literal (h/hi_string_ok.c) verify;
     `__has_cpp_attribute` (h/hi_other_ok.cpp) verifies. lit_reject_has_embed.c and the four #embed pins keep tag and line.
   - **System headers still accepted** [R], and not vacuously: on this machine the front end reads clang's `limits.h`
     (`__CLANG_LIMITS_H` is defined after `#include <limits.h>`, v/sys_c.c; /usr/lib/llvm-21/lib/clang/21/include/limits.h and stdint.h
     contain `__has_include_next`) and libc++ (`_LIBCPP_VERSION` defined after `<cstddef>`, v/sys_cpp.cpp;
     /usr/include/c++/v1/__configuration/platform.h contains `__has_include`). v/sys_c2.c (`<limits.h>`, `<stdint.h>`, `<stdlib.h>`,
     `<string.h>`) and v/sys_cpp2.cpp (`<cstdlib>`, `<cstring>`, `<array>`) verify. Code: the scan reads only the own-file records
     (annotation_checks.cpp:2380-2384, :2411).
   - **Not covered, as the briefing and answer 642 say (not blocking):** the pasted forms. h/hi_paste.c (`#define H(x) __has_##x`,
     `#if H(include)("hi_paste.c")`, `ensures r == 1`) exits 0 "verified"; h/hi_paste_no.c (the same with "nonexistent.h") exits 1,
     postcondition at line 6: the verdict follows the file's existence. h/hi_paste_embed.c (`H(embed)`) exits 0.
3. **No regression found in accepted programs.** [R] Verdict equal to the `expect:` line on frozen-c1c for:
   tests/annotations/macro_channel_feature_libcxx.cpp, tests/scalar/static_assert_skipped.cpp, tests/vlibc/string_cxx_memset.cpp,
   tests/vlibc/string_cxx_overload_after_include.cpp, tests/vlibc/string_cxx_result_static_cast.cpp,
   tests/annotations/macro_channel_feature_posix.c, tests/scalar/assert_holds.c, tests/annotations/seq_len_size_max.c (eight programs
   with system headers, all verified); and the default-argument tests without a literal: tests/scalar/default_argument.cpp,
   default_argument_expr.cpp, char_literal_default_arg.cpp, unsigned_default_argument.cpp (verified), negative/
   default_argument_edges_post.cpp (postcondition L24), default_argument_expr_over.cpp (overflow L17), default_argument_expr_zero.cpp
   (precondition L25), default_argument_pre.cpp (precondition L16), reject_unsequenced_default_argument.cpp (L26). `grep` finds no
   `__has_include` or `__has_embed` in include/ or third_party/vlibc/include of the main worktree, nor in the snapshot's tests/ and doc/
   (other than the has_embed pin's own line).

## Blocking
None.

## Should fix
1. **No must-fail pin for either new rule (invariant 2).** [R] Neither the snapshot nor the main worktree's tests/ has a test for a
   default-argument literal on a byte-range routine (the form of p/b1_memcmp_inc.cpp) or for a written `__has_include` /
   `__has_include_next` (`ls tests/*/ tests/*/negative | grep -i -E "has_include|defarg_byte|defarg_mem"` is empty in both). The fix
   commit touches src/ only (`git diff HEAD~1 HEAD --stat`: four files). Suggested pins: the two-call `memcmp(a)` form at the first
   call's line; `#if __has_include("...")` in C and C++, `#ifdef __has_include`, `__has_include_next` in an own header; and a pin that
   records the pasted form's present verdict so its fix is a visible flip.
2. **The snapshot's record text does not name the three operators.** [R] internal/decisions/0075-chars-and-strings.md:290-292 in the
   snapshot reads "(h) `#embed` in a verified file is refused"; `__has_embed`, `__has_include`, `__has_include_next` and question 642
   are in the code and its diagnostics only. The main worktree's copy mentions `__has_include` twice (`grep -c`; not read).

## Notes
1. Fail closed, by the scan's design: `#ifdef __has_include` and `defined(__has_include)` are refused though they ask only whether the
   operator exists (a common portability idiom, h/hi_pragma.cpp), and so is the token in a skipped group or in a `#define` never used.
2. Where (g) is reported: at the call when call() opens the scope; at the default's own line when the scope opens in expr() first
   (u/h2_malloc.cpp, line 3) or when another rule refuses first (byte_range at the declaration). Both are C++ source lines.
3. A header under `/usr/local/include` (an ordinary directory since question 633) that writes `__has_include` would now be refused
   [I]; `/usr/local/include` is empty here, not run.

## Not determined, not read, not run
- macOS: whether the SDK's headers that use `__has_include` stay classified as system files there (Linux only here). What would
  settle it: tests/scalar/assert_holds.c and one libc++ program on the macOS job.
- cerastes --selftest, the VIR self-test, run_tests.py, lint_viper.py, format.sh, mutation: not run. edg-backend-c3-report-2.md did
  not exist. Question 642's text in internal/questions.md: located (line 2819), not read beyond its title.
- heap_call, application and predicate_use with a default argument: only the two heap probes above; the bodies not read.
- A library header's macro that expands to `__has_include` used from an own `#if` (the operator written in a system file, the
  condition in an own file): not run. No such macro exists in the headers read here (`grep` over /usr/include/c++/v1, clang 21's
  include directory, /usr/include/*.h, sys/ and bits/: empty); libstdc++ has one (`_GLIBCXX_USE_TBB_PAR_BACKEND`, c++config.h), and
  libstdc++ is not the library the front end reads on this machine. It belongs with the pasted form: not a written operator.
- The pasted form's home (a front-end hook, per answer 642): not examined.

## Processes
None left: every run returned under GNU timeout; `ps` shows no frozen-c1c or scratchpad/c1c process. The java and z3 processes on the
machine at 01:57Z belong to test-mutator-c4's viper_mutate.py and to audit-c2's frozen-c2 runs (parents read with `ps -o args`); not
touched.
