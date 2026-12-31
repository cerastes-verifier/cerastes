# Audit N (names on which GCC's and Clang's headers or -O differ): NOT APPROVED as it stands. One blocking finding, fixed by six names in a list. No refusal of the base lost, no wrong program accepted that the base refuses, no way to the prover with a finding kept back.
Read: S/n.diff (sources in full; scripts and tests in part), binary S/frozen/n2, the rule S/orch/0011-6-new.md of 10:15. Programs: S/audit-N/.

## Findings
1. **BLOCKING: ordinary CPUID code is refused where the compilers agree, and the rule does not say so.** S/audit-N/f/a1_sse42.c and .cpp: `(ecx & bit_SSE4_2) != 0u` behind <cpuid.h>.
   n2: config_macro_read at `bit_SSE4_2`, `bit_AES` (exit 2). Base: verified (prover, C and C++). gcc-16, gcc-15, clang-21, -O0 and -O2: same value and type (a2_values.c, run, exit 0).
   Cause: clang writes six names through names of its own that are listed (`#define bit_SSE4_2 bit_SSE42 /* for gcc compat */`); gcc writes `(1 << 20)`. The six: bit_SSE4_1, bit_SSE4_2, bit_AES, bit_PCLMUL, bit_FXSAVE, bit_CMPXCHG8B.
   gcc defines no other name for these bits, so a portable program has no accepted spelling. Fix: add the six to kPlatformAliases (n-wt/src/backend/config_macros.cpp:267), to the rule's "Not refused though they reach" list and the self-test, with one verified test and its wrong twin.
2. Not blocking, the owner's to know (2154 (a) decided it): a value test whose answer is one everywhere is refused: `#if __cpp_constexpr >= 201603L`, `__cpp_static_assert >= 201411L`, `__cpp_structured_bindings >= 201606L`
   (ord/e17, e18, d04). Base accepts (e17 verified with the prover); g++-16, g++-15, clang++-21 over both libraries take the same arm. This is the usual form of the test. Possible later: accept `NAME >= literal` where every measured value gives one answer.
3. Not blocking, refused though the compilers agree and missing from the rule's list of those: a fallback for an -O name with no header read (`#ifndef htons` / `#define htons(x) ...`, g/b19_tooslow.c; base verified). includes_file() with optimized_macro_header() could excuse it.
4. Not blocking, order: a call of an -O name seen only after expansion, and a formed name, go to late_errors (verify_main.cpp:1093-1153), so they come BEFORE record 0083 item 10's comparison and hide its error.
   k/header_name_build_own_vlibc_abs_sw.cpp (also _in_namespace_sw, _forwarder_arm_sw): base verifier_header_name, n2 config_macro_read. Still refused, exit 2. Fix the sentence, or keep these back too.
5. Notes, code: annotation_checks.h:107 "A name that -O defines is refused in every replacement list" is false (`#define U toupper` with `#ifdef U` is accepted, g/b03; the rule says so too). has_other_spelling() in config_macro_program_reads is implied by headers_use_spelling() (82 of the 419): left from the cut;
   the list of 419 now serves stdlib_macros.py and the self-test only. The message for the six __cpp_* names does not say that `#ifdef` is accepted. n.diff holds no test of the presence rule (invariant 2): the test-mutator's files appeared in n-wt at 10:27, not read. No doc page in the diff.

## Sentences of the rule that are not true of this build
- "Order. What these three groups refuse is kept back and reported behind every other refusal": see 4.
- "Cost: 7 ms for <cerastes.h> alone": measured 165 ms base, 207 ms n2 of processor time (15 runs, twice), about 30 ms by the clock, on a loaded machine. Ten headers: too noisy here to say.
- "Flips: none (27,180 runs over libstdc++ ...)": that run was n1 and had one (the tgmath test); after the change of order it was not run whole. The libc++ figure is C++ only.
- "Refused through a listed name, and left so": the list lacks finding 1's six, `M_PIf32` and its 64 kin (C++), `issignaling`, `iseqsig`, `iscanonical`, `stdc_trailing_zeros` and the four `stdc_first_*` (C). Whole list: S/audit-N/reach.txt.
- "Refused though the compilers agree: `#ifndef static_assert`, `thread_local`": behind <assert.h> and <threads.h> they do not agree in C23 (clang defines each, gcc neither); they agree where the header was not read.
- "1,246 names that are refused wherever they are read": 7 of them are not (six in presence tests, `__cpp_concepts` in conditions). The other counts are right (3,374 = 998 + 2,376; 19; 64 with 14 public; 2,440; 82; 19 bodies).

## What held
- Lost refusals: 950 tests drawn at random (700 negative), base against n2 by the hook, whole output: one differs, the new config_differ_atomic_char8.c. The written groups are scanned as before.
- Presence, 27 programs: `defined` in a macro or a -D, a value beside the presence on one line, splices, digraphs, a macro argument, a program's header: refused. -U, -D and #undef of these names, `#elifdef`, a UCN, an open quote: refused by the base too. The three compilers define all six under 12 flag sets; no installed header defines or undefines one.
- Kept findings: two in one file, a header of the program, C and C++, --keep-vpr, standard error discarded: exit 2, no "verified", no .vpr. `#line` is refused earlier. Every return between the back end and run_pipeline is non-zero; run_pipeline tests `refusal` first.
- Everyday programs: session 2's 100: 82 accepted by both, none newly refused (its C++ ones over libc++ too). 72 of my own: 11 newly refused. Compilers differ on the name: `#ifndef static_assert`, `#ifdef _mm_slli_si128`, `_MM_FLUSH_ZERO_ON`, `__cpp_rvalue_reference`.
  The front end alone: `__cpp_coroutines`. They agree on the answer: finding 1, three of finding 2, `!defined(thread_local)` with no header, an own `bit_DS` (stated).
- Names: 20 drawn from each of I everywhere, I in conditions and O, all 19 of F, 15 of one language: 564 runs in C and C++. All as the table says but 16, which are syntax errors of my own program on the base too.
- Reproduced: table --check, self-test 5835, three prover runs of the new tests (verified, postcondition error, verified).

## Not looked at
stdlib_macros.py was not run (its figure of 51 s not checked) and its code and self-tests were not read closely; the libc++ wide run, check.sh, mutants; the 52 new tests one by one; gcc on other platforms.

# Re-read of the repair (S/n-fix.diff, S/frozen/n3): APPROVED WITH FINDINGS, on condition that the text states finding A as open. No wrong program that the base refuses is accepted.
1. Finding 1 is closed: f/a1_sse42.c, .cpp, a5_ifdef_sse42.c and each of the six alone are accepted; a wrong value fails in the prover. Finding 5's code notes are closed (header sentence, redundant filter, message with `#ifdef`). Self-test 5849; test_stdlib_macros 35 OK (the count of 19 is in the tree).
2. **A. Newly accepted against n2 and wrong for gcc; the base verifies it too (older, contrived):** the program takes the alias's target away, then tests the alias. r2/a5_undef_only.c, .cpp: `#undef bit_SSE42`, `#if bit_SSE4_2`, claim 0: n3 and base verified;
   gcc-16 and gcc-15 return 1, clang-21 returns 0, at -O0 and -O2. The same from a header of the program (r2/a18_header.cpp, `bit_FXSR`) and without `#undef`: `#pragma push_macro("bit_SSE42")` before <cpuid.h>, `pop_macro` after it (r2/a19_pop.c).
   The older aliases do not have it: `#undef __CLANG_ATOMIC_INT_LOCK_FREE` and its kin are refused by the base (annotation_macro_changed). Smallest step: a line under "Not closed, stated". A code fix must cover both forms: no excuse for an alias whose target the program names in an `#undef` or a push_macro/pop_macro.
3. Held (C, some in C++): the target defined anew after the header, in the file or in a header of the program: program_macro_in_system_file, base too. Defined before the header, or -Dbit_SSE42=7, -Dbit_SSE4_2=7: the header's value stands in all, the claim of 7 fails. -Dbit_SSE4_2=bit_SSE42, an own `#define bit_SSE4_2 bit_SSE42`,
   an enumerator or a pasted constant called like the target: refused. `sizeof` of the stringified name: refused by the base.
4. Text, still not true:
   - "(no value, type or spelling differs)" now stands before the six, whose spelling does differ (`(1 << 20)`).
   - "Order ... behind record 0084's deferred refusals ... keeps its message": an `-O` call seen after expansion and a formed name are reported WITH those, before record 0083 item 10's comparison: k/*_sw.cpp still change from verifier_header_name to config_macro_read.
   - "Flips: none (27,180 runs over libstdc++ ...)": that run was n1 and had one, since fixed; not run whole again.
   - "1,246 names that are refused wherever they are read": seven are not. The other sentences I had listed are right now.
