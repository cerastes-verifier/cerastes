# auditor-e report 1 (M4.6 session 11): re-read of clauses (i) and (j), build c3e

## VERDICT: PASS WITH SHOULD-FIX. No blocking. Decided 08:50Z (started 08:34Z).

Audit D's B1, B2 and both "another cause" lines are refused on c3e. I found no other dress of the two causes that passes
with a difference, nothing that c3d refused and c3e lets through, and one over-refusal an ordinary program meets (S1, the
one the record already states for (j)).

Marks: [R] run or read this session, [I] inferred. "THROUGH" = the hook run (`--cerastes_verify_selftest=silicon_timeout`)
answers "Silicon did not finish within 0 seconds". Three-way values: frozen/c3e/cerastes-fe, gcc-16, clang-21 (`-std=c23`,
`-std=c++20`) with `static_assert(V == EXPECT)`. frozen/c3e SHA256SUMS: OK [R]. The working tree's five files are the same
as c3e-src [R, cmp]. Full `cerastes verify` runs used: 2 of 2. Scratch (nothing written in the repository, no state file):
/tmp/claude-1000/s/860142821605/scratchpad/ae/ (bin/tri.sh, bin/hook.sh, bin/gen.py, bin/gen2.py; probes p/ p2/ p3/ p4/;
results out.p.sorted.txt, out.p2.sorted.txt, out.p3.txt, out.p4.txt, all.txt, out.d.txt, out.t.txt). 238 probe files of
mine. No process of mine is running; no odd entry at the worktree's root.

## Blocking
None.

## Should fix

- **S1. (j) refuses the default of a string macro written after another name. Fail closed, an ordinary shape.**

      #define LEVEL 1
      #if LEVEL > 0 && !defined(LOG_FILE)      /* c3e: ambiguous_source_text at this line; c3d: through */
      ...
      #endif
      #ifndef LOG_FILE
      #define LOG_FILE "debug.log"             /* also refused when it is defined before the condition */
      #endif

  All three agree on every one [R: p/o01, o03 (`__STDC_VERSION__ >= 199901L && defined(BANNER)`), o04 (`__cplusplus`),
  o16, p2/o22 (`(LEVEL > 0) && ...`), o23]. Accepted [R]: the `defined`s first (`!defined(LOG_FILE) && LEVEL > 0`, o02),
  only `defined`s (o09, p2/o21), `#ifdef` (o08), `#elif !defined(BANNER)` (o17), a string macro beside (o10).
  It is the rule as record 0011 (j) states it ("`A && defined(LOG_PREFIX)` ... is refused (fail closed)"), so nothing is
  wrong against the record. But (f)'s operand rule met only macros that paste; (j)'s meets every macro that holds a
  string (`LOG_FILE`, `APP_NAME`, `extern "C"`, `__attribute__((visibility("default")))`, `deprecated("...")`).
  And the message does not say what passes: "the replacement list of the macro "LOG_FILE", which a condition reaches,
  holds a string literal in a condition (...): take it out of the condition" [R], where the string is in no condition.
  What I would do: at least name the way out in the message (write the `defined` tests first, or `#ifndef`). Narrowing
  the rule is the orchestrator's: **not determined** whether the operand can be exempted after another name; what
  settles it is (h)'s own question, whether a name before it on the line can open a call (`#define OPEN E(`), since then
  gcc and clang do expand the operand.

- **S2. Invariant 2: the exemption of a `defined` operand has no pin either way** [R: the 8 new tests read; I: no
  mutant run]. No test holds `defined(NAME)` of a macro that is a string: `source_strings_outside_conditions.c` never
  names `MESSAGE` in a condition, `source_macro_for_name_outside_ascii.c` has `defined(N)` with no string. A mutant that
  takes `site.line.names` for the roots of `reached_strings` (annotation_checks.cpp:5805) refuses every `#if
  defined(STRING_MACRO)` and passes every test; so does one that drops S1's refusal. One must-verify line
  (`#if defined(MESSAGE)`) and one must-fail test (`ONE && defined(MESSAGE)`) close it. Self-test only, as the
  implementer says: a raw string in a system list; also `#elif` and a universal character name for (i).

## Notes

- **N1. (i) is on the `#define`, in verified files only** [R: pp_scan.cpp:1062-1072, annotation_checks.cpp:2718-2721].
  A macro of such a name from anywhere else would still be missed by the lookups. Today there is no such place [R]: the
  driver takes `-I` only (verify_main.cpp:65, 274), a header found through `-I` and `<...>` is scanned (p2/r08, r09
  refused), `-D` of such a name is refused by the driver ("-D needs a macro name made of letters, digits and
  underscores"), and no `#define` in the platform include directories or `$W/include` has a name with a byte from 0x80
  or a backslash (grep). Not looked at: the vlibc include directories.
- **N2.** `internal/encoding.md` lists (i) and (j) before (g). The reached-list message reads "the replacement list ...
  holds a string literal in a condition": the cause's words were written for the line.

## The three items

**1. B1, B2, "another cause", and the same causes in another dress: all refused on c3e, or alike in all three** [R].
Audit D's 241 probes, c3d against c3e by the hook: 0 refusals lost, 25 new refusals (d1, d2, h01, h02, h12, r3 to r6, r8, u2 to
u5, u7, o41, x1, x2), 5 with one more error: the implementer's "30 differ, 0 lost" reproduced. Mine (238 files): every
probe where the three differ is refused on c3e but one of another cause (below); none refused on c3d passes on c3e.
- *Quotes and comments* (p/q01 to q38, p2/r01 to r04, p3/s01, s05, s07, p4/): character literals `'"'`, `'('`, `L')'`,
  `'\''`, `'\\'`, `u8'"'`, `x'('`, `'"("'`, `'//'`, `'/*'`; digit separators `1'0`, `0x1'f`, `1'a'b` (`1.'0` and `1e+'0`
  are front end errors #2629), `1'.0`, `1e'+0`; quotes in a block comment over two lines, in a line comment; a splice
  in a literal and one that forms `/*`; the same in a replacement list. Raw strings: `R\`+newline+`"`, `LR`, `u8R"x(`,
  under `%:if`, `#i\`+newline+`f`, `# /* c */ if`, `#elif`; in a `-D` list, two levels down, as `E(C)`, as `C()`, over
  two lines in a list, in a header (quoted, and angle through `-I`), on a header's condition, after push and pop, behind
  a digit separator (`0'1 R"(")" + 0'1`), after and before a comment over two lines. Each raw-string form was THROUGH on
  c3d but two (q26: an error in all three; q31: `annotation_macro_changed`, an older refusal).
- By reading [R]: with no string token on the line or in a reached list of the program, `pp_defined_uses`
  (pp_scan.cpp:2309-2454) reads a quote only as a character literal, with the compilers' pp-number rule (:2383); an
  unterminated literal is an older refusal (:1182-1184); cerastes verifies c23 and c++20 only (every other `--std` refused,
  run), so both modes have digit separators and `u8'x'`.
- *Names* (p/u01 to u30, p2/r05 to r11, x01 to x16, p3/s02 to s10): `$` names are found (u03 refused, u02 alike);
  `\u0024` and `\U000000e9` (older rule); a name through `push_macro` (u10, u11, u29); defined after the condition (u12,
  refused, all agree, as on c3d); a header read twice (u13); predefined and redefined, with and without `#undef`
  (`annotation_macro_changed`, older); `-D` and redefined (u16, u17); a name outside ASCII under `%:define`,
  `#def\`+newline+`ine`, with comments, as first character, spliced, in a header, in a call's arguments (s10), as a
  parameter; a line marker to a system path (`line_directive_in_verify`, older). A name outside ASCII that is no
  macro's (`defined(HASé)` with only `HAS` defined, `#ifdef`, `#elifdef`, `#undef HASé`, 16 forms): all three agree.

**2. Nothing let through** [R]. 0 of Audit D's 241 and 0 of my 238. Of the 151 tests and doc examples (`.c`, `.cpp`)
that hold an `#if` or `#elif`, 4 differ between c3d and c3e, each a new must-fail test of this change. By reading: the
diff adds one map entry a line (`evaluated`, first cause kept, every entry reported), two `report_once` calls, two
hazard lists and one flag; no existing refusal's condition changes; `raw_string_prefix` only moves.

**3. Over-refusal**: S1. Otherwise none an ordinary program meets [R]: quotes in comments on a condition, `'A' == 65
&& '"' == 34`, `defined(__FILE__)`, `defined(PRId64)` before or after another name (system list), names outside ASCII in
lists, strings and comments (o05 to o15, o20) answer as on c3d. (i) refuses any `#define HASé` and `#define ID(é)`,
used or not: rare.

## Another cause (one line, no verdict)
- `#if SECOND(1''0, 1) + SECOND(1''0, 0)`: gcc-16 refuses the file, clang and the front end accept it and agree;
  THROUGH on c3d and c3e [R, p4/t02].

## Reproduced, and not
- Reproduced [R]: c3e's checksums; driver self-test "961 checks passed" (`cerastes --selftest` from the scratch
  directory); Audit D's probes (30 differ, 0 lost); B1, B2 and both "another cause" lines refused; the implementer's
  note 1 (`#if !defined(LOG_PREFIX)` accepted, after another name refused); 7 new tests by the hook in each of their
  modes answer as their headers say (5 rejected at the named line, 2 reach Silicon);
  `source_system_condition_string.c` by a full run with the fixture: rejected at L8; `source_strings_outside_conditions.c`
  by a full run (c23): "verified (1 function ...)".
- Not run: Audits A to C's 1469 probes, the 517-file sweep, the 1339 hook runs, the system-header files, format,
  run_tests.py, check.sh, lint, docs, the must-verify tests' `native-ok`, `source_macro_for_name_outside_ascii.c` in full.
- Not read: the page, the plan, decision 0074.
