# Audit H report (in progress)

## Log (as I go)
- 10:40 read: briefing, record 0076 items 25-30, edg-backend report 2, il-analyst reports 2 and 3, advisor report 1, the diff (10 files).
- scan/ (22 forms x C, C++): a hidden `#undef` between two includes (form feed, vertical tab, comment before `#`, `%:`, trigraph,
  splices, CR, NUL, Ctrl-Z, UCN): every one refused, or read by the front end as a comment too (backslash + blank + newline, CR LF splice).
- hn/: header-name tricks (`"x\"/*"`, `#warning a /*`, `__has_include` through a `#define`): all refused by earlier rules (0074 item 18, 0075).
- st/: a `.c` file of one `#include` only (accepted, the return marker is printed); `import "h.h";` (EDG catastrophic);
  `A$B` pasted in a header ((ii) names it); `#pragma push_macro("LIMIT")` in a header with `#define LIMIT` above: accepted, no reach found.
- n3/: 22 attributes and qualifiers behind a header's last `}`: packed, aligned, may_alias, unknown ones refused; deprecated, unused accepted (no type change).
- fc/, rel/: header names with a quote, a blank, a `#`; a symbolic and a hard link to the header; the primary under a symbolic link;
  relative names from three working directories; two files spelled `h.h`: all judged by identity, none slips.
- gate: `--keep-vpr`, `--strict-init`, `--strict-owner`, `--timeout`, `-D`, the hooks: the refusal of base/n2.c stays in every one.

## FINDING B1 (blocking, C++ only): the directive range of `pp_directives` can be too wide, and N2 (i) exempts what lies in it
- Cause: `note_directive` (src/backend/pp_scan.cpp, the new lambda in `read_identifiers`) takes `last_line` from `pragma_words`,
  which reads a C++ raw string with `quoted_end`, not as a raw string. In `#define UNSEEN_STR R"(" /* )"` it ends the literal at
  the second quote and then sees `/*` open a comment, so the directive's range runs to the next `*/` of the file (or to its end).
  The front end reads one raw string and no comment.
- Effect 1 (a wrong pair): `judge_live_text` (src/driver/two_readings.cpp) exempts a root invocation whose start and end lines lie
  in one directive's range. Live text in the false range is exempt: raw/a.cpp (`DROP(`, `#include "hc.h"`, `)` under such a
  `#define`) is ACCEPTED; raw/a_control.cpp (the same without the raw string line) is refused at `DROP(`. In a.cpp the contract
  of hc.h is gone (the output holds no token of hc.h), in raw/b.cpp it stands: same files, same order, same options.
- Effect 2 (fail closed, wrong category): where the false range covers the last include, `directive_at` returns the `#define`
  and the run ends with exit 3, "holds no `#include` directive", on a valid C++ program: raw/r2.cpp, raw/r3.cpp.
- An `#include` line with such a range is refused earlier by 0074 item 18's floor check (raw/r1.cpp), which is textual; that is
  what keeps `m_last` from being moved up. It is luck of an older rule, not of this code.
- B1 shown with two real runs (through memrun): raw/a.cpp `verified` (raw/a.out), raw/b.cpp `verified` (raw/b.out). a.cpp
  defines `cap` to return 4 with no contract in sight; b.cpp proves `use() == 3` from hc.h's `ensures(r, r == 3)`.

### B1 root cause (confirmed)
- `note_directive` (src/backend/pp_scan.cpp, inside `read_identifiers`, the new lambda) calls `pragma_words(..., end, true)`
  to get a directive's `last_line` and `words`, for EVERY `#`/`%:` line, not just `#pragma`. `pragma_words` takes a block
  comment to run over newlines and ends the directive at the first `*/` outside one.
- `pragma_words` scans literals with `literal_end` = `quoted_end` (an ordinary string). It does NOT use `raw_end`, and it
  tokenizes pp-numbers with `'`-digit-separators. So where the front end reads a C++ raw string `R"(" ... )"` or a C char
  literal `'$ /* '`, `pragma_words` reads a short string / a pp-number and then takes the trailing `/*` for a comment opener,
  extending `last_line` to the next `*/` anywhere below.
- Nothing guards a `#define` line against this literal ambiguity: 0074 item 18's floor check (`kFloorCommentCause`,
  `kFloorBackslashCause`) fires only on `#include`/`#include_next`/`#import`/`#embed`/`#warning`/`#error`/`#pragma mark`.
- `test_pp_directives` (selftest.cpp) has no case with a raw string or an ambiguous literal on the directive line; the
  comment cases all close. The mechanism has no regression test.
- Fix direction (not my call): `pragma_words` must read raw strings with `raw_end` and must not diverge from the front end on
  literal spans on a `#define`/`#undef` line; or the directive-span ambiguity must reach `ambiguous_source_text` as the
  include-line and live-text scans do; and the raw-string/literal case needs a must-fail test.

### Fail closed (checked)
- The exit-3 paths all refuse, none skips: facts not collected; primary or a file "cannot be found"; a file "read in two
  ways"; output cannot be followed; output names other files than the records; "no #include line"; last line "holds no
  #include directive"; a scan miss of a macro line; a bad invocation tree. Odd names (quote, blank, `#`), a symlink, a hard
  link, the primary under a symlink, two headers spelled `h.h`, and relative names from three cwds are all judged by (dev,ino)
  identity; none slips. The gate survives --keep-vpr, --strict-init, --strict-owner, --timeout, -D, and every self-test hook.
- Note (rides on B1): where the false comment range covers the last include, the run ends exit 3 "holds no #include
  directive" on a VALID program (raw/r2.cpp, raw/r3.cpp) -- fail-closed, but a tool-failure category for a correct program.

### Invariant 4
- No inhale/assume/axiom added in the diff (grep clean). Correct: the rule only adds refusals under `unsupported_annotation`.

### Invariant 2 (note, not blocking)
- This snapshot is src-only: no tests/ files land here. The end-to-end must-verify/must-fail tests are the test-mutator's
  drafts (edg-backend report 2: positives 30/30, negatives 87/91), not yet committed. B1 has no draft among them.

### Not determined
- Whether B1's literal-ambiguity divergence has a form that also moves `m_last` UP while keeping the front end's include
  intact AND leaving live text between the false and true last include (a second, non-erasing route). I found only the
  erasing-macro route (DROP) and the exit-3 route. Settling it needs enumerating pragma_words-vs-front-end literal
  disagreements on every directive kind; I ran out of box time.
