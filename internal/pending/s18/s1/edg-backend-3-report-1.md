# edg-backend-3 report 1 (S18 session 1, briefing 4: the fix round of Part H1 after Audit H), 2026-12-27

**Outcome: B1 is closed, the two raw/ exit-3 programs are refused for a real reason, the four texts are rewritten.** Frozen as
`S/frozen/h1b` (README, SHA256SUMS, h1b.patch), patch also `S/edg-backend-3/h1b.patch` (838 lines, against
`refs/tmp/s18-s1-h1a`). No proofs run: a re-read comes first. [R] = read or run this session; [I] = inferred.
S = .claude/worktrees/s18/build/s18/s1.

## Decisions for you
1. **One refusal that record item 25 does not name** [R]: "this `#include` goes over lines in a way that is not supported: write it
   on one line" (tag `unsupported_annotation`, at the `#` line). It fires when the scan cannot place the line the front end names for
   the last include: a computed include with a comment over lines before `include` (`# /* c\n */ include HDR`), or with a blank after
   a splicing backslash. It replaces an exit 3. The record's text needs a sentence, or say what else to do.
2. **A backslash followed by blanks does not join lines for the exemption** (the narrowest reading; EDG, GCC and Clang do join, with
   a warning). A macro call on the second line of such an `#if` is now refused [R: probes edg-backend-3/probe/bs.c; bsc.c shows decision 1's text]. Fail closed; say if you want it joined.

## 1. B1 [R]
- `PpDirective::last_line` is now the narrowest reading: the `#` line and the lines that a backslash immediately before the newline
  (CR LF too) joins to it, on the raw text (`narrow_directive_end`). Only `if`, `elif`, `include` lines exempt
  (`IncludesFirst::evaluated_by_directive`; every entry that covers the line must agree).
- `raw/`: a.cpp, a_control.cpp, c1/c2/c7.c, c1/c2/c4/c6.cpp refused at the `DROP(` line; c5.cpp refused by the front end (#14);
  r2.cpp, r3.cpp refused (`N` is in hn.h); r1.cpp refused as before (0074). b.c, b.cpp, c3/c8/c9/c10.c reach Silicon, and are right
  to: there the `/*` really opens a comment in the front end's reading.
- (c) r2/r3: the `#include` is found by its `#` line. The floor rule of 0074 item 18 already refuses a comment over lines behind the
  name; what still goes over lines (`# /* c */` before `include`, a `//` comment with a splice, a splice with a blank) is placed by
  `include_end_line`, which reads only blanks, comments and a header name (no literal).
- (d) done: `pragma_words` reads a raw string to its delimiter and continues a pp-number over `'` only before an ASCII letter,
  digit or `_`. No test or doc example has such a pragma line [R: grep]. Soundness does not rest on it.

## (b) Every use, and what a wrong range or word does
| what | used by | too long / too short / two readings |
|---|---|---|
| `line` (the `#`) | judge_directives (the cut at the last include, report line), judge_live_text's cut | a single line, no range |
| `last_line` (narrow) | the exemption | too short: refused. Too long: only if the front end did not splice `\`+newline, which it does. Readings: all must say if/elif/include |
| | `definition_at` (cross-check of the IL's macro entries) | too short: `name_line` or else exit 3; too long: as above |
| `include_end_line` | `include_at` (the last include; the output's return) | too short: unplaced, refused (decision 1). Too long: reads no literal |
| `name_line` | `definition_at` | only comments precede the name, one reading |
| `directive_at` (old) | removed | |
| `include_line_for` | copy of the primary file, header-end and builtin reports | chooses a report line only |
| `name` | accept/refuse above the last include, the exemption | only comments precede it; entries of all readings are each judged, one refused entry refuses |
| `words` of `#define` | the name for (i)/(ii) | only comments precede the name |
| `words` of `#pragma` | the accepted forms | must equal `line_words` (the narrow lines alone) and an exact form; any further token refuses |
| `words` of `#include` | the text of the report only | |

## 2. The second route: can a misreading move the last include, or hide text or a directive line? [R: code; I: the last step]
- **The last include is not the scan's choice.** It is the greatest `include_line` of the front end's user-header records, and the
  output's return marker must give the same `#` line. The scan only finds the include directive holding that line, by ranges that
  read no literal. A scan that misses it gets the earlier include line and **refuses** (decision 1), or exit 3; never accepts.
- **Live text** comes from the output's tokens (N1) and the invocation records (N2), not from the scan. The one scan-dependent part
  is the exemption, now one logical line of an `#if`/`#elif`/`#include`. A call confined to it cannot take in another line, so no
  `#include` or directive can vanish into it. (Inside a real directive the front end ends a call at the line's end: errors #18/#274.)
- **A directive line hidden from every reading** needs the reader of 0074 item 18 to differ from the front end in its own reading
  (one of its four is the front end's), not `pragma_words`. Per kind: include, conditionals, `#error`, `#warning`: accepted anyway.
  `#define`, `#undef`: the IL has an entry for both, and the cross-check ends in exit 3. `#pragma`: not judged by this rule then; it
  is record 0017's closed list, which leans on the same reader. `#line`, `#include_next`, `#import`, `#embed`, other names: would
  be missed by this rule [I: no such misreading found]; a `#include_next`/`#import` of a user header is still in the records.
- Tried [R]: the raw/ forms; `__has_include(<a/*b>)` (refused by 0075), a `$` number before a quote (refused by 0074), a lone CR
  (refused by 0074; the front end ends no line at it), form feed/VT before `#`, CR LF with splices, a call over the end of an
  `#if`/`#include` line (front-end error). Nothing got through.

## 3. Texts (lines and tags unchanged) [R: probes]
- `#define`, name held by a protected file: "... if the system headers read this macro, define it in a header that every file
  includes first, and if not, define it below the includes". Other names: as before.
- Header end: "the header brought in here does not end what it begins, so the text after the include can finish it: " + one of
  `in "F", line N, a `{` is not closed: finish it in that header` / `a `)` closes nothing` / `there is no `;` after the last `3``
  / `the last `}` can be continued by the text after the include: write a `;` after it in that header, or a declaration that begins
  with a name` / `a macro call that starts in "F" does not end there: write the whole call in that header` / `a macro call or a `#`
  line in "F" is cut at the end of a file: write the whole of it in that header` (no probe reached this last one).
- Builtins: "`__BASE_FILE__` (in "F", line N), which is the name of the file that is compiled, ...: take it out of the header";
  `__INCLUDE_LEVEL__`: "which counts how deep the `#include`s are"; from `-D`: "take it out of the option".
- The primary file again: "this file includes itself (as "F")" or "the header "H" includes this file (as "F")" + ": that copy is
  read with what stands below the include, so it would not mean the same in every file: put what both need into a header".
  (`IncludeFile` has a new field `includer`; `IncludeStream` carries what ends open, its file and line.)

## 4. Checks [R]
- `cerastes --selftest`: 1446 passed (new: the narrow ranges with both B1 forms on `#define`, skipped `#elif`, `#if`; splices; a
  comment over lines; include and name lines; `test_includes_first`, the exemption end to end with synthetic facts).
- `format.sh --check`: 177 files conform (I ran the pinned clang-format on my seven files only). Build without warning.
- `corpus.py` (138 files, 238 runs): the same counts as h1, and every output byte for byte h1's (/tmp names normalized). The two
  "no baseline text" rows are h1's. `extra.list`: 24 files, 40 runs ok.
- `drafts.py`: pos 33 of 33; neg 92 of 96, the same four as before (the `error` twin, and H2's).
- test-mutator-2's `out/h1/*.json` again (`S/edg-backend-3/h1again.py`, hook only): 258 runs; 45 differ in text only; 5 differ in
  result, all of them its B1 drafts, verified by h1 and now refused at their `expect:` lines (L8, L8, L10). One draft is gone from
  disk (`memory/negative/own_text_structure_member_own_contract.c`, renamed by its author [I]).
- **Not run:** proofs, `run_tests.py`, `check.sh`, regeneration, the self-test binary of VIR, lint, `run_contracts.py`, the docs
  build, timing. The page `verifying.adoc` was not read against the new texts.

Files changed: `src/driver/{two_readings.cpp,two_readings.h,selftest.cpp}`, `src/backend/{pp_scan.cpp,pp_scan.h,macro_channel.cpp,
verify_config.h}`, `internal/{encoding.md,il-inventory.md}`. Counsel calls: none. No process left running (the session's watchdog is
edg-backend's, not mine).
