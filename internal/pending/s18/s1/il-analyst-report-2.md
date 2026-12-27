# il-analyst report 2: T-H2, the carriers (S18 session 1), 2026-12-27 14:42Z

Build `d4eb58ca9f` (binaries copied to `il-analyst/bin/`). All probes in `il-analyst/probes/h/`; helpers `il-analyst/pp.sh`
(the driver's annotated reading with its own options, taken from an `strace` of a verify run), `recs.py` (invocation
records as file:line), `stream_check.py`. "ACCEPTED" below = `verify` with `--cerastes_verify_selftest=silicon_timeout`
reached Silicon (no refusal), so the program verifies whenever its body does.

## VERDICT on (a), the header's end on preprocessed tokens
**The stream alone is not sound. It holds with the invocation records added, with two changes to your statement.**

1. **A crossing invocation can put the line marker in the MIDDLE of a line** [R]: `probes/h/r10.c`; the raw output is
   `int cap ( void ) # 3 ".../r10.c"`. `two_readings.cpp` `tokenize` takes a marker only `at_start`, so `#` becomes a
   token of the HEADER, the return is never seen, and the .c file's later tokens are the header's. Also `x.c`, `y.c`.
   => the gate must refuse any non-directive `#` token (fail closed). Valid code has none [I]; the 138 files below have none.
2. **An invocation can hand .c tokens to a header's name, or a header's tokens to the .c file** [R]:
   - `y.c`: `y1.h` = `int d;` / `int cap(void) CERASTES_ENSURES(r, r ==`; the .c writes `3` between `#include "y1.h"` and
     `#include "y2.h"` (= `);`). ACCEPTED. In the stream `[[cerastes::ensures(r, r == 3)]];` stands in `y2.h`: no primary
     token before the last leave, ends `;`, balanced. Only the mid-line `#` and the records see it.
   - `p4b.c` (`#define HQ(x) x` / `HQ(int q1;` in the header, `int q2;)` in the .c): the return marker comes first and
     ALL tokens, the header's too, are the primary's; the header's region is empty.
3. **"No record that starts in a user header ends in another file" refuses correct programs** [R]:
   `r1.c` (header `#define CE CERASTES_ENSURES`, used as `int f(void) CE(r, r == 4)` in the .c): record
   `CERASTES_ENSURES parent 3 start r1.h:2 end r1.c:3`. `r11.c` (alias defined in header A, used in header B): start
   `r11a.h:2`, end `r11.h:2`. And judging ROOT records only is too weak: in `r5.c`/`r10.c` the root (`OPEN`) starts and
   ends in the header and only the nested record crosses.

**Statement that survives every probe** (to be tried by Audit H):
- **N1 own text:** no non-directive token of the primary file (by file identity, not spelled name) stands in the stream
  before it last leaves a user header; and the stream holds **no non-directive `#` token at all**.
- **N2 records:** (i) no record whose ROOT starts in the primary file outside a directive line starts above that include;
  (ii) every record whose ROOT starts in a user header **ends in the root's start file or in its own start file**.
  ((ii) passes `r1`, `r11`, lemma; refuses `p4`, `p4b`, `r4`, `r5`, `r9`, `r10`, `x`, `y` (`p4c` is EDG's own error). "ends in the primary file"
  alone would miss `x`, `y`.)
- **N3 header's end:** at the last leave the tokens so far have balanced `() [] {}` and the last is `;` or `}`.

## Your five
| # | question | answer [R] |
|---|---|---|
| 1 | marker for an include with no token? | **Yes** for every file that is opened: define-only, empty, comment-only, and a first include whose guard the .c predefines (`p1.c`, `p1b.c`, both languages). **No** for a guard-skipped or `#pragma once` second include, also through a symlink (`p1.c`, `p1c.c`, `p1d.c`). That is harmless: nothing is read, so the last leave is the right bound. A return marker says (include line + 1), also for the last line and between two includes (`q.c`, `q3.c`). |
| 2 | file and line of tokens | A .c macro expanded in a header: the header's, the expansion line. A header macro expanded in the .c: the .c's (`p2.c`). Args over the header end (`p4.c`): **ACCEPTED**; the attribute is the .c's, after an indented marker. Over an `#include` line: **ACCEPTED**: `DROP(` / `#include "p5.h"` / `)` makes the header's whole contract VANISH (`p5.c`); `ID(` .. `)` gives the header's tokens to the .c (`p5b.c`). Both are caught by N2 (i): the root record starts above the include. `__has_c_attribute(`, `__has_builtin(`, `__has_attribute(`, `__is_identifier(`, `__building_module(`, `__has_feature(`, `__has_extension(` over an include all leave such a record too (`u1.c`..`u8.c`). `_Pragma` in a verified file is refused `preprocessor_state_change` (`q4.c`..`q6.c`). A function-like NAME at a header's end is not joined to a `(` of the includer (`p4d.c`, `r8.c`). |
| 3 | header-end pairs | (1) `[[cerastes::ensures(r, r ==` + `#if 0` `3)]];` `#endif`, the .c writes `4)]];`: **ACCEPTED** today (`p6a.c`); a raw-text balance passes it; N3 refuses (unbalanced). (2) C `static const int N;` .. `static const int N =` `#endif`, the .c writes `3;`: **ACCEPTED** (`p6b.c`); N3 refuses (ends `=`). Array bound `int T[` / `3];` **ACCEPTED** (`p6c.c`); N3 refuses. (3) header ends `struct t {..}` with no `;`: passes N3. An attribute the .c then writes CAN change the type (`__attribute__((packed))`: size 5, alignment 1 in `s1.il`), but verify refuses `packed`, `aligned`, `[[gnu::packed]]` (`s1.c`..`s3.c`). [I] No accepted attribute changes a type (0011 item 7's closed list); nothing of the header follows its own end, and a later header comes after .c text, which N1 refuses. Also `#if` left open across a header end is EDG's error (`v1.c`); a comment, a splice or a string does not continue into the includer (`v2.c`..`v6.c`). |
| 4 | lemma anchor | `lemma_own_header.c` passes, c23 and c++20: the header's tokens are `static_assert(..); [[cerastes::ghost(..)]];` and every record of `CERASTES_LEMMA` stays in `lemma_own.h`. |
| 5 | `cerastes_run.h` | Not in the stream (0 occurrences): it names only files that were read. |

**Corpus** (`stream_check.py`, N1 + N3 + the `#` test, NOT N2, over the 138 files whose text includes a user header, every
mode): verified 41/41 ok, error 31/31 ok, rejected: 22 runs own text (the static_header_* and weak_pragma set of report
1), 12 read no user header, 132 ok. No mid-line `#`.
**N2 (i) and (ii)** (`n2_check.py`) over the 39 verified or error files of that set, every mode: 72 of 72 ok.

## Directives: which scan gives name and line
None gives all. `PpHazards` (`pp_scan.h`): `pragmas` (`#pragma`: line, last_line, col, words), `macro_operands` (the name
after `#define`/`#undef`, not which), `conditions` (`#if`/`#elif` only), `computed_includes`; `PpRawLines`: if/elif/define
only. New **`pp_directives(text, cplusplus)`** must return, for EVERY logical line (skipped groups and macro arguments
included) whose first token is `#` or `%:`: `{line, last_line, col, name as written ("" the null directive, digits a line
marker), words = the following preprocessing tokens}` (PpPragma's shape plus `name`; `#define`/`#undef` name =
words[0], read as the preprocessor spells a UCN). Its `[line, last_line]` spans are also N2 (i)'s "outside a directive".
The listing (`--list`, `pragma_gate.cpp`) gives live/skipped per line; the rule does not need it.

## (A) text reader vs (B) IL walk vs (C) stream+records
| kind of line above the include | carrier |
|---|---|
| comment | none needed |
| `#include`, conditionals, `#error`/`#warning`, `#pragma once/mark/GCC diagnostic`, `#define`, `#undef`, other pragma, `#line`, `#include_next`, `#embed`, `%:`, null directive | `pp_directives` (live and skipped). `#line`/markers are already refused (`line_directive_in_verify`, `q7.c`..`q9.c`), so the stream's file names are true |
| declaration, definition, `extern "C" {`, namespace, body opened around an include, stray `;` | stream (N1) |
| erasing or empty macro invocation | records (N2 i) |
| `_Pragma` | refused already |
| ordinary text in a SKIPPED group | **no carrier in (C)**: the stream drops it. It cannot reach a header, but the rule text says "a line that cannot be told counts as live". Either the text drops that sentence for non-directive lines, or the scan also reports non-directive lines. |
- (A) raw text only: sees every line, skipped too; cannot find "that line" for a nested or computed include; misses every
  crossing above and pairs (1), (2).
- (B) IL walk [I, not probed beyond positions]: has no entry for a stray `;`, an empty `extern "C" {}` or skipped text.

**The IL's positions (your question):** a declaration has no end position. `decl_pos_info` ranges cover specifiers and
declarator only. An `a_attribute`'s `position`/`end_position` are the NAME's, and for a macro contract both are the
invocation's start. The `an_attribute_group` position/end_position DO cross files (`p6a` h:1..c:3; `p4`, `r5`, `r10`
h..c; `r1`, `r11`, lemma stay in one file): a direct third net for attributes only, not for declarations.

## Order against the last gates
The readings start before `edg_main` and are compared in `verify_main.cpp` after it, only when nothing else was refused.
So H1 is a driver step after `readings.finish()` and the two other stream checks (two_readings tests keep their report),
fed by the back end with the records (file:line of start and end, root's) as `cfg.out.unlisted_pragmas` is fed.

## H2: the position of a completed thing
| case | IL [R `h2.c`, `h2x.cpp`, `h3.c`, `h4.cpp`] |
|---|---|
| struct/union/class declared in header, defined in .c (C, C++, `ns::q`, after a re-declaration, behind `typedef struct anon_tag anon_t;`) | the type's `decl_position` moves to the .c definition |
| defined in header, `struct done;` again in .c | stays in the header |
| never defined | stays at the header declaration (incomplete) |
| explicit specialization in .c of a header template | the specialization's `decl_position` is in the .c |
| `extern int t4[];` header, `int t4[5];` .c | variable's `decl_position` = the .c; the header's secondary declaration keeps `declared_type: int []` |
| `extern int t3[3];` header, `int t3[3];` .c | also the .c, but the secondary keeps `int [3]`: judge the bound by the header's `declared_type` (skip typerefs: `extern A5 t6;`), not by where the definition is |
| `int t5[];` in the header | `int [1]`, header |
`il_query`'s `collect_entry` takes secondary declarations of routines and variables only; types need `decl_position` alone.
