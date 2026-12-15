# edg-backend-l3 report 2: frozen/l1 cut, step-3 proofs

2026-12-14 (cut 14:32 UTC). Nothing committed; no process of mine running. Nobody builds until the orchestrator says. [R] = output produced this session.

## Frozen build
`build/m4.5f3/s4/frozen/l1/` (cerastes, cerastes-fe, cerastes-vir-selftest, cerastes-fe.sh from base) with `SHA256` beside: cerastes 00796955..., cerastes-fe 4ca967f2..., cerastes-vir-selftest ef63adbe... [R]. Cut right after the last rebuild (the Diag::ghost comment in diagnostics.def, corrected as asked); build/cerastes and build/cerastes-fe still have the frozen hashes [R].

## Proofs (into build/m4.5f3/s4/l1/, against base/ and r7/), all with `--bin-dir build/m4.5f3/s4/frozen/l1`
- `scripts/rejections.py ... --base base/rejections.txt -j 4`: 3659 runs (5753 lines), record `l1/rejections.txt`, log `l1/rejections.log`. Against the BASE it differs in the 29 files of round 7 plus the 2 retired pins; against **r7's record** (`diff r7/rejections.txt l1/rejections.txt`, `l1/rejections-vs-r7.diff`) the ONLY changed rows are `ghost_e_lemma.c` and `ghost_e_lemma_call.c` (c23 and c++20: `cerastes-ghost @ L10` / `L11, L15` become `<verified> 0`). The tool's MISMATCH list is those two tests' headers (and the two already known); no other test changed [R].
- `rejtexts.py l1/rej-out frozen/l1 -j 4`: 3688 runs; against `r7/rej-out` (first line, the command, excluded) exactly 4 files differ: `ghost_e_lemma.c` and `ghost_e_lemma_call.c`, each in c23 and c++20 (`l1/rejtexts-vs-r7.txt`). **No changed message on any other test.**
- `cmpwalk.py compare frozen/l1 base/walk`: 7338 files, 6 differ: the 4 of round 7 (`pp_char_sep_relex.c/.cpp`, `pp_counter_paste_three.c`, `pp_char_sep_harmless.c`, the same as r7's list) and the two retired pins; for those two only the diagnostic changes (the walk listing is the same; base: "lemma functions ... are built with M4.5f3 Part L; until then ghost code is refused", now: "ghost code is read only by `cerastes verify` ... this run does not verify"; checked with a direct diff of the two walks). 16 files "added since the base" are round 7's new tests (not compared). No existing listing changes [R]. (`l1/walk-compare.txt`.)
- `python3 scripts/run_tests.py --check-headers`: 9008 of 9008 headers ok, 0 orphan golden files, 1 skipped [R].
- Format: `$CERASTES_CLANG_FORMAT --dry-run -Werror` on encode.cpp, annotation_checks.cpp, annotation_checks.h: clean [R].
- GCC 15 (`g++-15 -o /dev/null`, the gcc15/cmds.txt flags) on annotation_checks.cpp, encode.cpp, diagnostics.cpp, back_end.cpp: all rc 0, no output [R] (clang++-21 clean too, earlier).

## Not run
The test-suite itself, the regeneration of the .vpr corpus and the VIR self-test (not in step 3). `tests/` as it stands contains none of the lemma drafts.

State: `build/m4.5f3/s4/edg-backend-l3-state.md`.
