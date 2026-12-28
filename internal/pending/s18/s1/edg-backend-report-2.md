# edg-backend, briefing 2: Part H1 built and frozen (2026-12-27 15:40Z)

**Outcome.** Items 25 and 26 are built as the driver's last gate, with your three rulings. No corpus program is newly refused. Binaries: `S/frozen/h1` (README, SHA256SUMS, `h1.patch`). Audit next; **the proofs are not run**.
[R] = read or run this session; [I] = inferred. S = $W/build/s18/s1.

## Results [R]
- **Corpus** (`S/edg-backend/corpus.py`, no-prover hook, final binary, `corpus2.log`): 138 files, 238 runs: 41 `verified` and 31 `error` runs reach Silicon; 164 `rejected` runs print the baseline's raw text (paths normalized); the 2 runs of the doc example `system_route_rejected.c` have no baseline text and were compared by hand against the frozen base: identical.
- 24 more files with a quoted `#include` that are not on the analyst's list: 40 runs as expected (`extra.list`).
- **test-mutator's drafts** (`S/edg-backend/drafts.py`): positives 30 of 30; negatives 87 of 91. The 4: `own_text_includes_first_wrong.c` (2 runs; an `error` test, so reaching Silicon is right) and `contract_incomplete_in_header_{defined_here,requires}.c` (Part H2, not built).
- **`cerastes --selftest`**: 1419 checks passed (new: `test_pp_directives`, `test_include_stream`). `format.sh --check` clean; build has no warning.
- **The hole**: the spike's `p1/a.c` and `b.c` are refused at `#define N 3` / `4`.
- **Cost** (best of 3 or 5, load 33 to 75, so noisy): C with 200 system files 1.31 -> 1.37 s without a user header, 1.40 -> 1.32 s with one; C++ with 1105 files 35.7 -> 30.6 s and 37.7 -> 29.4 s. No measurable cost.
- **Not run**: regeneration, self-test files, rejections over the tree, lint, `run_tests.py`, `check.sh`, `run_contracts.py`, docs.

## "A last leave that maps to no #include line": can a correct program reach it? [R]
Not found. Computed include over a splice, `#include \` + newline, a header name split by a splice, `%:include`, the last line without a newline, a line comment that goes on: all map (`S/edg-backend/lastinc/`). A block comment that crosses the include line is refused earlier (`ambiguous_source_text`). [I] It stays an exit 3.

## What each reader accepts, by name
- `pp_directives` (`pp_scan`): every `#`/`%:` that begins a logical line, in every reading of the existing reader (no second reader): name, words (`<...>` one word on include lines and after `__has_include(`), first and last line; a macro name read as the preprocessor spells it.
- `include_stream` (`two_readings`): a marker with line 1 enters a file, a later line of a file below returns; anything else: nothing (exit 3). "The last include" = the last return **to the primary file** from a subtree that entered a user header.
  N1: a primary-file token before it. N3: brackets nest (digraphs), last token `;`, or `}`/`%>` followed by an identifier or keyword that is no operator spelling, by `[` `[`, or by nothing, or no token.
  A `#`, `%:` or `##` token inside a line: the markers are not followed and the run is refused at the header.
- Above the last include (`judge_directives`): `include`, `if ifdef ifndef elif elifdef elifndef else endif`, `error`, `warning`, the null directive, `pragma once`, `pragma GCC diagnostic` (the forms of `pp_accepted_pragma`), a `define` of a plain name that passes (i) and (ii). Everything else refused at its line.
- (i): protected files by `pp_raw_scan` runs, user headers by `pp_identifiers`, `-D` replacement lists by raw runs. (ii): the records.
- `collect_include_facts` (`macro_channel`): every file record (user = not system, library or vlibc source, by canonical path); and only where a user header was opened: roots in the primary file or nowhere known, records rooted in a header that end neither in the root's start file nor their own (**an end that is not known counts**; no corpus record trips it), `__BASE_FILE__` records rooted or starting in a header, per macro one place outside the primary file or unknown, the primary file's macro-entry lines.

## Exit 3 (each with its text, "internal error in the check of the includes: ...")
Facts not collected; the annotated output missing; a file that cannot be `stat`ed; one identity read both as user and protected; the output cannot be split or followed; the files of the output and of the records differ; the primary file's directives unreadable; a user header with no include line; the include line holds no `include`/`include_next`/`import`; the output's return is on another directive than the records'; a macro entry above the last include on a line that is no `define`/`undef`; no `#include` line for a file that a report names. Also `collect_include_facts`: an inconsistent invocation tree (the existing `internal_inconsistency`).

## For you (choices I made; say if one is wrong)
1. **"Where the output last leaves a user header"** is read as the return to the primary file, so a user header reached through a system header is judged after the system header's rest. Nothing primary stands between.
2. **N2 (i) judges the root records** that start in the primary file (their start and end), not nested ones: a nested record of a root in a directive starts in a macro definition. A root outside a directive is refused itself.
3. **A primary file opened again** (with a user header) is reported alone: its markers name both copies alike, so nothing else is judged in that run. A copy of the primary file is no user header (ruling 3).
4. **Texts.** Directive and live text: the record's sentence; a `#define` adds `, and the name `N` is also in "f", line n` or `the macro `N` is also expanded in ...`; one text for the header's end; own texts for `#include_next`/`#import`, the copy and the builtins. The tag is `unsupported_annotation` without the "(decision 0037)" template.
5. **Order in the run**: behind `check_unlisted_pragmas`; the annotated reading is read before its `stop()`.

## Functions touched
- `encode.cpp`: `verify_encode` only (one call, `collect_include_facts`, after the emitter, before `encoded = true`).
- `two_readings.cpp`: `tokenize` and `struct Stream` (records the named markers; new `struct Marker`); new `include_stream`, `identity_of`, `file_text`, `replacement_of`, `class IncludesFirst`, `check_includes_first`. `two_readings.h`: `IncludeKind`, `IncludeStream` and the two declarations.
- Elsewhere: `verify_main.cpp` (`verify_command`: the output kept, the call); `verify_config.h` (`IncludeFacts`); `macro_channel.{h,cpp}` (`name_is_protected`, `collect_include_files`, `collect_include_facts`); `pp_scan.{h,cpp}` (`PpDirective`, `PpHazards::directives`, `pp_directives`, `pragma_words` with header names, `note_directive`, the merge in `pp_identifiers`); `selftest.cpp`; `internal/encoding.md`, `internal/il-inventory.md`.

Counsel calls: none. Item 27 (Commit 2) needs nothing undone here: its report is the back end's, at the end of item 8's walk.
Still running, on purpose: the watchdog, pid 1638595.
