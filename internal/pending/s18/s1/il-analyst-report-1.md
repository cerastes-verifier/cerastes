# il-analyst report 1: T-H1 (S18 session 1), 2026-12-27 14:29Z

**OUTCOME: STOP twice. Three tests of the corpus that are verified or error would be refused by the §2 H text.**
Nothing was built or run by me (the build was not ready at 14:26Z: `ls build/cerastes`: no such file). All findings are
from the text of the files; the verdicts are the tests' own `expect:` lines.

## STOP 1 (H2): a verified and an error test of a header contract over a structure the `.c` file completes [R]
- `tests/memory/headers/incomplete_widget_contract.h`: `struct widget;` + `void widget_set(struct widget *w, int k)
  CERASTES_REQUIRES(cerastes_owns(*w) && 0 <= k) CERASTES_ENSURES(cerastes_owns(*w));`
- `tests/memory/contract_incomplete_in_header.c` (`expect: verified`, c23) completes `struct widget { int n; };`.
- `tests/memory/negative/contract_incomplete_in_header_requires.c` (`expect: error precondition @ L22`), its twin.
- §2 H item 2 names exactly this ("cerastes_owns(*p) over a structure completed later"), and plan §3 Commit 2 says it
  is a must-fail where the base has the pin move's Commit 2. The base has it: `git log` gives `5408be799f` "M5b's pin
  move, Commit 2 ... in C a contract may own a structure completed later (question 745)", which ADDED these tests (the
  owner's (b) to 745, 2026-12-23; record 0076, "The fork's rules for typedefs and for structures completed later").
  So 1718 (refuse) meets 745 (b) (a header's contract type / contract owns a structure completed later, in the header
  case). The plan was written on `s14`, which lacked that commit. This is the owner's decision, not the analyst's.
  745's own purpose (a callback type that owns the structure it is a member of) with the completion in the SAME header
  or file is not touched by H2 when header and completion are both in the header; only completion in the `.c` file is [I].

## STOP 2 (H1, header side): a verified test whose user header ends in `)` [R]
- `tests/annotations/headers/lemma_own.h` is `#include <cerastes.h>` / `CERASTES_LEMMA(void lemma_in_own_header(int n)
  ... {` / `})`, no include guard, no `;`. Its last own token is `)`.
- `tests/annotations/lemma_own_header.c` (`expect: verified`, c23 and c++20) includes it.
- §2 H item 1's last sentence ("its own text ... ends behind a `;`, a `}` or a directive") refuses it. The macro's
  EXPANSION ends in `;` (`include/cerastes.h:364`: `CERASTES_LEMMA_ANCHOR_ [[cerastes::ghost(__VA_ARGS__)]];`), so a
  judgment on preprocessed tokens would accept it; a judgment on the written text refuses it.
- `})` without `;` is also the house style of the doc examples (e.g. `doc/modules/ROOT/examples/annotations/lemma.c`
  L28), so users will write it in headers. The other header that ends so, `lemma_sys_pragma.h`, serves only a
  `rejected` test (its report stays: H1 is a last gate).
- Choices, for the orchestrator: (a) judge the end on the preprocessed tokens (T-H2's carrier C, if it holds); (b) accept
  an end in `)` that closes a macro invocation whose expansion ends in `;` or `}`; (c) add `;` to the test header
  (changes a test file, no `expect:` line; the idiom stays refused). I have not checked (a)'s carrier yet.
  Note also: an include guard's `#endif` makes "ends behind a directive" true for any guarded header, so the sentence
  as written only bites unguarded headers (coordinator's pair (2)).

## (a) H1, the primary file's side
Script `il-analyst/survey_h1.py <worktree>`, output `il-analyst/survey_h1.out`. 13060 verify tests
(`tests/`, `doc/modules/ROOT/examples/`, long tier included; `.harness-skip` skipped), 138 include a user header
(22 verified, 17 error, 99 rejected); 27 have something above the last such include that item 1's list does not take:
**26 rejected, 1 verified, 0 error.** [R: the script's last line]
"User header" = not protected by 0011 item 4 (`macro_channel.cpp:59` `seq_is_protected`; `verify_config.h` system and
library dirs): vlibc's `include/vlibc` and `src`, the platform's system dirs, `include/cerastes.h`, the two self-test
fixture dirs are protected; `/usr/local/include` would be user and is empty here (`ls -la`). `include/cerastes_run.h` is
NOT protected by that test, but its `#include` in `cerastes.h:58` is under `!defined(__CERASTES__)` and never read; a
carrier that counts skipped includes inside protected files would call every `#include <cerastes.h>` a user include
(my first run did: 13057 of 13060).

**The one verified hit: `tests/scalar/source_computed_include_quoted.c`** (verified, both modes): `#define DIRECT`
L9, `NAME` L11, `HDR` L12 above `#include "headers/source_computed_include.h"` L14 (and computed includes L10, L13).
By reading, (i) and (ii) ACCEPT all three: the other files read are that header and `<cerastes.h>`; `grep -nwE
'DIRECT|NAME|HDR' include/cerastes.h`: nothing; the header's names are `SOURCE_COMPUTED_INCLUDE_H`, `FROM_HEADER`; the
driver's `-D` texts are `1` and `0` (`verify_main.cpp:506,511`); each expansion's root is on a primary `#include` line.
No flip [I until the build lists the files of the run and its records]. The implementation must take computed
`#include` lines as `#include` lines.

The 26 rejected hits (the gate runs only with no other report, so each keeps its report):
- own text (static_header_* 11 files, lit_reject_embed_* 3, weak_pragma_header 1, sysroute_linemarker_* 3 (also null
  directives `# 1 "foo.h"`)); `#define` only: pragma_header_twice/two_names (`PRAGMA_LIVE`),
  reject_header_system_header_pragma_second_read (`HEADER_IS_SYSTEM`), source_computed_include_{function_like, pasted,
  stringized, two_tokens} (`HDR`, `CAT`, `STR`, `XSTR`, `NOTHING`), two_readings_unread_file (`OPT`).
- One thing to keep: `two_readings_unread_file.c`'s report comes from the driver's comparison, which runs AFTER the back
  end and only if nothing else was refused, so a gate that fired there would replace it. `OPT` is in no other file
  (`grep -cw OPT` of the header and `cerastes.h`: 0, 0), and the include is in a group cerastes skips. It does not flip
  [I]. The same ordering applies to every future two_readings test.

Skipped includes of files that do not exist (verified: `source_names_outside_ascii.c`,
`source_include_comment_closed.c`, `source_include_forward_slash_skipped_group.c`): nothing unaccepted stands above
them, so they do not flip even if counted [R, the files' first lines].

## (b) H2
Script `il-analyst/survey_h2.py`, output `survey_h2.out`: a user header naming a struct/union/class tag that no user
header of the unit defines, or an `extern` array without bound, then whether the primary file defines it. **2 files of
the whole corpus, both of STOP 1**; no array case (also `grep -rnE '\[\s*\]\s*(;|CERASTES)' tests --include=*.h`: none).
Limit: a text reading of tags; templates and macro-built tags are not followed [I].

## (c) The header side of item 1
104 user headers reached. Flagged: `lemma_own.h` (STOP 2), `lemma_sys_pragma.h` (rejected test only),
`tests/memory/headers/lit_embed_data.bin` (an `#embed` resource, not a header: the rule must not judge it). No
unbalanced brackets in any other (count after comments and literals are removed; skipped groups counted as text).
**Planning's "0 flips" holds for H1's primary-file side only.**

## Not done
T-H2 and T-H3 (reports 2 and 3), including the orchestrator's additions (carrier C, header-end pairs, (4)-(6)). The
state file says where to start.
