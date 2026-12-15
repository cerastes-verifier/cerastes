# test-mutator-l3 state (M4.5f3 s4, fix round L2; written 2026-12-14 ~15:45 UTC)
DONE (items 1-3, drafting): report test-mutator-l3-report-1.md.
- Item 1: new class `LemmaAnchorTests` appended to scripts/test_run_tests.py (before `if __name__`), 7 tests, all pass (python3 -m unittest scripts.test_run_tests.LemmaAnchorTests, with `. build/env.sh`; run against the include/cerastes.h of 10:35 EST, the anchor form).
- Items 2+3: 20 files drafted (18 tests + 2 headers) in build/m4.5f3/s4/test-mutator-l3/drafts/tests/...; generator gen_l3.py (python3 gen_l3.py regenerates after `rm -r drafts`); probe4.py (sequential probe: `python3 build/m4.5f3/s4/test-mutator-l3/probe4.py build/cerastes <files>`); mv_l3.sh moves them into tests/ (refuses to overwrite). NOTHING is in tests/ yet.
- Probed on build/cerastes (mtime 10:38 EST): all 18 agree with their expect lines (outputs in test-mutator-l3/runs/).
NEXT (item 4, on the orchestrator's word that l2 is frozen): sh build/m4.5f3/s4/test-mutator-l3/mv_l3.sh; re-probe note 9 (x ?: 2, compound literal in a lemma-call argument: audit-l/p/d/d07.c, d013.c, g/g09.c) on l2; correct pins if the edg-backend removed repeated errors (reason in header, question 160); ask the orchestrator before the one run_tests.py run (-j 5) over every Part L file + the new pins; then python3 scripts/test_run_tests.py (whole), python3 scripts/run_tests.py --check-headers; report 2.
Files I changed: scripts/test_run_tests.py (appended class only); build/m4.5f3/s4/test-mutator-l3/*. Processes: none running.

## 2026-12-14 addendum
Orchestrator replied: frozen/l2 = build/cerastes 10:38; note 9 re-probed (all three still verify); unit classes (13 tests) green on the final header (sha256 6e1ef3512aed...). WAITING for the orchestrator's word to run mv_l3.sh (its proofs over tests/ are running; do not move yet). Then the rest of item 4 as above.

## Item 4 DONE (2026-12-14 ~16:30 UTC): drafts moved into tests/, run 865/6 -> 4 corrections -> 22/0, test_run_tests.py 1339 OK, --check-headers 9168 ok. Report test-mutator-l3-report-2.md. Nothing running. Waiting for further orders.

## Round 3 DONE (2026-12-14 ~17:00 UTC): no-Werror must-fail compiles + 8 raw-spelling files; report test-mutator-l3-report-3.md. Nothing running.

## Round 4 DONE (~17:20 UTC): 6 cell-argument files in tests/memory, 40 passed; report test-mutator-l3-report-4.md.
