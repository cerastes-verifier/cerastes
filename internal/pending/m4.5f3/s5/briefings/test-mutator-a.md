# test-mutator-a (M4.5f3 session 5): the tests of rule R10 (a lemma is written `CERASTES_LEMMA(...)`), about 1.5 hours

Read first: `build/m4.5f3/s5/briefings/common.md` (the rules for every agent; they bind you). **Your files:**
`tests/` only (no `doc/`: another test-mutator instance owns the doc examples this session). **Machine share:** 4
concurrent verifier runs; **one `run_tests.py` runner at a time in the session: ask the orchestrator (a message in
your hand-back, or wait for the go in your briefing's step 3) before each run.** State file
`build/m4.5f3/s5/test-mutator-a-state.md`; report `build/m4.5f3/s5/test-mutator-a-report-<k>.md`; scratch
`build/m4.5f3/s5/test-mutator-a/`.

## Why

The owner answered the handoff's question 1 on 2026-12-15 with option (a): a lemma is written `CERASTES_LEMMA(...)` and
in no other spelling, because only that macro puts the anchor (a file-scope static assertion) before the ghost
attribute, so tokens written before it bind to the same thing for cerastes and for every other compiler. Read record
0074 item 13 whole (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`), above all its last paragraph
("Superseded in session 5"), and the edg-backend's probe `build/m4.5f3/s5/edg-backend-report-2.md` (its table of
probe files is under `build/m4.5f3/s5/edg-backend/p/`: reuse them). The edg-backend is building the rule (R10) now;
its binaries will be frozen as `build/m4.5f3/s5/frozen/a/` and its report 3 gives the message text.

## Step 1: the four re-expected files (pre-approved by the owner's answer; no other `expect:` line may change)

`tests/annotations/lemma_raw_spelling.c` and `tests/annotations/lemma_file_scope_ghost.c` (verified to rejected, tag
`ghost`, at the lemma's line as R10 reports it), and their twins `tests/annotations/negative/lemma_raw_spelling_wrong_ensures.c`
and `tests/annotations/negative/lemma_file_scope_ghost_wrong_ensures.c` (an error to rejected). Re-expect them in place
(the precedent: session 4's `pp_char_sep_harmless.c`, re-expected by Q-s4-1), each header saying why (the owner's
answer to question 1, 2026-12-15, record 0074 item 13) and dropping `native-ok` only if the file no longer fits it. Check
what the harness requires of a `// twin:` pair whose positive side is now a rejection (`tests/README.md`, the twin
rules) and do what it requires; if a twin link must go, say so in the report.

## Step 2: new tests (pre-registered before any run; question 160 for a first-run correction, reason in the header)

In `tests/annotations/negative/` (names `lemma_reject_unanchored_*`), each one `rejected cerastes-ghost` at its line, in
the modes where it applies: the raw spelling (C23 and C++20); `CERASTES_GHOST(G);` at file scope (both); a
hand-written `static_assert(true, "cerastes lemma");` then the raw attribute (C++20) and `static_assert(1, ...)` (C23),
plain and with `__extension__`, `[[deprecated]]`, and `extern "C"` (C++) between them; a hand-written
`CERASTES_LEMMA_ANCHOR_` before the raw attribute (both); a program `#define static_assert(c, m) ...` before
`CERASTES_LEMMA(G)` (C23; C++20 as the edg-backend's report 3 measures it). Must-verify, in `tests/annotations/`
(`lemma_wrapped_*`): a lemma written through `#define L(...) CERASTES_LEMMA(__VA_ARGS__)`, through `#define W
CERASTES_LEMMA`, and through `ID(CERASTES_LEMMA(G))`, each called by a function that relies on its `ensures`, with
`native-ok` where it builds natively, each with a must-fail twin (a wrong `ensures` failing at its line). A prefix
before a direct `CERASTES_LEMMA(...)` that EDG accepts (`__extension__`, `[[deprecated]]`) stays accepted: one
must-verify if no existing test shows it already (grep first; name the test that does).

## Step 3: runs

**Hand back after step 2** (report 1: the files written, each expectation and why). The orchestrator resumes you
with the go once `frozen/a` is in place and the live `build/` equals it; then run the four
re-expected files and every new file through `scripts/run_tests.py -j 4` once, timed; then `scripts/run_tests.py
--check-headers`. Report each result; a failure you cannot explain is reported, not fixed.
