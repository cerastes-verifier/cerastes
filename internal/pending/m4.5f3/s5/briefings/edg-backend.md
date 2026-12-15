# edg-backend (M4.5f3 session 5): the session's baseline, then the probe for a lemma spelled without its anchor

Read first: `build/m4.5f3/s5/briefings/common.md` (the rules for every agent; they bind you). **Your files:**
`src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`. **Machine share:** 6 concurrent
verifier runs (`-j 6` / `--jobs 6`). Report `build/m4.5f3/s5/edg-backend-report-<k>.md`; state
`build/m4.5f3/s5/edg-backend-state.md`; scratch `build/m4.5f3/s5/edg-backend/`. **Never run `scripts/format.sh`**
without `--check` (format with `. build/env.sh; "$CERASTES_CLANG_FORMAT" -i <files>`). Builds through `flock
build/m4.5f3/build.lock cmake --build build/cmake`.

## Task 1: the session's baseline (now, before any edit)

`build/` holds the binaries of `bc7b702e` (the orchestrator ran the build at 01:36 UTC: the VIR self-test relinked; no
`src/` change since). Copy `build/cerastes`, `build/cerastes-fe`, `build/cerastes-vir-selftest` and
`scripts/cerastes-fe.sh` to `build/m4.5f3/s5/frozen/base/` with their sha256 (session 4's ninja rebuilt about 19
objects on every invocation because its deps log was damaged: if `cmake --build` is not a no-op, say so). Then into
`build/m4.5f3/s5/base/`, as session 4's baseline did (`internal/pending/m4.5f3/s4/reports/edg-backend-r7-report-1.md`,
"Baseline outputs", the commands and tools there): `vpr/` (`scripts/regen_vpr.py`), `selftest/` (the VIR self-test),
`rejections.txt` (`scripts/rejections.py`) and `rej-out/` (`internal/pending/m4.5f5/s4/tools/rejtexts.py`), and
`walk/` (`cmpwalk.py capture`, from `internal/pending/m4.5f3/s4/tools/pp/cmpwalk.py`). **When those five are written,
create the empty file `build/m4.5f3/s5/base/BASELINE-DONE`** (the lint-owner waits for it). The front-end sweep and the
attack script are not needed this session. Write report 1 (counts, times, sha256s) and go straight on to Task 2.

## Task 2: can the reader tell a lemma written with `CERASTES_LEMMA(...)` from one written without it? (probe, about 45 minutes)

**Background.** Record 0074 item 13 (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`, read item 13 whole,
and item 16's "As built"): since session 4 `CERASTES_LEMMA(G)` expands to the anchor `CERASTES_LEMMA_ANCHOR_` (a
file-scope static assertion: `static_assert(true, "cerastes lemma");` in C++11 and later, `static_assert(1, ...)` in
C23; `include/cerastes.h` about lines 215 to 245) and then, under cerastes only, `[[cerastes::ghost(G)]];`. Any token
written before the macro binds to the static assertion in both readings. A lemma can also be written without the
anchor: the raw `[[cerastes::ghost(G)]];` and `CERASTES_GHOST(G);` at file scope, both accepted today
(`tests/annotations/lemma_raw_spelling.c`, `tests/annotations/lemma_file_scope_ghost.c` and their twins in
`negative/`). The owner is being asked whether to refuse those (option (a), the recommended default); the answer
comes to you from the orchestrator. Your probe decides whether (a) can be built by **positive identification**.

**What the reader must establish for every lemma** (a spec-only routine at file scope that the lemma reader accepts):
the lemma's definition is exactly the argument of an invocation of the header's own `CERASTES_LEMMA` macro, written in
an own file (the main file or a non-system header), whose expansion therefore put the anchor before it. Not "a static
assertion nearby". **Must be refused (each a twin):**
- the raw `[[cerastes::ghost(void lem(...) {...})]];` at file scope;
- `CERASTES_GHOST(void lem(...) {...});` at file scope;
- a hand-written `static_assert(true, "cerastes lemma"); [[cerastes::ghost(G)]];` (C++), and the C23 spelling, with
  and without a prefix (`__extension__`, `[[deprecated]]`, `extern "C"` in C++) between the assertion and the
  attribute;
- `CERASTES_LEMMA_ANCHOR_ [[cerastes::ghost(G)]];` written by hand;
- a lemma whose `CERASTES_LEMMA` is reached through a user macro (`#define L(...) CERASTES_LEMMA(__VA_ARGS__)`,
  `#define W CERASTES_LEMMA`): refuse unless your design identifies it positively and you can say why its prefix
  binding is the same (a refusal is fine: fail closed; say which you chose).
**Must stay accepted:** every lemma in `tests/` written `CERASTES_LEMMA(...)` (about 170 files: `grep -rl
CERASTES_LEMMA tests`), with a prefix before the macro where EDG accepts one, and a lemma whose `G` holds other macros
(`CERASTES_REQUIRES`, `CERASTES_ENSURES`, `CERASTES_DECREASES`, the sequence macros).

**Probe:** with `--il_display` (and the walker) on small files, find what identifies the invocation: the IL's static
assertion entry (its position, its condition, its string; decision 0024 re-checks file-scope static assertions, so the
back end already reads them: find where), the lemma routine's positions (its declaration's start, its name), and
whether EDG records macro-invocation information you can use. The preprocessor scan (`src/backend/pp_scan.cpp`) reads
every own file's tokens: a token-level check that the lemma's definition tokens are immediately enclosed by
`CERASTES_LEMMA (` ... `)` in an own file, with `CERASTES_LEMMA` the header's macro (record 0008: a redefinition is
`annotation_macro_changed`), may be simpler than the IL; you may combine both. **Report 2:** the facts with their
evidence [R], the design you propose (what is compared, where, with which message and tag: `ghost`, the message saying
that a lemma is written with `CERASTES_LEMMA(...)` and why), the twins above with the outcome you expect, its estimate,
and anything that would be accepted that should not be. **Do not edit `src/` before the orchestrator answers report 2**
(the owner's answer and the record's amendment come first: invariant 6). Time box: 45 minutes of probing; if no
positive identification is in reach, say so plainly: then nothing is built and today's state stays.
