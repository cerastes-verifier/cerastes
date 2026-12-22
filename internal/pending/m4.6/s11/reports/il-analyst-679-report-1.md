# il-analyst-679 report 1 (M4.6 session 11): the rule as written has four holes; each reaches Viper

A = build/m4.6/s11/il-analyst-679. Marks: [R] produced by a command this session; [I] inferred.

## Outcome
Four shapes pass the record's rule (model.py, written from the record text) and are read two ways. All four are unsound
(a wrong program verifies, no macro). Each was run through frozen/base with the no-Silicon hook: it reaches Viper
("Silicon did not finish within 0 seconds"), so every gate of today's binary lets it through [R]. The new code is not
built; that it would accept them follows from the model [I].

The `#pragma foo R"(` cell you listed is NOT real: it is an artifact of EDG's `-E` output (see "EDG -E"). No table change for it.

## Holes (file: A/probe/...), expectation `ensures(r, r == 1)`, `return SEEN;`
H1 `h1.c`, `h1.cpp`. A byte from 0x80 (or a UCN) that is no identifier character, glued before a number or literal
   prefix. The five readings take `×1` as an identifier; the compilers take `×`, then the number `1'0`.
       #if 0
       ×1'0 /* '
       #endif            EDG (skipped): no comment -> SEEN 1.  gcc-16, clang-21: comment -> 0 (h1.c: both return 0;
       #define SEEN 1    h1.cpp: clang++ returns 0, g++ rejects).
       #if 0
       */
       #endif
       #ifndef SEEN / #define SEEN 0 / #endif
   Same with U+00A0 and `\u00d7` for `×` [R, probe/hb00, hb04, hb05].
H2 `h2.c`. The same character glued to the directive name: `#include<U+00A0><a//b> /*` (or `#include×<a//b> /*`,
   `#include_next`, `#import`, U+3000, U+2028) in `#if 0`. No reading sees an include, so all five read a line comment;
   gcc-16 reads a header name and opens the comment: gcc returns 0, clang and EDG 1 [R]. C only (g++ rejects).
H3 `h3.cpp` (C++). A raw-string prefix glued to a literal's closing quote:
       #if 0
       'a'R"(
       #endif            EDG, g++: `'a'R` is a literal with a ud-suffix, then `"(` -> SEEN 1.
       #define SEEN 1    clang++ (skipped group): `R"(` is a raw string -> SEEN 0.
       #if 0
       //)"
       #endif
   All five readings open the raw string alike, so they agree. Also on directive tails after an EMPTY literal:
   `#endif ''R"(`, `#pragma foo ''R"(`, `#define X ''R"(`, `#include <stddef.h> ''R"(` (probetail.py) [R].
H4 `h4.cpp` (C++). A raw delimiter that holds `"`:  `#warning R""(` / `#define SEEN 0` / `//)""`. EDG and g++ read a
   raw string over the lines (SEEN stays undefined -> 1), clang++ reads the #warning line as raw text (-> 0). The
   reader takes `R""` for an ordinary string, so all five readings are in code. Same with delimiters `a"`, `R"` [R].

## Proposed closure (four additions to the rule, each fail closed; model.py with `FIX = True`)
F1 a run of identifier characters that holds a byte from 0x80 or a UCN and is immediately followed by `'`, `"`, `.`,
   `<`, or by `+`/`-` when the run ends in e/E/p/P: refused. (`.` and the exponent sign: `×1.'0`, `×1e+'0` [I].)
F2 a directive name (the identifier after `#`) that holds a byte from 0x80 or a UCN: refused.
F3 C++: a raw prefix (`R" LR" uR" UR" u8R"`) immediately after the closing quote of any literal, raw ones too: refused.
F4 C++: a raw prefix whose `"` is not followed by at most 16 delimiter characters (none of space, `(`, `)`, `\`,
   `"`, tab, VT, FF, newline) and `(`: refused. (Today's reader reads it as an ordinary string.)
With F1-F4: no hole among all my probe files, and 0 repository files
refused by F1-F4 as their first cause [R, fixcheck.py, fixcheck2.py].
Alternative for F1+F2, wider and simpler: refuse any byte from 0x80 or UCN outside comments and literals. It would
refuse legitimate `é` identifiers; I have not counted the repository files it would flip. I recommend F1+F2.

## EDG -E is not what EDG compiles (please do not take three.sh's EDG line for raw strings on directive lines)
`#pragma foo R"( /*` + lines: `-E` shows the raw string ended at the line's end; compile mode (stock cpfe's generated
C) reads it on to `)"`, or to the end of the file, like gcc and clang [R, probe/cb_pragma_foo, e1, e3].
EDG compile mode, live line `#X R"(` with a later `)"` (C++20): reads the raw string over the lines for `#pragma`
(foo, mark, message, GCC diagnostic/poison, STDC, weak), `#warning`, `#undef A`, `#line 1`, `#ident`, `#elif`,
`#define A`, `#endif`; errors for `#error`, `#include`, `#include_next`, `#import`, bare `#undef`, `#sccs`, `#if`,
`#ifdef`, `#else`, `#embed`, `#assert`, `pragma pack/once`. With NO `)"`: `#pragma foo/mark/message`, `#warning`,
`#undef A`, `#define A`, `#endif` are accepted silently and the rest of the file is swallowed (gcc, clang reject);
the scan's "raw string literal is not terminated" refuses those today [R].

## Generated comparison
oracle.py: EDG = markers in stock cpfe's generated C (compile mode), gcc-16/clang-21 = symbols of `-S`. linefuzz.py:
file k of language L is `random.Random('L:k')`. Run: c and c++ seeds 0..2999 and 10000..34999 (28,000 files each);
holes found by it: 1 (seed cpp:14257, H3's `'a'R"(`); H1 came from reading the rule and hand probes, H2, H4 and
H3's `''` form from targeted matrices (probetail*.py, probedelim.py). The generator's yield is low: about 67% of files
are rejected by EDG and only about 1,200 per language are both accepted by EDG and by the model, so "no other hole" is
weak evidence so far. Next: a higher-yield generator with H1-H4's pieces, run against the model with F1-F4.

## Over-refusals on the repository (the model WITHOUT F1-F4, i.e. the record's rule plus the existing refusals)
9,807 files of tests/, doc/modules/ROOT/examples, include/, third_party/vlibc: 23 refused, all for EXISTING refusals
(unterminated literal 8, `__has_*` 8, `#embed` 4, a quote after a number holding `$` 3) in negative tests of
those refusals. NONE by parts (1) to (3): no file is flipped by the new rule [R]. (path, line, cause):

    tests/annotations/negative/pp_dquote_alone.c  11  unterminated literal
    tests/annotations/negative/pp_prefixed_quote_relex.c  15  unterminated literal
    tests/annotations/negative/pp_nonlone_quote_relex.c  15  unterminated literal
    tests/annotations/negative/pp_prefixed_quote_alone.c  11  unterminated literal
    tests/annotations/negative/pp_lone_quote_relex.cpp  18  unterminated literal
    tests/annotations/negative/pp_nonlone_quote_alone.c  11  unterminated literal
    tests/annotations/negative/pp_dquote_relex.c  15  unterminated literal
    tests/annotations/negative/pp_lone_quote_alone.c  11  unterminated literal
    tests/scalar/negative/config_read_unreadable_define_body.c  9  quote after a number that holds $, a high byte or a UCN
    tests/scalar/negative/config_read_hidden_direct_dollar_number.c  9  quote after a number that holds $, a high byte or a UCN
    tests/scalar/negative/reject_has_include.c  9  __has_include
    tests/scalar/negative/headers/has_include_quoted.h  1  __has_include
    tests/scalar/negative/headers/config_unreadable_body.h  2  quote after a number that holds $, a high byte or a UCN
    tests/scalar/negative/headers/has_include_next_quoted.h  1  __has_include_next
    tests/memory/negative/lit_reject_embed_after_element.c  13  #embed
    tests/memory/negative/lit_reject_embed_skipped_group.c  10  #embed
    tests/memory/negative/lit_reject_has_embed.c  9  __has_embed
    tests/memory/negative/lit_reject_has_include.c  8  __has_include
    tests/memory/negative/lit_reject_embed_parameters.c  12  #embed
    tests/memory/negative/lit_reject_has_include_next.c  9  __has_include_next
    tests/memory/negative/lit_reject_embed_braced.c  10  #embed
    tests/memory/negative/lit_reject_has_include_elif.c  10  __has_include
    tests/memory/negative/lit_reject_has_include_cxx.cpp  8  __has_include

## Not done
- The upstream check of X1/X2: not started.
- Rule (4) (splitting names at high bytes) is not modelled (it refuses nothing by itself).
- Not probed: GNU modes, `-trigraphs` (outside the rule); C11/C17 (`--std` of `cerastes verify` is only c23/c++20, but
  `cerastes-fe` takes --c89/--c99/--c11/--c17, where `'` may not be a digit separator: NOT PROBED; the rule's claim
  "both modes" makes this worth a probe, which I will do next unless you say the front-end-only mode is out).
