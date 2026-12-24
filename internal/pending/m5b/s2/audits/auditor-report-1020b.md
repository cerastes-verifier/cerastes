# Audit 1020, second read (soundness-auditor): the repair only

Audited: worktree m5b-q1020 (EDG pin 602e10f496), build/cerastes of 15:03 local (20:03Z), which is not older than any
source file under src/ (two_readings.cpp and verify_main.cpp are 15:03 too). Fork commits 57b3da70b7 and 602e10f496 read.
Probes: /tmp/claude-1000/s/459125290560/scratchpad/audit-1020b/p/ ; helpers gen.py, an.py, hk.sh there; rd.sh of the first
audit. "accepted" = the no-prover hook printed "Silicon did not finish within 0 seconds". One real Silicon run in all (o1.c).

**Verdict: the repair holds on every attack tried. No blocking finding. Five notes.**

## Blocking
None.

## (a) Is the text of the two hidden runs the front end's token list?  Held on all probes.
- 36034 lines, C and C++ each (p/br.c, p/br.cpp; an2.py splits each output line at white space and wants exactly the
  two inputs): 43 spellings squared, `..` and `##` among them as two tokens each (names with UTF-8, a universal character name, `$`,
  prefixes `L` `u8` `R`, pp-numbers `1.` `.5` `0x1e` `0x1p` `1'0`, 24 punctuators and digraphs, string and character
  literals) through 22 joints: two expansions, an expansion then source text, source text then an expansion, an empty
  function-like expansion between two tokens (in source, in an argument, between two expansions), text beside a parameter
  in a replacement list (both sides), nested and two-level expansions, a function-like name that an object-like macro
  gives, three `__VA_OPT__`/`__VA_ARGS__` shapes, a comment between two parameters in a definition, a comment in an
  argument, a comment after an expansion, a deferred invocation. **No pair printed without white space** (0 glued).
- The other direction, a blank inside one pasted token: none (p/m1.c, p/m1.cpp, p/i1.c): `a##b##c` with an empty middle,
  `a##__VA_ARGS__`, `a##__VA_OPT__(x)`, `__VA_OPT__(a)##x`, `%:%:`, two-level pastes, a paste whose operand is a painted
  (inert) macro name, on both sides: each prints as one name.
- Splices inside a name and between tokens, an invocation over two and three lines, a function-like name at a line's end
  with its `(` on the next, a `#pragma` and an `#include` (file without a final newline) between the lines, a `#define`
  between: every boundary shown, no two lines joined into one token (p/m1.c lines 10-12, p/h1.c).
- Raw strings in arguments with a splice, a trigraph, a newline, tabs, doubled blanks: printed byte for byte (p/r1.cpp).
  Trigraphs are off in both modes (warning #1406).
- A system header's joints are separated like the program's (p/h1.c with p/sys/j.h).
- Text beside `#x` (`L#x`, `u8#x`, `R#x`, `1#x`): separated (p/s1.c, p/s1.cpp).
- tokenize against the front end: I found no token of the front end that tokenize cuts in two. C mode has no raw strings
  in the front end (the paste `R ## "(c)"` is error #1665 there), as tokenize assumes. `<:` ## `:` in C++ gives no
  diagnostic in a preprocess run and prints `<::`, which reads again as `<` `::`; gcc and clang refuse that paste.
  Whether the compile run refuses it too: not run (with the driver's command line the preprocess run gives #1665 as an
  error for the other invalid pastes of p/m1.c, and none for this one).
- The first audit's programs, rebuilt by the painted-name joint (p/i1.c) and the line-join joint (p/h1.c): no route.
- Reproduced refusals: j1.c, j1.cpp, j3.c (annotation_changes_program, `sizeofé` against `sizeof é`), e40.c, e08.c, h2.c,
  h3.cpp, and the tests two_readings_utf8_boundary.c/.cpp/_mirror.c, two_readings_hash_line_inside.c,
  two_readings_define_static_assert.c and _c11.c; two_readings_utf8_names.c accepted.

## (b) Can the option be missing without an error?  No route found.
- verify_main.cpp:926-929 puts `--separate_pp_tokens` into every `--cerastes_preprocess` child, whatever the command line;
  the children are the running executable. The option has no negative form; a front end without it gives a command-line
  error, which the driver ends as exit 3 (two_readings.cpp:1136-1150; read, not run).
- `cerastes verify` refuses `--separate_pp_tokens`, `--no_token_separators_in_pp_output`, `--old_c`, `-K`, `--microsoft`,
  `-E`, `-P`, `--no_line_commands` ("not supported"; run).
- The driver does not test `EDG_SEPARATE_PP_TOKENS` anywhere, so nothing can compile the option away silently.
- Not run: the one place where the fork lets the line's no-separator flag win (lexical.c:6108-6109, a `#include` line that
  is itself printed). It needs `--pass_stdarg_references_to_generated_code`. By reading, the flag is reset at each new
  line, at a pushed file and at a popped one (lexical.c:8192, 8578, 9547).

## (c) Did the repair open anything?  Nothing found.
- Guard spellings: one per language and only in the header's own file (two_readings.cpp:530-535, 623). Tampering leaves
  the guard in the erased reading, so the comparison refuses: `#define false true` before the header is refused
  (p/c/g2.cpp, by program_macro_in_system_file), the guard's text by hand is refused (e08.c).
- Guard names: `#define static_assert(...)` before the header, with or without a later `#undef`, in the file or in a
  header of the program: refused (p/c/g1.cpp, g3.cpp, g8.cpp). `_Static_assert` before or after: refused (g4.c, g5.c).
  `<assert.h>` and `<cassert>` before the header: accepted (g6.c, g7.cpp).
- Exit classes: read only. An unwritable output is 3 (verify_main.cpp:933); a failed annotated child is 3; an erased child
  is a refusal only with status 2 or 4 and a positioned error. The fork's new error (a `\` that ends an output line) did
  not fire on any raw string that ends a line in `\` (p/r1.cpp).

## (d) Is a wrap still refused in every case, now that literals are not reported by the front end?  Held on all probes.
- 28 conditions in C and 15 in C++ (p/d/d*.c, d*.cpp) with a constant above 2^64 - 1 or a decimal one from 2^63: decimal,
  hex, octal, binary, upper-case prefixes, digit separators, a splice inside the constant, a continued `#if` line,
  `#elif`, in parentheses, as a macro's argument, in a replacement list, in a header's macro, suffixes `u` `U` `ULL` `LL`
  `uwb`: all refused by ambiguous_source_text. `-0x8000000000000000 < 0` is refused by #3634.
- More (p/d/f*.c): `%:if`, a comment around `#`, a splice inside `if`, the condition inside an included header, a
  constant formed by `##` (refused as a pasting macro), `wb`: refused. A floating constant: error #31.
- Character constants out of range (p/d/e*.c, .cpp): `'abcde'` #1654, `'\xFFF'` and `'\777'` and `L'\x1FFFFFFFF'` #27,
  `'ab'` #1422, `L'ab'` #26: refused. `L'\xFFFFFFFF' < 0` and `'\xff' < 0` are accepted, and the front end, gcc 15.2 and
  clang 21.1 take the same group (checked with -E, C and C++, on this x86-64 machine only).
- By reading of the removed lines (expr.c, commit 602e10f496): only `tok_int_constant` outside its type's range lost its
  report; character constants were never in it.

## Notes
1. NOTE, two_readings.cpp:101-105 (`ucn_length`): `\u{` and `\N{` run to the next `}` anywhere in the text, over blanks
   and lines. That only joins, and I found no accepted program with such a brace left open (a stray backslash is an
   error in the compile run). Patch: for `\u{` stop at the first character that is not a hex digit, for `\N{` at a newline.
2. NOTE, two_readings.cpp:378-420: a line of output that starts with `#` and a number is a line marker, whatever made it;
   a `#` token from an expansion at a line's start would be dropped and could name a file to the rule about unread
   files. Not reachable today: the compile run refuses a `#` token (p/c/l1.c, l3.c: error #10) and an unknown attribute
   (l2.c). The check leans on those two refusals; say so in the record.
3. NOTE, annotation_checks.cpp:1743-1745 with :1941-1950: `_Static_assert` in fixed[] has no exemption for a system file.
   glibc defines it only before C11 (sys/cdefs.h:718), so nothing on Linux. **Not determined for the macOS SDK** (the CI
   platform): `grep -rn "define _Static_assert" "$(xcrun --show-sdk-path)/usr/include"` or the CI run settles it. If a
   system header there defines it, every program that includes that header is refused (fail closed).
4. NOTE, over-refusals seen (fail closed): `#define static_assert(...)` then `#undef` before the header (g3.cpp, run);
   a stringized raw string that holds a newline prints as a string literal with a newline in it, which tokenize cannot
   split (p/r1.cpp line b1, -E output only, not run through verify); a name outside ASCII prints as `é` from an argument
   and as `\u00e9` from a replacement list, so two readings that take one name by the two routes would differ (seen in
   p/m1.c lines 1 and 3, no program built).
5. NOTE (invariant 2), unchanged from the first audit: "cannot be split into tokens" is in the self-test and the harness
   self-test only; "killed by a signal" and the 300 s limit have no test.

## Checked and dropped (no finding)
- A `//` comment ending in backslash, blank, newline (p/c/o1.c): the hook accepts the program, and the one real run
  reports the postcondition `r == 2` as not holding, as gcc and clang read it (f() = 1). The front end joins the lines.
- A no-break space after `case` (p/c/n1.c): the front end refuses (error #7); gcc refuses; clang 21 takes it as white space.

## Not reproduced / not determined
- `cerastes --selftest`, run_tests.py, test_run_tests.py (its Python copy `split` against the changed tokenize), the
  differential over the corpus, the format check: not run. q1020-impl-2's report was not there; I read the code and its
  state file (263 passed is its claim, not mine).
- edg-fork-e's brute force (117930 + 137714 cases) and its gcc-emulation and c11/c++17 runs: not re-run; my 36034-line
  probe per language is independent of it and smaller.
- Three or more tokens in one joint beyond the nested and two-level shapes; sources that are not UTF-8: not probed.
- The option's effect on the compile run: not relevant here (only the two children get it); not probed.
- macOS: nothing here was run there.
