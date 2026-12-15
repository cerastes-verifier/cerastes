# test-mutator-a report 1 (M4.5f3 session 5, rule R10 tests, steps 1 and 2)

Written 2026-12-15 01:59 UTC. **Outcome: steps 1 and 2 done; no `run_tests.py` run (waiting for the go); no process of mine running.**
Header check by import [R] (`run_tests.read_header` on all 25 files and `cross_file_problems` for every area): 0 bad headers, no twin-rule problem. It is not `--check-headers` itself (step 3).
A probe [R] with `scripts/cerastes-fe.sh --c23|--c++20 <file>` on the LIVE (not frozen) `build/cerastes-fe`: the live build already has R10; its first error line for every re-expected file and every `lemma_reject_unanchored_*` file is the R10 refusal at exactly the line I registered, in each mode the file runs in; the `lemma_wrapped_*`/`lemma_prefix_extension*` files show only the fe's own "ghost code is read only by `cerastes verify`" at the lemma line (no R10 refusal). This is evidence, not a test result; the frozen build decides.

## Step 1: the four re-expected files (expect line only changed where the owner's answer pre-approves)
| file | was | now |
|---|---|---|
| `tests/annotations/lemma_raw_spelling.c` | `verified` | `rejected cerastes-ghost @ L8` (the `[[cerastes::ghost(void lem(int n)` line), `native-ok` kept (the raw attributes stand inside `#ifdef __CERASTES__`; the #else builds) |
| `tests/annotations/lemma_file_scope_ghost.c` | `verified` | `rejected cerastes-ghost @ L9` (the `CERASTES_GHOST(void lem(int n)` line), `native-ok` kept (the macro is nothing natively) |
| `tests/annotations/negative/lemma_raw_spelling_wrong_ensures.c` | `error postcondition @ L12` | `rejected cerastes-ghost @ L9` |
| `tests/annotations/negative/lemma_file_scope_ghost_wrong_ensures.c` | `error postcondition @ L13` | `rejected cerastes-ghost @ L10` |
Each header's `Pins:` line is rewritten and a `// Re-expected by the owner's answer to the handoff's question 1 (2026-12-15, option (a); record 0074 item 13 ...)` line is added; the old `Pre-registered` lines stay as history. In the two twins I moved the `// <- here` marker from the closing brace to the lemma's first line (comment only). Bodies unchanged.

**Twin links (the harness requires a twin target of outcome `golden`/`verified`; a rejected positive is neither, tests/README.md "Twins") [R: README.md:871-890]: the twin links had to change, `twin:` lines only (no line count change, so no `expect` line moves):**
- `negative/lemma_raw_spelling_wrong_ensures.c`, `negative/lemma_reject_dropped_semicolon_raw.c`, `negative/lemma_reject_dropped_semicolon_raw_prefix.c`: `twin: tests/annotations/lemma_raw_spelling.c` -> `tests/annotations/lemma_wrapped_define_l.c`.
- `negative/lemma_file_scope_ghost_wrong_ensures.c`, `negative/lemma_reject_dropped_semicolon_macro_prefix.c`, `negative/lemma_reject_dropped_semicolon_macro_gnu_prefix.c`: `twin: tests/annotations/lemma_file_scope_ghost.c` -> `tests/annotations/lemma_wrapped_define_w.c`.
The three `lemma_reject_dropped_semicolon_*` files' `Pins:` prose still says "with the `;` this is `lemma_raw_spelling.c` or `lemma_file_scope_ghost.c`" (now stale: those are refused): I did not touch prose or lines in them (their `expect: frontend-error ... @ L7/L8` must keep their lines); the orchestrator decides whether to have it rewritten in place (same line count). The two re-expected positives are now `rejected`, so the "every positive is named by a twin" rule no longer applies to them; they have no twin links of their own.

## Step 2: new tests (all pre-registered before any run; each header names record 0074 item 13 "Superseded in session 5" and edg-backend-report-2.md)
Rejected, `tests/annotations/negative/`, `twin: tests/annotations/lemma_dbl_twice.c` (the must-verify control: a lemma written `CERASTES_LEMMA(...)`), the lemma is never called (a refused lemma is not read, no second diagnostic):
| file | modes | expect | the one cause |
|---|---|---|---|
| `lemma_reject_unanchored_raw.c` | c23, c++20 | `rejected cerastes-ghost @ L8` | the raw `[[cerastes::ghost(G)]];` |
| `lemma_reject_unanchored_ghost_macro.c` | c23, c++20 | `@ L9`, `native-ok` | `CERASTES_GHOST(G);` at file scope (native: an empty declaration) |
| `lemma_reject_unanchored_hand_assert.c` | c23, c++20 | `@ L14` | a hand-written `static_assert` (`true` in C++, `1` in C23, as the header's anchor) then the raw attribute |
| `lemma_reject_unanchored_hand_assert_extension.c` | c23, c++20 | `@ L14` | the same with `__extension__` before the attribute |
| `lemma_reject_unanchored_hand_assert_deprecated.c` | c23, c++20 | `@ L14` | the same with `[[deprecated]]` before the attribute |
| `lemma_reject_unanchored_hand_assert_extern_c.cpp` | c++20 | `@ L10` | the same with `extern "C"` before the attribute |
| `lemma_reject_unanchored_hand_anchor.c` | c23, c++20 | `@ L8` | a hand-written `CERASTES_LEMMA_ANCHOR_` before the raw attribute |
| `lemma_reject_unanchored_define_static_assert.c` | c23 | `@ L10` | `#define static_assert(c, m) int zz; static_assert(c, m)` before `CERASTES_LEMMA(G)` (condition (ii): the assertion's tokens originate in the program's macro) |
| `lemma_reject_unanchored_define_static_assert_cpp.cpp` | c++20 | `@ L10` | the same in C++ (UNSURE: edg-backend measured C only; its report 3 should state C++; a first-run correction with the reason in the header if it differs) |
Not native-ok except `ghost_macro` (the raw attribute is an unknown scoped attribute natively; the `#define static_assert` files not measured natively; negative tests are exempt from native-ok policy anyway).

Must-verify, `tests/annotations/` (modes c23, c++20; `native-ok` on each, each caller `use` relies on the lemma's `ensures` with a `CERASTES_CHECK(x < 1001)`), each with a twin `negative/<name>_wrong_ensures.c` expecting `error postcondition @ L<closing line of the lemma>` (`native-ok`):
| positive | wrapper | twin line |
|---|---|---|
| `lemma_wrapped_define_l.c` | `#define L(...) CERASTES_LEMMA(__VA_ARGS__)` | L15 |
| `lemma_wrapped_define_w.c` | `#define W CERASTES_LEMMA` | L15 |
| `lemma_wrapped_id.c` | `ID(CERASTES_LEMMA(G))`, `#define ID(...) __VA_ARGS__` | L15 |
| `lemma_prefix_extension.c` | `__extension__ CERASTES_LEMMA(G)` | L14 |
UNSURE on the twins: the line when the lemma's tokens pass through a wrapper macro (the postcondition row's position: the closing `}`'s own line, as for a direct `CERASTES_LEMMA`; recorded in each header; a first-run correction needs the reason in the header, question 160).

**Prefix before a direct `CERASTES_LEMMA`:** grep of `tests/` for `__extension__`, `[[deprecated]]`, `extern "C"`, `alignas` before `CERASTES_LEMMA` found no existing must-verify (only `lemma_reject_extern_c_block.cpp`, a lemma inside a block, refused), so I wrote `lemma_prefix_extension.c` for `__extension__` [R: native probe, below]. **Deviation:** `[[deprecated]] CERASTES_LEMMA(...)` has no must-verify: EDG accepts it (edg-backend t-probe c8.cpp) but no compiler builds it natively [R: gcc-16 and clang-21 in C23 and C++20 refuse `[[deprecated]] static_assert(...)`: "expected identifier or '(' before 'static_assert'" and "an attribute list cannot appear here", scratch `build/m4.5f3/s5/test-mutator-a/n1.c`] and native-ok is required of a positive in `tests/annotations`. `__extension__ CERASTES_LEMMA(...)`, `L`, `W` and `ID` builds with gcc-16, g++-16, clang-21, clang++-21 [R: scratch n2.c, `-Wall -Wextra -Werror -U__CERASTES__`]. A program that verifies but does not build natively is the fail-safe the record names; if the orchestrator wants the `[[deprecated]]` acceptance pinned, it needs an exemption the harness does not have: that is a question, not something I built.

Not done / for the orchestrator: (a) no `// <- here` on `ID(...)` in the positive (none needed); (b) the generator `build/m4.5f3/s5/test-mutator-a/gen.py` wrote the new files; it must not be rerun (it overwrites); (c) `extern "C"` hand-assert twin: UNSURE whether `lemma_reject_extern_c_block`'s rule (lemma inside a linkage specification) also fires for a single `extern "C" [[...]];` declaration: a second error at the same line would break the one-error expectation; the first run decides.

## Files changed (all under tests/annotations/)
Re-expected: `lemma_raw_spelling.c`, `lemma_file_scope_ghost.c`, `negative/lemma_raw_spelling_wrong_ensures.c`, `negative/lemma_file_scope_ghost_wrong_ensures.c`. `twin:` relinked only: `negative/lemma_reject_dropped_semicolon_raw.c`, `..._raw_prefix.c`, `..._macro_prefix.c`, `..._macro_gnu_prefix.c`. New (17): the 9 `negative/lemma_reject_unanchored_*`, `lemma_wrapped_define_l.c`, `lemma_wrapped_define_w.c`, `lemma_wrapped_id.c`, `lemma_prefix_extension.c` and their four `negative/*_wrong_ensures.c` (9 + 4 + 4 = 17 new files).

## Step 3 plan (on the go)
`scripts/run_tests.py -j 4` once, timed, on the 4 re-expected files, the 17 new files and (since I relinked their `twin:`) the 4 `lemma_reject_dropped_semicolon_*` files; then `scripts/run_tests.py --check-headers`. Processes: none running.
