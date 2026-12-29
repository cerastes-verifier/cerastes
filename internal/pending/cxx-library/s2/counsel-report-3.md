# Counsel, report 3 (Opus): what lands of rule (6)
PROCEED AFTER THE CHANGES. Questions 2, 3, 4 answered; 1 is advice, its decision is the owner's (tonight). Nothing of (6) lands tonight.
W, S as in the brief. No build, test or prover run was made.

## 1. Which option: (a), with five changes. Unsound today and older; what (a) builds only refuses more. The owner's to decide.
(a) is, almost word for word, option (b) of his own question 2154 ("as (a) without the rule for pasting: (2) is stated too"). The names
part is already covered by his answers to 2040 and 2154. New for him: the paste rule is dropped, and it is not this session.
1. **Keep the -O names' conditions and own-entity rules (O (a), (b)); drop only O (c).** The brief reads as if all of (3) goes. X3's ex2.c
   (`#if` over `defined(toupper)`: a -O2 binary reads index 4 of int[4]) and co6.c are the wrong programs nearest to a normal build, both
   compilers, and use no paste analysis. Keep the #define/#undef rule for the 82 names too (rb5.c: a VALUE differs). H's report agrees.
2. **`#ifdef`, `#ifndef`, `defined` accepted for the names that every reading defines:** the rows of kind 2 (constexpr, deduction_guides,
   nontype_template_args, static_assert, structured_bindings, unicode_characters; concepts already). Not for kind 1a. `#if` on the value
   stays refused, also where every value takes the same arm (`#if __cpp_structured_bindings >= 201606L`): a cost to name on the page.
3. **The reduced build is a new build:** never compiled or run by itself. Before it lands: --selftest, the 52 tests, the wide run and flips
   for BOTH libraries (x9's default run stopped at half, libc++ never ran), the positive config programs with the prover (not run on x8,
   x9), run_selftests, one audit of the whole reduced diff with X7's 86 everyday programs as a table, then a full check (joint with part S).
4. **A limit:** one audit, one repair. If it is not approved then, it goes to the comparison session and part S goes on: M5 waits for part S.
5. `enum { bit_DE = 1 }` without <cpuid.h> stays refused and stated.
**Not (b):** a fourth round on a rule with 22 of 86 ordinary programs refused; each audit found another shape, and its wrong programs are
contrived. **Not (c):** leaves `#if __cpp_constexpr >= 202002L` and `#ifdef toupper` verifying the wrong arm for no gain; and the
comparison needs gcc's headers installed, so a machine without them needs the table anyway. **Not (d):** puts an open-ended
spike before part S on M5's path; its result would not change that the table lands. The spike is the first step of the comparison session.

### The comparison as written down does not work yet (m8.md 1208, and the brief's version). Correct the note.
- **One reading with gcc's macros is not enough.** 11 of the 19 `__cpp_*` rows differ for clang alone (names-cpp.tsv: static_assert,
  structured_bindings, deduction_guides, pack_indexing ...): the front end agrees with g++ there. A reading with clang's predefinitions is
  needed too, and __OPTIMIZE__ for each.
- **"Literals compared by value and type" (m8.md) refuses ordinary code:** DBL_MIN is `2.2250738585072014e-308` for clang and
  `((double)2.22507385850720138309023271733240406e-308L)` for gcc (I preprocessed it): other tokens, not another literal.
- **"A token of a listed macro's own expansion does not count" (the brief) is unsound if "listed" is the whole table:** it hides bit_PKU (4, 8)
  and _MM_ROUND_MASK, question 2040 itself. Only macros measured equal in value and type (the spelling list) may be passed over.
- Preprocessed text does not say which macro a token came from; that needs the invocation records of each reading. And `__has_builtin`
  and kin are answered by the front end, not by a macro, so gcc's headers may take arms that gcc does not.
- In its favour: the readings are preprocessing only, so gcc's <xmmintrin.h> need not parse. The front end has an option to read
  predefined macros from a file (`use_predefined_macro_file`, cmd_line.c 2562, macro.c 13469); not checked whether our configuration can use it.
- Spike's exit: (i) four readings of 20 headers preprocess; (ii) provenance by macro is available; (iii) the 86 everyday programs pass and
  X3's, X6's, X7's wrong ones are refused. If (ii) needs an EDG change: the owner's.

## 2. The page: NOT complete (verifying.adoc 1746 to 1760 and 2243). No soundness content in the change; settled: fix in tonight's documents.
Blocking for the close, each is a wrong program that verifies and that the page does not name:
- **Names that -O makes macros** (`toupper`, `tolower`, `htons`, `ntohl`, `gettext`): `#ifdef toupper`, and a local variable or function
  pointer of that name that is called. Lines 198 to 201 name only `<locale.h>`. Both compilers.
- **The program's own #define or #undef of a limit after its header** (`#undef INT_MAX`: gcc's UINT_MAX changes, clang's does not). The
  sentence on "a reserved name ... before a system header" does not cover it.
- **An ordinary name that one compiler has after fewer headers** (`#ifdef INT32_MAX` behind `<stdatomic.h>` alone), in C too. The text has
  only the C++ library's case (LC_ALL).
Should fix:
- 2243 says "in a program that GCC builds". `__cpp_constexpr` is 201907 here and 202002 in both compilers: say that the arm verified can be
  one that neither compiler builds, and that some `__cpp_*` are missing here, not only different.
- Add an ordinary example beside `_SIZE_T_DEFINED`: `#ifdef static_assert` behind `<assert.h>`, `#ifdef FLT_ROUNDS`.
- A string or a paste of such a macro; and name a GNU mode in this list (1569 names it for something else).
Also stale tonight: record 0011 (6) "Open until this session's third commit"; handoff §8 "None is open from the C++ library row"; handoff 175
and 197 lack the -O names; status and plan.md 215 say session 2 is done without the open part. orch/page6.py must not be used.

## 3. The question for the owner (2157), ready to send
> **2157. The macros on which GCC and Clang differ (your answers to 2040 and 2154): this session does not close it. How do we go on?**
> **Unsound, older, in `main` today, C and C++; nothing got worse.** You answered (a) to both: this session closes it. It was built three
> times and no audit approved it, so none of it is in tonight's tree.
> *Three kinds.* (1) A name that only one compiler defines, or with another value: `#if __cpp_constexpr >= 202002L` verifies the arm that
> neither compiler builds. (2) The same value written otherwise: `INT_MAX` is 0x7fffffff for GCC and 2147483647 for Clang; only a program that
> pastes it with `##` sees that. (3) Names that `-O2` makes macros: `#ifdef toupper`.
> *What went wrong.* The rule for pasting. It refuses ordinary programs: 22 of 86 everyday ones that work today were refused, nearly all by
> it, for example an `assert` over a macro that pastes a field's name. The audits still found programs it misses, all contrived.
> In the rule for the names the last audit found no wrong program beyond a contrived one that is stated (an own `kill_dependency` in C++).
> **(a)** Session 3 begins with the names: (1), and (3) in `#ifdef` and for your own function or variable of that name. The rule for pasting is dropped;
> pasting `INT_MAX` stays open and on the page. A session of its own then closes the rest by reading the program as each compiler does and comparing,
> beside M5 and before S10. You may meet: `#if __cpp_structured_bindings >= 201606L` or `#ifndef static_assert` in your files is refused.
> This is option (b) of 2154.
> **(b)** Session 3 finishes the whole rule, pasting too: a fourth round, ordinary programs with a table of limits or a logging macro may
> stay refused, and M5 waits longer.
> **(c)** Nothing by name; the comparison session closes all three. Until then all three stay open. Whether that comparison can be built is not tried yet.
> **Recommended: (a).** Until you answer, all three stay as they are and are on the page; tonight's check is not affected.

Send it tonight. Silence is not an answer to "stays open": after 15 minutes the close logs it as OPEN in handoff §8, with (a) as the default
session 3 starts from (its code only refuses more, and 2040 and 2154 cover it). Do not log 2040 or 2154 as done.

## 4. Where the comparison session belongs. No soundness content; proposed, the owner's word through 2157.
- **It does not need S10, and S10 is not toolchain work:** plan.md 196 and 232: S10 is the Security evaluation, the last row of M4. No row
  "reference toolchain" exists in plan.md or the notes. Correct the brief's phrase wherever it went into the documents.
- Place: **session 5 of the C++ library row** (plan.md 215 estimates 4, likely 5), a lane beside M5, after session 4 (same files:
  verify_main.cpp, two_readings.cpp), **closed before S10 begins**; else S10 spends itself on a known hole.
- M5 does not wait for it. It needs a planning session: new semantics, a record, the advisor's read. Move the note from m8.md to
  internal/notes/cxx-library.md with the corrections of section 1; plan.md 215 gets one sentence.

## Checked
Read: 0011-6-final.md, X3, X6, X7, H's report 1, G's report (end), 2040, 2153, 2154, 2156, page passages, m8.md 1208, plan.md 180 to 260, the row's plan §3,
record 0011 (6), 0083 item 10, names-cpp.tsv, spelling.tsv, ex2.c, co6.c, rb5.c. Ran: gcc-16 and clang-21 -E on four macros.
From the brief or reports, unverified: the 22 of 86, that main accepts every wrong program, that the names part is separable (H: "my reading, not run").
## Needs
Nothing for tonight. For session 3: the runs of 1.3.
