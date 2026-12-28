# test-mutator-2 report 2 (S18 session 1, step 4: the H1 drafts on the H1 build), 2026-12-27

All paths are under `W/build/s18/s1/` (W = `.claude/worktrees/s18`). Binary: a copy of `frozen/h1` in
`test-mutator-2/bin/h1/` (sha256 of `cerastes` as in `frozen/h1/SHA256SUMS`, first 16: 0ed4b9bec9e8e9ba). Runner
`test-mutator-2/h1run.py`, comparison `h1cmp.py`, outputs `out/h1/*.json`. Counsel calls: none.

## Outcome
**No difference: no `expect:` line to correct.** [R] All 68 H1 drafts in every mode, 118 runs: each rejected draft
gives exactly its errors (tag, line, number) and its warning and nothing else; the 17 positives verify and the `error`
twin fails with its `check`, with Silicon, 2 at a time through `memrun`. No line has two errors.
- `h1cmp.py` printed one "difference", `include_next.c` in both modes; it is my comparator's: the warning prints as
  `#1662-D`, and 1662 is `include_next_in_primary_source_file` (`build/edg/src/includes/err_codes.h:1682`).
- `macro_over_two_headers.c`: one error at L4, the first include, as report 1 predicted.

Also [R]:
| run on H1, no-prover hook | runs | result |
|---|---|---|
| H2 drafts and the predecessor's memory drafts | 49 | all accepted: H1 refuses none |
| the `b` halves of the H1 pairs | 73 | 51 refused (they hold the own text, one report per line); 22 accepted, the 12 `b` files that hold none |
| page examples, both layouts | 12 | only `includes_first_rejected.c` refused, two errors (L6, L7) |

The `uncovered_member` draft is back as must-verify (your ruling 2; twin line of `member_deep`): verified on the base
and on H1 in both modes, native clean (gcc, clang, g++, clang++). H2 drafts are now 17 rejected and 9 verified
(`headers_check.py`: 26 tests, 0 problems, 0 orphan headers).

## The texts, read as a user (findings for you; nothing corrected)
1. **A feature-test macro: the first way out is wrong.** `gnu_source.c` L6: "... the name `_GNU_SOURCE` is also in
   "/usr/include/limits.h", line 143: ... write it below the includes, or in a header". Below the includes the macro has
   no effect on the system headers. [R] `h1probes/gnu_below.c` (`#define _GNU_SOURCE` after a user header, before
   `<limits.h>` which `<cerastes.h>` may already have read) verifies with no remark. [I] A user who follows it gets a
   program that means something else. Suggested for a reserved name: "write it in a header that every file includes
   first" (item 30's way out).
2. **The "does not end what it begins" text names neither the file nor what is open.** [R] `h1probes/deep.c`: the open
   brace is in `deep_open.h`, reached through `deep_mid.h`; the report is `deep.c`, line 1, at `#include "deep_mid.h"`
   only: "the header brought in here does not end what it begins, ... end it in the header (after a last `}` that the
   next word can continue, write a `;`, or a declaration that begins with a name)". In a chain the user has to search.
   The parenthesis is hard to read and applies to one of the causes only. Suggested: name the header the output leaves,
   and say which of the three it is (an open bracket, no `;` at the end, a macro call or a `#` line cut).
3. **The builtins: no way out, and one statement is wrong.** `include_level.c` L4: "a header brought in here uses
   `__INCLUDE_LEVEL__` (in "headers/own_text_level.h", line 6), which names the file that includes it, so it does not
   mean the same in every file". `__INCLUDE_LEVEL__` is the depth of the include and names no file; neither text says
   "remove it from the header".
4. **A direct self include reads oddly.** `self_include.c` L8, at `#include "own_text_self_include.c"`: "the header
   brought in here includes this file itself (as "negative/own_text_self_include.c"): ...". No header is involved, and
   no action is named ("remove this include").

The other texts say what to do, and the way out they name works where I tried it [R]: a data include in a header that
holds the array (`h1probes/table.c` verifies), `extern "C" {` around an include inside a header (`outer.cpp`
verifies), the X-macro list in a header, a `#define` below the includes (the positives). "The name `N` is also in
FILE, line L" tells the user why, for system headers and `-D` too.
