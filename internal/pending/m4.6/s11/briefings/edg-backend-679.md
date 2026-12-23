# edg-backend-679 (M4.6 session 11): `ambiguous_source_text`, the shapes read in two ways are refused

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s11`), then the RULE: `internal/decisions/0074-ghost-sequences-and-
ghost-code.md`, the paragraphs "Shapes read otherwise than the compilers read them" and "**The rule for them (M4.6 session
11 ...)**" (uncommitted draft in the worktree; it wins over this briefing), and `$S/il-analyst-679-report-1.md` (holes H1
to H4 and why). Role `edg-backend-679`: reports `$S/edg-backend-679-report-<k>.md`, state `$S/edg-backend-679-state.md`,
scratch `$S/edg-backend-679/`. **You own `src/backend/`, `src/driver/` (the driver's self-test) and nothing else.** Machine
share: 1 verifier run (hook runs only); builds `-j 6` under `flock $W/build/m4.6/build.lock`.

**Why.** cerastes verifies the program EDG's preprocessor reads; the user runs what gcc or clang reads. Where a text is read
two ways a wrong program verifies, with no macro needed (`$S/probes-a3/p/q07v_value.c`, `cr2_nomacro.c`;
`$S/il-analyst-679/probe/h1.c` to `h4.cpp`). The scan (`src/backend/pp_scan.cpp`, called from
`check_preprocessor_operators` in `annotation_checks.cpp`) refuses such a file.

**Build:**
1. In `pp_scan.{h,cpp}`: a function of its own beside `pp_identifiers` (for instance `pp_ambiguities(text, cplusplus, macro_text)`,
   returning the first or every place with a reason text), which finds
   - rule (1): the five line readings, compared at every newline in one pass per reading (or side by side line by line); the
     state at a newline is code, block comment, or raw string with its closing delimiter; report the first newline where
     they are not all equal, at that newline's physical line (in the file as written), then stop comparing;
   - rules (2), (3), (4) (a) to (d) as the record states them. (4) (c) and (d) in C++ only.
   Share the lexing between readings through one small lexer with a `LineReading` descriptor (separator, header mode, raw
   diagnostics line), not five copies. Do not fold it into `read_identifiers`: that reader's four readings and their verdicts
   stay as they are, except rule (5). A quote after a number that holds `$`, a high byte or a UCN stays
   `preprocessor_scan_incomplete` as today; an unterminated literal stays `preprocessor_state_change`: a program refused
   today keeps exactly its errors (when a file has any of today's scan refusals, `ambiguous_source_text` may only be added if
   no existing test changes; prefer: report (1) and (4) only when the file's identifier reading succeeded and it has no
   unterminated literal. Say in the report which you chose and why; the soundness condition is that a file is never accepted
   while one of the rules applies).
   - rule (5): in `read_identifiers`, the pieces of a run that holds a byte from 0x80 (identifiers, pp-number runs and
     `report_runs` alike), as `pp_raw_scan` splits; the unsplit run stays; one shared helper with `pp_raw_scan`. A piece is
     never a `macro_operands` exemption. No duplicate error on one line for one name.
2. A new diagnostic `ambiguous_source_text` in `diagnostics.def` beside `preprocessor_scan_incomplete`:
   `"%s: the front end, GCC and Clang do not all read this text the same way, so cerastes could verify another program than the one that is built (decision 0074 item 18)"`
   with a short `%s` that names the cause in the user's terms and, where there is one, the remedy (for (1): "a comment or raw
   string literal that only some of them open on this line (...): write it on a line of its own"). For (1) name the construct if
   you can do it cheaply and correctly (the first reading pair that differs tells which: a digit separator, a header name, a
   `#warning`, `#error` or `#pragma mark` line); else a general text.
3. In `annotation_checks.cpp`: called on every own file where the scan reads it (same loop, both modes), at the line found
   (not at line 1), and on every macro text of the IL for (4) and a carriage return (position: the `#define`, or none), once
   per macro; a system macro's text too. Fix the false comment of session 10's Audit A4 S3 (`scan_config_macro_text`:
   "nothing is reported here") while you are there. Update the header comments of `pp_scan.{h,cpp}` (they are the reader's
   specification) and keep them true.
4. The driver's self-test (`src/driver/selftest.cpp`): cases for each cell of the record's table (a disagreement and an
   agreement for each), for each of (2) to (5), for CR LF, for a multi-line comment after an ordinary header name (accepted),
   for spliced lines, and for the position reported.
Positive identification everywhere: a shape you find that the record does not cover is reported to the orchestrator at once.

**Then:** build; `scripts/format.sh --check`; the self-tests; run on the new binary with the hook
(`--cerastes_verify_selftest=silicon_timeout`): every file under `$S/probes-a3/{p,w,inc}`, `$S/il-analyst-679/probe/h*`,
and `tests/annotations/negative/pp_*`, `tests/scalar/negative/config_read_*` (unchanged verdicts for the tests). Report each
outcome in a table (file, before with `$S/frozen/base/cerastes`, after). Freeze the binaries to `$S/frozen/c1/` (as
`frozen/base`: SHA256SUMS, README last) and hand back. The test-mutator writes the tests under `tests/`; the auditor reads your
diff after that. No commit. Keep the change small: this is one page of lexer, its diagnostics and self-test.
