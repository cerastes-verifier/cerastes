# Re-read C1b report (Audit C1's fixes; snapshot refs/tmp/m4.6-s5-c1b = 4552beb4, binaries frozen/c1b)
Saved by the orchestrator from the auditor's hand-back (2026-12-18 ~01:10Z). Probes and logs: /tmp/claude-1000/s/232101199916/scratchpad/
(p/, e/, c/, out/; not kept). About 17 of 30 minutes (00:52Z to 01:09Z), ~75 probe runs, at most 2 at a time.

**BLOCKING: 2.** (1) B1 not closed on one route: a default-argument literal for a byte-range routine's `void *` parameter still yields
one block for every call. (2) `__has_embed` formed by a `##` paste is accepted and evaluated. Item 3 (the lent cap, the return asserts) clean.

## Blocking
1. B1 via a byte-range routine (record (g) says refused) [R]. p/b1_memcmp1.cpp exits 0, "verified (2 functions)":
   extern "C" int memcmp(const void *a, const void *b = "a", size_t n = 1);
   int main() { char a[1] = {'a'}; int x = memcmp(a); int y = memcmp(a); CERASTES_CHECK(x == 0 && y == 0); return 0; }
   One LIT_1 for both calls (out/b1_memcmp1.cpp.vpr:372, :402, t := LIT_1()); the twin (x == 1) fails with check at line 9; the 4-byte
   form (= "abc", n = 4) is accepted the same way then hits the 150 s Silicon limit. Cause [R code, I mechanism]: encode.cpp:24866-24877
   runs byte_argument before the argument loop, outside any DefaultArgScope; byte_argument registers the literal at :21006 with
   default_arg_depth_ == 0; :24877 replaces ops[i] with the inner operand, which does not carry generated_default_arg, so the scope at
   :24947 never turns on. No wrong verdict found through it (vlibc's three byte-range routines return no pointer into a const void *
   parameter), but a fix that does not close its finding; it becomes Audit C1's B1 when such a routine exists (memchr). Fix option: read the
   flag before :24877, hold the scope around byte_argument, keep the flag for :24947 and :24995.
2. __has_embed formed by a paste [R]. e/em_has_paste.c exits 0, "verified (1 function)":
   #define H(x) __has_##x / #if H(embed)("x.bin") / char s[] = {97, 0}; / #else / char s[] = {98, 0}; / #endif / CERASTES_CHECK(s[0] == 97)
   With "nonexistent.bin" the other branch (out/em_has_paste_no.c.vpr:35, v_schar == 98); CAT(__has_, embed) the same. Cause:
   pp_scan.cpp:700 tests the written token only. What may rule the class out (the orchestrator's decision): one bit, not bytes; plain
   `#if __has_include("x.bin")` gives the same bit and has always been accepted (e/em_has_include.c, em_has_include_no.c), older than
   C1, no decision or question on it; `#ifdef __linux__` accepted too; record (h) names only #embed. Fix cost: a text scan cannot see every
   paste; a sound refusal must come from where the front end evaluates the operator, or from the macro tree.

## Your three questions
1. B1 closed? No (blocking 1). Refused with the (g) text: the predecessor's p/a4, a4b-a4g, k/q12.cpp, k/q13.cpp; a default of a default's
   callee (b1_nested.cpp); = "abc"[1] for an int parameter; (("abc")), &"abc"[1], static_cast forms; a macro default in conditional arms
   and a loop; a later redeclaration adding the default; strcmp redeclared with a default (b1_strlen.cpp). Refused earlier by another rule:
   a member function's default (M7), a block-scope redeclaration, a constexpr pointer global default, a default in a function pointer type
   (#949), a pure function called from code. A written literal beside a default stays accepted (tests/memory/lit_defarg_explicit.cpp: two
   LIT_ blocks, none for the unused default; encoder only).
2. B2 closed? Yes for #embed, no for __has_embed (blocking 2). #embed refused at the directive's line in every form tried (C and C++;
   <x.bin>; a macro file name; all four parameters, in a local array; %:embed; blanks and comments around #; three line-splice forms; a
   header under -I; a header included inside the braces; after a C++ raw string; before a #line). Refused by the front end instead:
   ??=embed (trigraphs off), #embed inside macro arguments. __has_embed refused in #if, #elif, C++, spliced. System headers: nothing decided.
3. The lent cap and the return asserts: no finding. A call is a Viper method call passing the amounts (requires none < amt < write and its
   acc rows); the cap and the liveness-only dividend only make the amount smaller. Mixed lends verify and twins fail (c/c3_mix.c;
   c3_mix_wrong.c postcondition; d3_lite_vac.c check; d3_keep_mut.c permission; c3_owns0.c permission). Return asserts mapped (c3_keep.c,
   k/t1.c "does not give back the share of the string literal"); k/s3.c verifies, k/u6.c mapped overflow; none exits 3. New rows are checks
   only (emit_marked_row, emit_assert, lower.cpp:5952, :20127; no inhale, assume or axiom added). Old Viper unchanged: string_memcpy_sites.c
   and string_memcmp_sites.c byte-identical between frozen-c1 and frozen-c1b; four lit_* programs differ (the two read: only return asserts
   and capped amounts).

## Should fix
1. Test gaps: no pin for a default argument on a byte-range routine, none for a pasted __has_embed.
2. Record (h) does not name __has_embed, though the code and lit_reject_has_embed.c refuse it.
3. [I, code only] Because of :24877, a byte-range routine's default argument also misses :24995's report at the call (0012 item 6).
## Notes
- c/c3_mix_vac.c (CERASTES_CHECK(0) after four two-range calls) hit the 200 s Silicon limit: fail closed, inconclusive alone.
- *"abc" = (char)120 (d/w10.c) now says "writes to a string literal".
- [I] After a callee keeps part of a literal's liveness while an equal literal is held beside it, the amount could again exceed that
  literal's chunk: a failure, not a wrong verdict; not run.
## Not read or run: cerastes --selftest, the VIR self-test, selftest_cases68.inc beyond comments, run_tests.py, lint_viper.py, format.sh;
edg-backend-c3-report-*.md did not exist (state file read); il-analyst-c3-report-1.md skimmed (its mutation claim not reproduced); k/t3,
t4, t5, g/v3, v6, v7, y4 not rerun; encoding.md; whether EDG accepts #embed in C++; heap_call with a default argument (read only); a
library header's macro expanding to __has_embed.
