# edg-backend #2 (a fresh instance), M4.5f3 session 2: one reader narrowing, then Part B's joint proof

Read first: `build/m4.5f3/s2/briefings/common.md` (rules; **your share: 1 verifier run**); your predecessor's briefing
`build/m4.5f3/s2/briefings/edg-backend-b.md`, its state `build/m4.5f3/s2/edg-backend-state.md` (take it over; its
cautions hold: never run `scripts/format.sh`, format your files with `. build/env.sh; "$CERASTES_CLANG_FORMAT" -i
<files>`; frozen binaries read the live `include/cerastes.h`) and its reports `build/m4.5f3/s2/edg-backend-report-1.md`
(the baseline) and `-report-2.md` (Part B's reader); record 0074 item 3 as narrowed today
(`internal/decisions/0074-ghost-sequences-and-ghost-code.md`). Your reports continue the numbering:
`edg-backend-report-3.md`. Files: `src/backend`, `src/driver`, `include/cerastes.h`, the build, `internal/encoding.md`.
The il-analyst (#2) is fixing item 10's leak rows in `src/vir` beside you; builds through flock.

1. **The narrowing (now).** Your report 2 built `==`/`!=` in a value clause over the nested getter application,
   `cerastes_seq_empty(T)`, `cerastes_seq_of(T, constants)` and `cerastes_seq_concat`; the VIR checker accepts only a
   getter application on the link against another or against `SeqEmpty` (`src/vir/check.cpp:1754` refuses the rest
   as `unsupported_expression`, a backstop). Record item 3 now says exactly that, and `_of`, `_concat`, `?:` and every
   other sequence operation in a clause are refused by the READER with tag `sequence` (home M8), at the line your other
   S-B4 refusals use. Positive identification: accept exactly a getter application on the link and `_empty`. The pin
   `tests/memory/negative/pred_seq_reject_clause_unequal_of.c` (the test-mutator's; it expects
   `rejected cerastes-unsupported_expression @ L30` today) will be re-expected by the test-mutator to your tag and line:
   tell me both. Update `internal/encoding.md`'s Part B section.
2. **The joint proof (when I name the frozen build `b2`)**, as your predecessor's briefing says: `regen_vpr.py` +
   `vprdiff.py` against `build/m4.5f3/s2/base/vpr` (only F3's five programs differ, in both modes; the rest identical
   or new); `rejections.py --base build/m4.5f3/s2/base/rejections.txt` (no base line removed or changed but F3's
   retired pin; the new pins add lines: list them); `rejtexts.py` against `base/rej-out` (bodies identical but the
   retired pin); the VIR self-test against `base/selftest` (old outputs identical); `run_tests.py --check-headers`;
   the format check of your files. Outputs under `build/m4.5f3/s2/b2/`. Report 3 with the commands and outputs.
