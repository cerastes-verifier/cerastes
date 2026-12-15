# test-mutator (a fresh instance, "test-mutator-r7"), M4.5f3 session 4: the pins of round 7 of the preprocessor channel

Read first: `build/m4.5f3/s4/briefings/common.md` (rules for every agent; they bind you). Then: record 0074 item 18,
"The preprocessor channel" (`internal/decisions/0074-ghost-sequences-and-ghost-code.md`, lines 386 to 446); Audit G7's
finding 1 (`internal/pending/m4.5f3/s3/audits/auditor-report-10.md`, its "Pins" bullet); the edg-backend's briefing
for this round, `build/m4.5f3/s4/briefings/edg-backend-r7.md`, Task 2 (the rule being built; read it, do not act on
it); `tests/README.md` (the header grammar, `rejected ... @ L<n>`, `native-ok`, `mode:`, `platform:`); the existing
pins `tests/annotations/negative/pp_*.c*` and the must-verify `tests/annotations/pp_*.c*` (their header style: a `Pins:`
line, a `Pre-registered from ...` line).

**Your files:** `tests/annotations/pp_*` and `tests/annotations/negative/pp_*` (new files, and the four files below).
**Machine share:** 4 (one `run_tests.py` runner, `-j 4`, when the orchestrator says the build is frozen). Report
`build/m4.5f3/s4/test-mutator-r7-report-<k>.md`; state `build/m4.5f3/s4/test-mutator-r7-state.md`; scratch
`build/m4.5f3/s4/test-mutator-r7/`.

## The rule (owner's decision Q-s4-1, 2026-12-14)

A function-like macro whose replacement list holds `## p ##` (a parameter `p` between two pastes), in one of the
program's own files or reachable from them, is refused (`cerastes-preprocessor_state_change`), **unless both outer
operands are identifiers written in the replacement list** (`pre ## b ## post`). Reported at the `## p ##` site (the
parameter token) in the own file that defines the macro; for a macro defined in a system header, at the earliest
own-file place that makes it reachable. Also refused: an unterminated character or string literal token (`'`, `'ab`,
`u8'`, `"`) in an own file or a reachable macro. Why: in `a ## b ## c` with `b` empty the front end does not check the
paste onto `c` and lexes the joined text again, so an unterminated literal on the left re-splits an ordinary string
into live tokens (Audit G7: a wrong C++20 program verifies on today's `main`). The probes, with what each does under
the stock front end today: `build/m4.5f3/s4/probes/r7/` (p0 the route; p1, p1b no paste: no re-split; p2a `'ab`, p2b a
lone `"`, p2d `u8'`: re-split; p3 a quote formed by an earlier unchecked paste, then pasted: re-split).

## Task 1 (now, no runs): draft

1. **The four re-expected files** (the owner approved each change; write in each header why: "Q-s4-1 (owner,
   2026-12-14): ..."):
   - `tests/annotations/pp_char_sep_harmless.c`: from `verified` to `rejected cerastes-preprocessor_state_change @ L<the
     #define CAT3 line>` (its `CAT3(L, , 'a')` is the shape now refused); keep `native-ok` and `mode:`; rewrite its
     `Pins:` line (it is now the over-refusal pin of the harmless form, fail closed). Its twin pointers stay true.
   - `tests/annotations/negative/pp_char_sep_relex.c`, `.cpp` and `pp_counter_paste_three.c`: they will likely gain one
     rejection at their `#define CAT3` line beside their present lines. Pre-register your expectation now; the exact
     lines are confirmed by the first run on the frozen build (the edg-backend's report 2 lists them too); a correction
     is written in the header with its reason.
2. **New must-verify control** `tests/annotations/pp_paste_ident_outer_harmless.c` (`mode: c23, c++20`, `native-ok`): a
   macro with identifier outer operands and an empty middle (`#define MK(b) pre ## b ## post`, used both empty and
   not), and the same idiom reached through a second macro; verifies.
3. **New pins** in `tests/annotations/negative/` (each `rejected cerastes-preprocessor_state_change @ L<n>`, one line
   per expected rejection, pre-registered from the rule above before any run; `native-ok` only where gcc and clang
   accept the program under the harness's native flags, else leave it out and say why):
   - `pp_lone_quote_relex.cpp` (`mode: c++20`): Audit G7's `y03_lone_quote_verify.cpp` (in
     `internal/pending/m4.5f3/s3/probes.tar.gz`, member `audit-g7/`) as a test: the wrong program that verifies today;
     its expected lines are the `## b ##` site and each unterminated `'`;
   - `pp_dquote_relex.c` (a lone `"` left operand, p2b's form), `pp_nonlone_quote_relex.c` (`'ab`, p2a),
     `pp_prefixed_quote_relex.c` (`u8'`, p2d), each in `mode: c23, c++20` where it compiles in both, inside a
     `CERASTES_GHOST` or `CERASTES_CHECK` initializer as the existing pins do;
   - `pp_formed_quote_relex.c` (p3's form: no unterminated literal written; refused at the `## b ##` site alone);
   - `pp_paste_middle_param_outer.c` (`a ## b ## post` with `a` a parameter and `post` an identifier: refused) and
     `pp_paste_middle_literal_outer.c` (`pre ## b ## 1`: a pp-number outer: refused);
   - `pp_system_paste_middle.c` (`platform: linux`, glibc): `#include <link.h>` and a use of `ElfW(Addr)`, which reaches
     glibc's `_ElfW_1(e,w,t) e##w##t` (all-parameter middle): refused at the `ElfW` use (fail closed; an over-refusal
     pin: say so in `Pins:`). Check the include path exists on the stock Ubuntu 26.04 layout (session 3's full check
     failed once on a path only this workstation had).
4. Every new file: `// Pins:` with record 0074 item 18 and Q-s4-1, `// Pre-registered from ...` written before any run.
   Write report 1 with the file list and each pre-registered expectation; then wait for the orchestrator's word that the
   build `build/m4.5f3/s4/frozen/r7/` is cut.

## Task 2 (when told): the run

One `run_tests.py` run of exactly your new and changed files, `-j 4`, on the frozen build (`build/` holds it: check
the sha256 against `build/m4.5f3/s4/frozen/r7/`'s), timed. Correct a NEW test's `expect:` line only under question 160
(the reason in its header, each listed in your report); the four re-expected files take the lines the run gives only
if they match the rule above (a line elsewhere is a finding: report it, do not write it). Report 2: per file, the
outcome and the time. Stop every process you started.
