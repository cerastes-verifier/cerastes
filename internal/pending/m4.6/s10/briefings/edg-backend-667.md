# edg-backend-667 (M4.6 session 10): build question 667's rule, `config_macro_read`

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s10`); then **the record**, decision 0011 item 4's new
sub-item "No configuration macro read in a verified file" (`internal/decisions/0011-verify-driver.md`, search for
that title): it wins over the design where they differ; then the design `internal/pending/m4.6/s9/667/design-667.md`
(§1.4 the list, §2 the detectors and where they go, §2.4 the diagnostic and the run order, §3.2 the self-test, §5 the
risks); then record 0074 item 18 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`, "As built", (a) tainted
names, (b) formable names: the `__COUNTER__`/`_Pragma` channel whose machinery this rule reuses) and the code it names
(`src/backend/pp_scan.{h,cpp}`, `check_preprocessor_operators` and `pp_macro_definitions`/`pp_tainted_macros` in
`src/backend/annotation_checks.cpp`, `src/backend/macro_channel.cpp`'s `report_program_macros_in_protected_files`, the
last gate in `src/backend/encode.cpp`). Role `edg-backend-667`: report `$S/edg-backend-667-report-<k>.md`, state
`$S/edg-backend-667-state.md`, scratch `$S/edg-backend-667/`. **Machine share: 2 verifier runs; builds `-j 8` through
the build lock.**

**Your files:** `src/backend/` (new `config_macros.h`/`config_macros.cpp`, `diagnostics.def`, `pp_scan.{h,cpp}`,
`annotation_checks.cpp`, `macro_channel.cpp`, `encode.cpp`, and whatever header these need), `src/driver/selftest.cpp`
(and the driver's self-test case files if there are any), the CMake source list, `internal/encoding.md`. Nothing
under `tests/`, `scripts/`, `doc/`, `third_party/`; no other file of `internal/`.

**Phase 1 (now): read and plan; no edit of `src/` until `$S/go-667.md` exists** (the orchestrator writes it after the
record's review; it may add to this briefing). Write your plan to `$S/edg-backend-667/plan.md`: which function does
each part of the record (the direct reads, (a) reached/tainted names, (b) formed names, (c) the expansion records,
the command-line bodies, the exemptions, the order at the last gate), with file:line anchors, and the answers to:
1. Does `pp_identifiers` join backslash-newline splices (a name split across lines is reported as one identifier at
   the line where it starts)? [R] with the code line and a probe.
2. The record's "verified file" is one predicate for every route: the main file, user headers, library files (0030
   item 4) and vlibc's own sources; not a system file, not `<cerastes.h>`. Which existing predicate is exactly that
   (`own_source_file`? `seq_in_verified_file`?), and does the design's D2 condition `!seq_is_protected(...)` need to go
   (it would exempt library files and vlibc sources, which the record does not)? A library file or vlibc source that
   reads a listed name is refused like the program's own text.
3. Taint for this rule: over the IL's whole macro list (every origin), the closure "a replacement list holds a listed
   name or a tainted name". The record taints only macros with a definition **outside** the verified files (a macro
   defined in a verified file has its listed body token refused where it is written, so its uses need no second
   report). Can `pp_tainted_macros` be parameterized by a target set, or does this rule need its own pass? A tainted
   name in a `#define`/`#undef` operand position is not a read (the record's operand exemption applies to listed and
   tainted names alike).
4. The diagnostic's text: the design's §2.4 sentence with its group clause; for a reached (tainted) name the message
   names the macro written and the listed name it reaches; for a formed name, the name formed; for a command-line body
   "defined on the command line". Write the exact texts in the plan.

**Phase 2 (after the go): build it.** Then:
- `scripts/format.sh --check` clean; the driver's self-test with the new cases (the list: every member spelled as an
  identifier, no duplicates, none of the user-set names of the record's "Not on the list"; the operand positions of
  `#define`/`#undef`; a spliced name) passes.
- Freeze the build into `$S/frozen/c1/` (cerastes, cerastes-fe, cerastes-vir-selftest, SHA256SUMS, README last).
- Write report 2 with the files changed, the plan's answers [R], and what you probed (a handful of the design's
  §3.2 shapes by hand on c1, through the regeneration hook or `cerastes verify`: no Silicon run is needed for a
  rejection). Hand back. The orchestrator runs the differential against the base (every existing `.vpr` identical,
  rejections gain nothing among existing tests) before the tests are run.
- Last, only if the orchestrator says so: the carried paragraph of question 668 in `internal/encoding.md` beside
  question 657's (line ~458), from record 0075 item 9's amendment.
