# edg-backend-3 report 2 (S18 session 1: the fix round after Re-read H-R, with counsel's three additions), 2026-12-27

**Outcome: finding 1 is closed.** pair/a.c and the accepted q5/q6 forms are refused; nothing that h1b refused is accepted now.
Frozen `S/frozen/h1c` (README, SHA256SUMS, h1c.patch); patch `S/edg-backend-3/h1c.patch` (against `refs/tmp/s18-s1-h1b`; src,
encoding.md, il-inventory.md). No proofs. My report 1, section 2 ("never accepts"), was wrong. [R] = read or run; [I] = inferred.

## For you
1. **Record item 25 quotes the old "two readings" text** [R]; the code now says: "whether this line is a directive depends on how a
   literal above it is read (a `'` directly after a number and before `$` or a character outside ASCII): put a blank between the
   number and the quote".
2. **One draft expects the wrong line** [R]: `test-mutator/drafts/.../negative/own_text_skipped_literal_hides_comment.c` says L11; the
   first line that differs is L9 (the `#endif`). The test-mutator was editing drafts while I ran (file times 11:39).
3. **What still rests on the reader alone** (table, row 8): a `#pragma`, `#include_next`, `#import`, `#embed` or other-named directive
   missing from all four readings. No such misreading is known; there is no cross-check. Say so in the record (counsel, finding 5).

## What changed
- **(a) The cut** is `m_cut`: the greatest `include_line` of the user headers, or the output's return line less one, the later. The
  front end gives the directive's **last** physical line (measured on eight over-lines forms with a temporary print, since removed).
  Judged: every entry that begins up to it but the include itself; every macro call that starts up to it; every macro record up to it.
- **(b) One reading:** `pp_directives` now returns the four readings apart (the front end's first); `one_reading()` refuses the first
  line at which the entries up to the cut differ in any field. The union in `pp_identifiers` is gone.
- **(c)** unchanged. **(e)** `unfinished` is tested before `continued`.
- **Counsel 1:** `primary_macros` carries line, name, kind; `definition_at` asks for all three, else exit 3 (`$` names: no exit 3).
- **Counsel 3, kept:** the scan's end line of the last include must equal the front end's, else "write it on one line". All forms
  tried stay accepted: comment before `include`, before `#`, splices before and behind the name, splices with blanks, spliced `//`,
  CR LF, a computed include over a splice.
- **(f) Self-test** (1460 passed): a `#define`, `#undef`, `DROP(` behind the false include entry, in C and C++; readings that differ
  below the include only (accepted); digit separators, apostrophes in `#error` and comments, `'\''`, `'"'` (accepted); the end-line
  check; the name and kind cross-check (exit 3).

## (d) Every use of a scan result in `IncludesFirst`: a false entry, or a true one missing
"Every reading" below: since (b), an entry that only some readings have, or lack, refuses the program.
| # | use | false entry (in every reading) | true entry missing (from every reading) |
|---|---|---|---|
| 1 | `one_reading` | refused (if in some readings only) | refused (if from some only) |
| 2 | `include_at` -> `m_last`; the cut does not use it | refused unless it ends on the front end's line; skips only itself from judging | an earlier include is found: refused |
| 3 | `m_last->include_end_line` against the front end | refused | refused |
| 4 | `m_last->name != "include"` | a true `#include_next` beside it is still judged: refused | refused (row 2) |
| 5 | return marker's include = `m_last` | exit 3 | exit 3 |
| 6 | `definition_at` (every IL `#define`/`#undef`) | only a true definition can match | exit 3 |
| 7 | judging: accepted or refused | refused, or accepted and exempting nothing (row 9) | `#define`/`#undef`: exit 3 (row 6). `#include`, conditionals, `#error`, `#warning`: accepted anyway |
| 8 | the same, other directives | | `#pragma`, `#line` (refused by its own gate), `#include_next`, `#import`, `#embed`, other names: **accepted by this rule** [I: needs all four readings wrong, the front end's included] |
| 9 | exemption (`if`/`elif`/`include`) | exempts a call that starts and ends on that one logical line: no other line can be in it | refused |
| 10 | names for (i)/(ii) | refuses more | exit 3 (row 6) |
| 11 | `include_line_for`, `include_before`, `include_line_of`, the copy of the primary file | a report's line only; these paths always report | same |
| 12 | identifiers of headers and `-D` (union, raw runs) | refuses more | a name in a header's text: (ii) still reads the invocation records |

Counsel also notes (its report, question 1): `include_stream` splits the output with `token_end`, which reads `0'$` as one number;
it found no accepted program. Not touched.

## Checks [R]
- auditor-hr `p/` and `pair/` (408 files): 29 accepted (h1b 47), 0 newly accepted, 18 newly refused (m1, q5_*, q6_two_E, q6_undef_E,
  pair/a), 22 refused at the "two readings" line instead of elsewhere, 339 the same. `pair/b.c` and `a_ctl_noslash.c` accepted.
- All draft files (187), h1b against h1c: the new `own_text_false_include_*` refused; two literal drafts move to the "two readings"
  line; one pairs file that h1b's run did not find yet; else the same.
- `drafts.py`: pos 41 of 41; neg 97 of 103 (the `error` twin, H2's two, and item 2 above).
- `corpus.py` 238 runs: every output byte for byte h1b's; `extra.list` 40 ok. `format.sh --check` clean, build without warning.
- **Not run:** proofs, `run_tests.py`, `check.sh`, regeneration, lint, `run_contracts.py`, docs build, timing.
Counsel calls by me: none (the orchestrator's report 1 was applied). No process of mine is running.
