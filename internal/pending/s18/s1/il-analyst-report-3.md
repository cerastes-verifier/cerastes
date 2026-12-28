# il-analyst report 3: T-H3, what an accepted `#define N` can still reach (S18 session 1), 2026-12-27 14:42Z

Build `d4eb58ca9f`. Probes in `il-analyst/probes/h3/` (and `h/`). "record" = a macro invocation record; "ACCEPTED" =
reached Silicon with `--cerastes_verify_selftest=silicon_timeout`. Two real Silicon runs (my share): the pair in row (4).

## The table: (i) = the name is a token of another file that is read; (ii) = a record that lies in such a file
| row | (i) | (ii) | refused by |
|---|---|---|---|
| `N` in a header's contract, enumerator, bound | yes | yes | both |
| `#if N` | yes | yes (record on the header's line) | both |
| `#ifdef N`, `defined(N)`, skipped group | yes | no | (i) |
| `defined(N)` in ANOTHER header's macro body (`q1.h` `HAS_QUIET`, `q.c`) | yes | no record for `QUIET` | (i) |
| pasted `XCAT(LIM, IT)` expanded, in a contract, an enumerator (`p1.c`, `p2.c`) | **no** | **yes**: record `LIMIT`, start at the header's paste | (ii). Both verify today |
| pasted then `defined`: `#define T(x) defined(x##IT)` `#if T(LIM)` (`p3.c`), from `-D` (`p6.c`) | no | no | **neither net**; already refused `ambiguous_source_text` (0011 item 4 (f)/(h)) |
| paste in `#if` (`p5.c`) | no | yes | (ii), and already refused (f) |
| erased (`DROP(N)`), function-like, stringized, a header's macro parameter of that name, `#include M` line, `#pragma`, attribute argument | yes (text) | - | (i) [I for all but the text fact; a parameter name is an over-refusal] |
| `__has_include(N)` | - | - | refused already (0075) |
| tested by a system header (`_GNU_SOURCE`, a guard) | yes, system text is read | - | (i) |
| `-DH='defined(N)'`, `#if H` | yes, the replacement text | - | (i) |

**No form neither net sees was found that verify accepts today**, among `#define`s ABOVE the include. The one pair that
both miss (paste into `defined`) is held by 0011 item 4, which the rule must therefore keep (say so in the record).

## (4) The primary file read a second time: a line BELOW the include reaches the header
`h.h`: guard, `<cerastes.h>`, `#include "a.c"`, `int cap(void) CERASTES_ENSURES(r, r == N);`.
`a.c`: `#include "h.h"` / `#ifndef A_C` / `#define A_C` / `#define N 3` / `#else` / `int cap(void) { return 3; }` / `#endif`.
**Silicon: `a.c: verified`; the same shape with `b.c`, `N 4`: `verified`** [R]. The `#define N` stands below the only
include, so item 1 and N1/N2/N3 all accept it.
- It is **not** two meanings of one header as far as I could make it: a header names one file, and another TU reads that
  file with the same text (`o.c`/`o2.c`, also with `#pragma once`: `r == 3` in both). So item 4's "the same files" holds;
  its sentence "nothing of either file's own text can reach it" does not.
- IL: TWO `a_source_file` records of the same name, the top one `top_level_file`, the second `is_include_file` (`self.il`,
  `inc_a.il`); the stream uses one name for both; a symlinked self include gets its own name (`selfl.c`/`selfalias2.c`).
  An implementation that excludes "the primary" from (i) by file identity would not read the second copy's tokens.
- **Recommended, fail closed:** refuse a run in which the primary file (by identity: `equivalent`) is also opened as an
  include. No corpus test or doc example includes its own primary file (the only `.c` include:
  `tests/vlibc/negative/string_src_user_tree_included.c` -> `user_tree/src/string.c`, another file).

## (5) Spellings of the name
`#define É`, a UCN name: refused already (`ambiguous_source_text`, `n1.c`, `n2.c`). Accepted today and seen by (ii)
(record present) and by (i): a splice inside the name or inside `define`, `%:define`, comments around `#`/`define`, a
`#` after a comment that began a line earlier (`m1.c`..`m5.c`). `pp_directives` must read all five the same way.

## (6) A name only in a header's string or `#pragma push_macro("N")`/`pop_macro("N")`
(i) does not read string contents. By reading [I]: a push or pop can only change which definition a LATER token or record
of `N` sees, and that later use is itself a token (i) or a record (ii). `_Pragma` is refused. Not probed.

## Builtins that name the primary file, in a user header
| builtin | today [R `b__*.c`, `bx/by/bz/bs.h`, `sl/x/y/z.h`, `c2.c`, `lv.c`] |
|---|---|
| `__INCLUDE_LEVEL__` | **ACCEPTED** in a contract, an enumerator and `#if`. The plan lists it as not built |
| `__BASE_FILE__` | every route tried is refused, but by rules about something else: a string literal in a contract, `sizeof` of an array type (`const char [102]` against `[106]` for two file names: the value does differ), folded builtins, an array initialized from it |
| `__TIMESTAMP__`, `__DATE__`, `__TIME__` | a string literal in a contract: refused |
| `__COUNTER__` | refused everywhere (`preprocessor_state_change`), also in a primary `#if` above the include, so that line cannot shift a header's count |
| `__FILE__`, `__LINE__` | refused in a contract; they name the header |
No rule refuses `__BASE_FILE__` as such. **Cheap closure:** refuse the tokens `__BASE_FILE__` (and `__INCLUDE_LEVEL__`, if
wanted) in a user header's text, skipped groups and `#define` bodies included.

## The list of files the run reads
Yes, from the IL's `a_source_file` tree: every opened file has a record, also a define-only, empty, comment-only or
wholly-skipped one (`p1.il`, `p1b.il`: `cerastes.h onlydef.h empty.h comment.h g.h p1.c`). A guard-skipped or
`pragma once` re-include adds none and opens nothing new. Includes in a skipped group are not read, so they have none.

## The corpus, and a cost users will meet
- `#define`s above a user include in verified or `error` tests: only `source_computed_include_quoted.c` (`DIRECT`,
  `NAME`, `HDR`); it reads no system header (`cerastes.h` and its own header only).
- (i) over system text refuses common names [R, raw identifiers of the files of a small program, clang-21 paths]: `N` is a
  macro PARAMETER in `<string.h>` (`#define memchr(S, C, N)`, line 121), `SIZE` in `<stdlib.h>` (`bsearch`); in C++
  also `M`, `T`, `X`, `NAME`. So `#define N 16` above an include of a user header is refused in any file that reads
  `<string.h>`. Fail closed; the page should say it, and the diagnostic should name the file and line that holds the name.
