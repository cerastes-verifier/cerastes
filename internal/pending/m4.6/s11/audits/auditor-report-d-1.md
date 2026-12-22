# auditor-d report 1 (M4.6 session 11): re-read of clause (h), build c3d

## VERDICT: BLOCKING. Two shapes of N1's own cause still verify on c3d. Decided 07:57Z (started 07:42Z).

Clause (h) closes all 17 of N1's forms, lets nothing through that c3c refused, and refuses no ordinary condition I tried. But a
`defined` in a macro's argument still reaches Silicon through two forms the build accepts, and each one was reported "verified"
by a full run of frozen/c3d with `ensures r == 1` while gcc-16 and clang-21 build `f() = 2`.

Marks: [R] run or read this session, [I] inferred. "THROUGH" = the hook run (`--cerastes_verify_selftest=silicon_timeout`)
answers "Silicon did not finish within 0 seconds". Three-way values: frozen/c3d/cerastes-fe, gcc-16, clang-21 (`-std=c23`,
`-std=c++20`) with `static_assert(V == EXPECT)`. frozen/c3d SHA256SUMS: OK [R]. Full `cerastes verify` runs used: 2 of 2.
Scratch: /tmp/claude-1000/s/860142821605/scratchpad/ad/ (bin/tri.sh, bin/gen.py, bin/gen2.py; probes h/ h2/ h3/ h4/ full/;
results out.h.txt, out.h2.txt, out.o.txt, out.n1.txt). 285 probe files in all. Nothing written in the repository; no state
file (I may not write under $S); no process of mine is running.

## Blocking

**B1. A raw string literal before the call hides the `defined` from (h)'s reader. C++20 only. Unsound.**

    #define FOO BAR
    #define E(x) x
    #define SECOND(a, b) b
    #if SECOND(R"(")", E(defined FOO))     /* front end 1; gcc, clang 2 */

- Full run [R]: /tmp/claude-1000/s/860142821605/scratchpad/ad/full/d1_defined_behind_raw_string.cpp: c3d "verified (1
  function ...)"; g++-16 and clang++-21 build `f() = 2` (clang warns `-Wexpansion-to-defined`, gcc is silent).
- Cause [R]: `pp_defined_uses` reads every `"` with `quoted_end` (c3d-src/src/backend/pp_scan.cpp:2384-2389) and has no raw
  string reading; the main scan has one (pp_scan.cpp:899-937). `R"(")"` is read as the string `"("`, a `)`, and a string that
  runs to the end of the line, so the list has no `defined`, no call and balanced parentheses.
- Variants, each front end 1, gcc 2, clang 2, c3d THROUGH [R, h/h01, h02, h2/r3 to r8]: a delimiter (`R"x(")x"`), `u8R`, two
  raw strings around the call, the call in a replacement list (`#define C SECOND(R"(")", E(defined FOO))` / `#if C`, also
  after `1 &&`), a name that reaches a `defined` (`SECOND(R"(")", E(HAS))`). In C the same text is an error in all three.
- Fix (fail closed): in C++ a `"` right after `R`, `LR`, `uR`, `UR` or `u8R` in a condition's line or a list it reaches refuses
  the condition, whatever the reader then sees (it cannot see the `defined`); or read the raw string as the main scan does.
  One must-fail test.

**B2. A macro whose name holds a character outside ASCII is not found by (h)'s reach. C23 and C++20. Unsound.**

    #define FOO BAR
    #define E(x) x
    #define HASé defined FOO
    #if E(HASé)                            /* front end 1; gcc, clang 2 */

- Full run [R]: /tmp/claude-1000/s/860142821605/scratchpad/ad/full/d2_defined_utf8_macro.c: c3d "verified (1 function ...)";
  gcc-16 and clang-21 build `f() = 2`.
- Cause [R]: the IL names the macro `HAS\u00e9` and writes its text the same way (`cerastes-fe --il_display`: `name: "HAS\\u00e9"`,
  `text: "#define HAS\\u00e9 defined FOO"`; the reader's own note says so, pp_scan.cpp:1556-1559). The names (h) takes from
  the file are its bytes, so `macros.find` fails in `pp_reached_macros` (annotation_checks.cpp:2361-2380) for a root and for
  `reaches_defined` (:5622); in a list's text the name is cut at the backslash (`HAS`, `u00e9`) for `in_argument` and `raw_body`.
- Variants, each front end 1, gcc 2, clang 2, c3d THROUGH [R, h/h12, h2/u2, u3, u4, u7]: the macro as the line's root
  (`#define Cé E(defined FOO)` / `#if Cé`), in a list's argument (`#define C E(HASé)`), in a chain (`#define C2 Cé`),
  `E(Dé FOO)` with `#define Dé defined`. Refused already: the same names written as `\u00e9` (older rule), `Eé(defined FOO)`
  and `E$(...)` (the parenthesis is read), a `-D` of such a name (the driver).
- Fix (fail closed): a condition whose line, or a list it reaches, holds a byte from 0x80 outside a literal is refused; a
  list whose text holds a `\u`/`\U` name ends the reach with a refusal, not with "not a macro". It also closes the two
  "other cause" lines below. One must-fail test.

## Should fix

- **S1. Invariant 2: branches of (h) with no must-fail C test** [R, the working tree at 07:54Z: 5 must-fail and 2 must-verify
  tests name (h)]: a name in a call's parentheses that reaches a `defined` (`E(HAS)`, the `std::any_of` of
  annotation_checks.cpp:5661); the unbalanced list (`#define OPEN E(`, `defined && !balanced`, :5660); a `(` after a `)`
  (`ID(E)(defined FOO)`); a `-D` macro; C's `not (defined A)`. The self-test cases exercise `pp_defined_uses` alone, never
  `refused_defined` or `reaches_defined`, and hold no raw string and no name outside ASCII. Deleting either clause of :5660-5665
  would pass every test I found [I: read, no mutant run]. My probes for them: h/h20, h24, h31, h38, h41, h51, audits/c/d/open, idcall, dmac_arg.
- **S2. Record 0011 item 4 (h) against the code** (all fail closed) [R]: the record says a parenthesis "opened right after
  another name or a `)`"; the code also counts a number, a literal, `]`, `}` and `\`. It does not say that a `defined` followed
  by something else than a name, `(name)` or the list's end refuses, nor that in C the `<iso646.h>` words are names.

## The three items

**1. N1's 17 forms: all refused on c3d** [R, out.n1.txt: audits/c/d/, f/glibc_pre.c, full/n1_*, and h/h22 for `-DFOO=BAR`].
`E(defined FOO)`, `E(defined(FOO))`, nested, `!E(!...)`, `&& 1`, variadic, two parameters, `#elif`, `-DFOO=BAR`, the call in a
list, `OPEN`, `ID(E)(...)`, `G` for `E`, `D` for `defined`, the system macro's argument, C++ `E(not defined FOO)`, the keyword
form: each `ambiguous_source_text`. Still THROUGH and alike in all three: after.c, group.c, obj_then.c, alt_not.cpp.
Further forms of the same cause, refused [R, h/, h4/]: a splice or a comment (one line or two) or a form feed between the name
and `(`; a splice in `defined FOO`; a list written over two lines by a splice or a comment; a comment over two lines on the
`#if` line before the call or the macro; `%:if`, `# /* c */ if`, `#\`+`if`, `#i\`+`f`, `#el\`+`if`, `#if/**/C`, `#if(C)`; a
header's macro and a header's condition; `-D` of the list, of `HAS`, of `E(x)`; `#undef` and redefinition before and after;
`$` in names; `APPLY(E, Y)`; a parameter as the callee; a two-level reach; a string, a character literal `'"'`, a digit
separator and `/ /**/ /` before the call. Accepted and alike in all three [R]: `#define D defined` with `W(x) D x`, `D (FOO)`,
`DD(1 &&) FOO`, `DFN() FOO`; `D(x) defined x` through `C D(FOO)`, `D2(FOO)`, `D(E(FOO))`; C++ `E(1) and (defined FOO)`.
Only B1 and B2 pass with a difference.

**2. Nothing let through** [R]. Of the 285 probes none is refused on c3c and THROUGH on c3d. By reading: the diff adds two
`report_once` calls, one field and one function; no existing refusal's condition changes, and `macros.at` in `reaches_defined`
only meets names `pp_reached_macros` found.

**3. Over-refusal: none an ordinary condition meets** [R, out.o.txt, 41 conditions, most in C and C++]. Include guards,
`defined X && X > 3`, `!defined(A) || (defined(B) && !defined(C))`, `HAS_X` (also nested in a second macro), `#elif` chains,
conditions over four lines, `__STDC_VERSION__`, `__cplusplus`, `_WIN32`, `__GLIBC_PREREQ(2, 17)`, `UINT64_MAX`, `INT_MAX`,
`NDEBUG`, `-DDEBUG=2`, `_POSIX_C_SOURCE`, `MAX(A, 3) && defined(A)`, `DEFINED(x)` wrappers, C++ operator words: c3d answers as
c3c on every one but the `<iso646.h>` form below (two `__GNUC__` conditions are `config_macro_read` on both, an older rule).
New refusals where all three agree, each rare [R]: C with `<iso646.h>` and `not (defined(A)) and
(defined(B))` (the implementer's deviation 3; `not defined(A) and defined(B)` passes); `__VA_OPT__(defined FOO)`; a call with
`defined` in an `#elif` of a skipped group; `E(defined FOO)` with `FOO` not a macro.

## Another cause (one line each, no verdict; both THROUGH on c3c and c3d by the hook, no full run, base not tried)
- `#define HASé 5` / `#if defined(HASé)` (and `defined HASé`): the front end answers 0, gcc and clang 1; `#ifdef HASé` and
  `#if HASé > 3` agree [R, h3/x1, x2, h/o41, u/a.c b.c c.c]. A plain condition, no macro call.
- A paste reached through a macro with such a name (`#define Pé CAT(u, 'a')` / `#if Pé - 98 > 0`): front end 2, natives 1;
  clause (f) does not find the macro [R, h2/u5].

## Reproduced, and not
- Reproduced [R]: the README's checksums; "N1 is refused"; Audit C's `d/` probes refused where the natives differ and accepted
  where they agree; the implementer's 11 "simple" shapes (7 tried, all alike); 5 of (h)'s 7 tests answer as their headers say
  on c3d by the hook.
- Not run: the two system-fixture tests (the fixture hook and the timeout hook do not combine, and I had no full run left), the
  driver self-test (936), format, the 484 hook runs, the 823-run sweep, the item 2 probe, run_tests.py, check.sh, lint, docs.
- Not read: the page; the plan.
