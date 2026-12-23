# M4.6 session 10 (2026-12-21/22): details behind the status entry

## Commit (branch `m4.6`)
- `0d353fb0`: question 667's rule (`config_macro_read`, decision 0011 item 4's sub-item), the shared reader's fix
  (question 676, decision 0074 item 18 amended), record 0075 item 14's S2 closed for the listed names; `src/backend/`
  (`config_macros.{h,cpp}` new; `pp_scan.{h,cpp}`, `annotation_checks.{h,cpp}`, `macro_channel.{h,cpp}`,
  `diagnostics.def`, `encode.cpp`, `CMakeLists.txt`), `src/driver/selftest.cpp`, `internal/encoding.md` (the rule's
  section; question 668's paragraph, carried from session 9); the harness's `rejected <tag> @ none`
  (`scripts/run_tests.py`, `scripts/test_run_tests.py`, `tests/README.md`); 80 new tests, a header and two doc examples (83 new files); the re-expected pair
  (question 673) and the re-pointed `twin:` lines; pages `verifying.adoc` ("Macros your build defines differently",
  the full list; the scan's limits), `error-messages.adoc`; two doc examples.

## Builds and proofs
- c1 (86 names) -> c2 (+20 from the evidence) -> c3 (command-line tainted bodies) -> c4 (linux/unix off the formed
  route: withdrawn) -> c5 (+ group H, rule (iii), the paste gate on the reader's tokens) -> c6 (the gate on raw bytes
  split from the pieces; the reader's digit separator) -> c7 (an unreadable macro text refused; raw runs split at
  high bytes).
- Differentials against `6e27aaf7` (edg-backend-base reports 2 to 7): c3 STOP (5 tests: `unix` formed from `u`, `n`,
  `i`, `x`); c4, c5, c6, c7 as pre-registered: every common `.vpr`/`.map` byte-identical (25,384), only the
  re-expected pair's 8 files left the base, rejections changed for no existing test, the 124 existing
  `preprocessor_state_change` rows intact, raw texts identical after normalization, the VIR self-test identical
  (4,802 / 1,418, 0 problems), the new `.vpr` files lint clean. c7: 148 rejection rows added over 73 files (72 new + the pair), none removed or changed; no existing run newly `preprocessor_scan_incomplete`; the 17 new `.vpr` files lint clean.
- Driver self-test: 302 checks at the base; 613 on c7. `scripts/format.sh --check` clean.
- The new and changed tests through `run_tests.py`: c6 242 passed, 11 failed (all expectations of new tests,
  corrected under question 160); c7: 91 files, 249 passed, 0 failed (native-ok clang 37, GCC 37); the harness self-test (`test_run_tests.py`) whole: 1,448 tests, OK (1 skipped).
- The generated reader check (`readergen.py`, two seeds, 8,332 shapes, 9,226 cases live under gcc-16 or clang-21):
  0 escapes on c6 (8 on c5).
- Docs: `build_docs.sh` and `check_doc_examples.py` (sources and `--html`) clean after three span fixes.
- `viper_mutate.py`: not applicable (the item's must-fail tests are rejections; no new check rows).

## The full check (box, container `m4.6-s10-check`, lane `~/cerastes-e1e2/base` at `0d353fb0`)
- 23:51:47Z to 02:14Z, 24 jobs (load 90 to 300: M4.7's check and others' CI), incremental build (the recipe's
  `bootstrap.sh --build-only`): exit 1. Ran green: the static stage, the EDG configuration, the harness self-tests;
  the tests 31,137 passed, 1 failed (`tests/memory/negative/heldgroup_lend_strcpy_into_range_param_wrong.c` [c++20],
  Silicon > 300 s), 12 skipped, native-ok clang 5,997 and GCC 5,997. `box-full-check.log.gz`.
- 02:35Z to 02:55Z, 48 jobs (load about 20): `tools/check-remainder.sh` (check.sh's stages after the tests, verbatim,
  after a rerun of the timed-out test): exit 0; the rerun 2 passed; the VIR self-test 4,802 / 1,418, 0 problems, its run
  4,802 passed, its lint 4,802 clean; the token table OK; the walker oracle; the docs 0 problems; the trees clean.
  **The orchestrator's mistake:** the rerun ran first and its `run_tests.py` replaced `build/vpr`, so the corpus lint
  read 2 files; the corpus is covered by the differential (every existing `.vpr` identical to the base's 12,696 clean
  files; the 17 new clean); the token table was run again locally over c7's full regeneration (12,709 files) and VIR
  cases: OK (`token-table-c7.log.gz`). `box-remainder.log.gz`.
- The timed-out test alone, locally on the commit's build: 2 passed in 35 s (load about 10). Question 681.

## Audits (reports in `audits/`)
- A (full round, c3): BLOCKING B1 (a command-line body forming a name by pasting, read by a system `#if`), B2 (the
  `linux`/`unix` narrowing, two counterexamples), B3 (107 public names). A2 (c5): BLOCKING B1 (the gate on the
  reader's tokens: `0'$'` hid a `##`), B2 (older: the same hid a direct read and `__COUNTER__`), B3 remainder (three
  names of cerastes's own headers). A3 (c6): BLOCKING B1 (new: an unreadable macro text read up to the failure, a
  regression of the `__COUNTER__` channel), B2 (the gate's raw runs and a non-identifier UTF-8 character), B3, B4, X1,
  X2 (older or exotic: stated). A4 (c7, scoped 30 min): PASS WITH SHOULD-FIX (S1 pins and S2 wording taken; S3, N3 carried; N1 the stated B2 residual).

## Deviations from the plan
- The design's evidence (deleted with `build/m4.6/s9`) regenerated by an il-analyst instance.
- Route (a) (reached names) added to the design; the list grown from 86 to 213 (20 settled with the advisor, 107 by
  question 675); the paste gate (not in the design); the shared reader of record 0074 item 18 changed (question 676).
- The harness gained `rejected <tag> @ none`.
- Seven builds; four audit rounds (one full, three re-reads) against the plan's one round per item.
- The test-mutator ran base probes in several runner invocations beyond "once each"; the c5 differential ran on a
  moving tree (a preview only); the c2 differential was stopped (c3 replaced c2).
- Two agents replaced near 350k tokens (edg-backend-667, test-mutator-667); the first edg-backend set group H off the
  formed-name route on its own (unsound; reverted by the fresh instance before any proof).
- After the audits: the records' and the page's wording (Audit A4's S2), the harness's `STDIN_ONLY_TAGS` line, the five
  pins of c7's fixes, and the formatting of `config_macros.{h,cpp}` (the first land failed: `format.sh --check` sees
  tracked files only; proof: the rebuilt binaries' code and data sections identical to c7's, the 151-test comparison
  identical; `object_identity.py` refused on its stale TU constants) were not read by an auditor.
- The box's full check built incrementally in its lane, as the handoff's recipe says (`bootstrap.sh --build-only`),
  not from a clean build directory.
- The macOS pins of Audit A1's S4 parked (`internal/pending/m4.6/s10/parked/`): their verdict on macOS is a guess.

## Expectation corrections (question 160, new tests only)
- `config_read_command_line_paste_undefined.c`: `@ L8` (the `#if X` line), not `@ none`.
- `config_read_hidden_direct_dollar_number.c`: `rejected cerastes-preprocessor_scan_incomplete @ L1`.
- `native-ok` dropped on `config_read_hidden_paste_{control,dollar_digsep,utf8_digsep}.c` and the `.cpp` (gcc's
  `-Werror=expansion-to-defined`).
- The re-expected pair at L9 and L15 (question 673; two errors each: the formed name and the record).
- The one-letter pin moved from `tests/scalar/` to `tests/scalar/negative/` before its first run on the build.
- `config_read_unreadable_define_body.c`: one error at L8 expected; c7 gives two (`@ L1` and `@ L9`).
- `config_read_command_line_paste_gate_utf8.c`: written with `DROP(Y)` instead of Audit A4's `#include XSTR(Y.h)`
  (the front end stops on the mangled file name, and a computed-include fixture trips the helper lint).

## Settled without the owner (with the advisor), for review
Route (a); the 20 names; the gate and its split; A2's B1 and B3 remainder; the stated residual of `CHAR_MIN` and kin
(§8); `static_assert`/`thread_local` left off; `VLIBC_*` guards and `CERASTES_ATTRIBUTES_` beside `__CERASTES__`.

## Surprises
- The paste pool of 0074 item 18 counts any concatenation of the program's identifiers as formable, a paste reachable
  or not: harmless for `__COUNTER__`, not for `unix` or `fadd`.
- The design's "no flip" was wrong (question 673); its "88 names" were 86.
- Each audit round found a new disagreement between the hand-written source reader and the compilers; the lasting fix
  is to scan the front end's own tokens.
- CI run 50879192364 (the owner's push of `6e27aaf7`) stayed queued on GitHub from 19:20Z to the close.
