# test-mutator-r7 report 1 (Task 1: the drafts; no run_tests.py run, no commit)

Outcome: 20 files drafted (1 new must-verify control, 15 new pins, 4 re-expected files, plus the generator in scratch). Every
pre-registration below was written before any run on r7. Four verifier-free or one-shot checks were run (listed at the end).
No process left running.

## Findings the orchestrator must know first
1. **The briefing's "its twin pointers stay true" is false [R].** `scripts/run_tests.py` `twin_problem` (line ~961 to 970) makes a
   `twin:` target with an outcome other than `golden`/`verified` a header error. `negative/pp_char_sep_relex.c` and `.cpp` named
   `pp_char_sep_harmless.c` as their twin; once it is `rejected` they are bad headers. I re-pointed both `twin:` lines to the new
   control `tests/annotations/pp_paste_ident_outer_harmless.c` (a `twin:` line is not an `expect:` line; said in each Pins line).
   Nothing else names `pp_char_sep_harmless.c` (grep over tests/, doc/, scripts/ [R]).
2. `pp_char_sep_harmless.c` is now a `rejected` test that stays in `tests/annotations/` (not `negative/`), as the briefing says.
   The harness accepts it [R: `run_tests.read_header` returns kind `rejected`; `cross_file_problems()` returns 0 problems]. Option
   for the orchestrator: move it under `negative/` with a `twin:` (then its name no longer says "harmless"); I did not.
3. **Not constructible: a front-end-clean program in which a NON-lone `'ab` is re-split and the re-split token is parsed [R, base
   probe d_ab.c].** The joined text `'ab"x'` is a multicharacter literal, error #1422-D under cerastes. The pins therefore hand the
   pasted tokens to `#define VIA(...) EAT(__VA_ARGS__)` (the arguments are pre-expanded, then swallowed), so the ghost initializer
   is `int g = 0 VIA(CAT3(...))` = `int g = 0` and the base build gets to Silicon (all 10 `VIA` files, both modes [R, probe]).
   Cost: these pins show the shape is refused, not that a live target runs; the live wrong program is `pp_lone_quote_relex.cpp`
   (Audit G7's y03 verbatim).
4. `pp_formed_quote_relex.c` IS native-ok [R: gcc-16, clang-21, g++-16, clang++-21 all rc 0 under the harness flags]: the ghost
   macro is empty for them, so `CAT3` never expands and the invalid paste of `0x1'a'` is never made. The pins with an
   unterminated quote are NOT native-ok [R: all four compilers: "missing terminating ' / \" character", -Werror].
5. Reporting-site assumptions (rule text, Q-s4-1): the site is the parameter token `b` on the `#define` line; the quote guard
   reports at the line that ends in the literal. Both are as in the briefing; the edg-backend's report 2 confirms them.

## Files (all `rejected cerastes-preprocessor_state_change`, one `expect:` line per rejection)
Re-expected (owner-approved, each header says "Q-s4-1 (owner, 2026-12-14)"):
| file | pre-registered | note |
|---|---|---|
| tests/annotations/pp_char_sep_harmless.c | `rejected @ L7` (the `#define CAT3`), native-ok, c23+c++20 | was `verified`; the header stays 5 lines so L7 is unchanged; none at the uses (L8, L9) |
| negative/pp_char_sep_relex.c (c23) | L9 (`#define CAT3`), L10 (`#define F`), L11 (`#define G`) | header grew 1 line: the old L9, L10 became F, G at L10, L11; twin re-pointed |
| negative/pp_char_sep_relex.cpp (c++20) | same L9, L10, L11 | same |
| negative/pp_counter_paste_three.c (c23+c++20, native-ok) | L10 (`#define CAT3`), L15 (the marked `__COUNTER__` formation; was L14) | header grew 1 line |

New must-verify: `tests/annotations/pp_paste_ident_outer_harmless.c` (c23+c++20, native-ok): `pre ## b ## post` used empty (`MK()`)
and not (`OUTER(_x)` through a second macro), `pre ## p ## mid ## post` (chain, middle `p` with identifiers both sides),
`pre %:%: b %:%: tail` (digraph), a macro `'"'` used and a macro `"it's"` unused. **Verified by a real `build/cerastes verify` in
both modes on the base build [R: "verified (1 function...)" twice]** and compiles under the four native compilers [R].

New pins (all `// twin: tests/annotations/pp_paste_ident_outer_harmless.c`; "A" = the `## b ##` rule, "B" = the unterminated-
literal guard):
| file | modes | native-ok | pre-registered lines | one cause |
|---|---|---|---|---|
| negative/pp_lone_quote_relex.cpp | c++20 | no | L10 (A, `#define CAT3`), L18, L22 (B, the two `CAT3('` lines) | Audit G7's y03 verbatim, the wrong program that verifies on `main`; UNSURE: libc++ macros reachable through `<utility>` may add an A site |
| negative/pp_dquote_relex.c | c23, c++20 | no | L8 (A), L15 (B, `CAT3("`) | p2b |
| negative/pp_nonlone_quote_relex.c | c23, c++20 | no | L8 (A), L15 (B, `CAT3('ab`) | p2a |
| negative/pp_prefixed_quote_relex.c | c23, c++20 | no | L8 (A), L15 (B, `CAT3(u8'`) | p2d |
| negative/pp_formed_quote_relex.c | c23, c++20 | yes | L8 (A alone) | p3: no unterminated literal written |
| negative/pp_paste_middle_param_outer.c | c23, c++20 | yes | L8 (`a ## b ## post`, `a` a parameter) | A |
| negative/pp_paste_middle_literal_outer.c | c23, c++20 | yes | L8 (`pre ## b ## 1`, pp-number outer) | A |
| negative/pp_paste_middle_digraph.c | c23, c++20 | yes | L8 (`a %:%: b %:%: c`) | A, the `%:%:` spelling |
| negative/pp_paste_chain_params.c | c23, c++20 | yes | L9, L9 (`pre ## p ## q ## post`: `p` has parameter `q` beside it and `q` has `p`) | A; UNSURE [I]: one or two reports for the chain, my reading is one per middle with a parameter neighbour (2); a correction is Q160 |
| negative/pp_paste_middle_unused.c | c23, c++20 | yes | L8 (`CAT3` defined, never used) | A: own-file macro, not only reached ones |
| negative/pp_lone_quote_alone.c | c23, c++20 | no | L11 (`EAT('`), no `##` anywhere | B alone |
| negative/pp_dquote_alone.c | c23, c++20 | no | L11 | B alone, `"` |
| negative/pp_nonlone_quote_alone.c | c23, c++20 | no | L11 | B alone, `'ab` |
| negative/pp_prefixed_quote_alone.c | c23, c++20 | no | L11 | B alone, `u8'` |
| negative/pp_system_paste_middle.c | c23, c++20; platform: linux | yes | L9 (`typedef ElfW(Addr) addr_t;`, the use that reaches `_ElfW_1(e,w,t) e##w##t`) | A through glibc `<link.h>`; over-refusal pin, fail closed (said in Pins). UNSURE: the line may be the `#include <link.h>` (L8) or a second glibc macro may be reported |

Survivor closure (decision 0067): A has a pin for each exception clause that fails (left outer parameter, right outer pp-number,
digraph, chain, all-parameter, unused, system origin) and one that must pass (control); B has one pin per token kind without
paste (`'`, `"`, `'ab`, `u8'`) and one per kind with paste, so dropping either rule alone flips a test. Not pinned (not in my
files): a macro defined in a USER header (`tests/annotations/headers/` is not mine; a `headers/pp_paste_middle.h` plus a pin
would close "reported in the own file that defines the macro"); a raw string / L / u / U prefixed unterminated form beyond `u8'`.

## Checks run (no run_tests.py)
- `run_tests.read_header` on all 20 files: no header error [R]; `run_tests.cross_file_problems()` (the `--check-headers` twin rule): 0 [R].
- Native compile of each new file by gcc-16, clang-21, g++-16, clang++-21 with the harness flags (`scratch native.sh`) [R]; results
  decided each `native-ok` line above.
- Base build probes through the regeneration hook `--cerastes_verify_selftest=silicon_timeout` (scratch `probe.sh`): every new
  pin and the control reach Silicon on the base (they are accepted today, so each pin will flip on r7); `-E` of the VIA files
  shows the swallow.
- One `build/cerastes verify` on the control (2 runs, 1 at a time).

## Files changed (mine only)
tests/annotations/pp_char_sep_harmless.c, negative/pp_char_sep_relex.c, negative/pp_char_sep_relex.cpp,
negative/pp_counter_paste_three.c (edited); the 16 new files (control + 15 pins) listed above. Scratch: build/m4.5f3/s4/test-mutator-r7/ (gen.py,
spec.py regenerate the new files; probe.sh, native.sh; t/ and x/ probes). `git status` also shows modifications under
internal/decisions, src/vir that are not mine.

## Waiting on the orchestrator
The word that `build/m4.5f3/s4/frozen/r7/` is cut (Task 2: one run_tests.py of exactly these 20 files, -j 4).
