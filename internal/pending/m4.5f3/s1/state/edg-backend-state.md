# edg-backend state (M4.5f3 session 1)

Updated by edg-backend #3 (report 6). Step 1 (N11, header to the end) DONE; see edg-backend-report-6.md. Standing by for the joint proof of Part A and Audit A's fixes.

## Done
- Earlier: build, baseline, reports 1 to 3 (P91, Commit R proof); report 4 (typeof experiment, tree restored).
- Part A2 built (report 5): header, name lists, type recognition, operations, where-it-stands rules, item 6's len_exact, typeof excusal (incl. pure bodies), diagnostics.def `sequence`, docs (il-inventory.md, encoding.md). Builds clean; sweeps of the test-mutator's seq tests pass the reader in both modes.

## Next
- (#3) Step 1 done: A2's header additions are at the end of cerastes.h; lines 148/150 texts restored. SequenceHeaderPedanticTests not yet run (ask orchestrator).
- The A2 proof when the orchestrator gives the go (vprdiff vs base/vpr, rejections.py --base, VIR self-test, --check-headers, format.sh --check on my files), on a frozen binary.
- After A3 lands: run the positives end to end; fix reader findings.

## Cautions
- Never run `scripts/format.sh` (it rewrites the il-analyst's files): `. build/env.sh; "$CERASTES_CLANG_FORMAT" -i <my files>`.
- Frozen base and frozen/r read the LIVE include/cerastes.h (it now holds the sequence block).
- The front end refuses CERASTES_GHOST / CERASTES_LEMMA (any CERASTES_*) defined outside the real include/cerastes.h.

## Files changed
include/cerastes.h; src/backend/{il_query,annotation_checks,encode}.cpp, diagnostics.def; src/driver/edg_args.cpp; internal/il-inventory.md, internal/encoding.md.

## Processes
None running.

## (#3) Update
- Report 6 (N11 + len_exact for _at/_take/_drop + seq_reject_local check) and report 7 (joint proof on frozen/a: all pass; see report) done. Outputs in build/m4.5f3/s1/a/.
- Next: Audit A's fixes in src/backend when the orchestrator sends them. No processes of mine running.
- Files changed (this stretch): include/cerastes.h (ghost/sequence block moved to the end), src/backend/encode.cpp (mark_exact_length of _at index and _take/_drop count).
- (#3) report 8: SF1+SF2 fixed (annotation_checks.cpp is_sequence_header_routine; encode.cpp seq_shape qualifiers), proof on frozen/a2 passes. Waiting.
- (#3) report 9: A2r items 2 and 3 done (is_sequence_header_routine by name; seq_shape routine-type properties), proof on frozen/a4 passes.
- (#3) report 10: full check started on the box 22:04:13 UTC, container m4.5f3-s1-check (Init=true). Results in ~/cerastes-e1e2/base/build/s1f3-check.{log,exit}. Cleanup pending the orchestrator.
