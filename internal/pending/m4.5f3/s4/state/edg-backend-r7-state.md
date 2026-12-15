# edg-backend-r7 state (2026-12-14)
Task 1 DONE (report 1). Task 2 (round 7) IN PROGRESS: next step = read pp_scan.cpp/annotation_checks.cpp preprocessor check, build the rule.
Files changed so far: none in src/. Scratch/tools: build/m4.5f3/s4/edg-backend-r7/tools/{attack.py (env ATTACK_FE, ATTACK_D), fuzz/fuzz_names.py (env FUZZ_FE, FUZZ_D), fe_diff7.py (capture|compare), cmpwalk.py}.
Base: build/m4.5f3/s4/frozen/base (cerastes 016a26263579, cerastes-fe 086df47fa0f7, cerastes-vir-selftest 39e12425c9b4; + cerastes-fe.sh wrapper); outputs in build/m4.5f3/s4/base/.
Processes: none.

## 2026-12-14 ~13:50 UTC: Task 2 code DONE, formatted, built; frozen/r7 cut
frozen/r7 = build/m4.5f3/s4/frozen/r7 (SHA256 file beside; includes commit eced8001's two-line GCC15 fix). Files changed: src/backend/{pp_scan.h,pp_scan.cpp,annotation_checks.cpp}, internal/encoding.md (round-7 bullet + stale claims). Tools: edg-backend-r7/tools (attack.py with 50 r7 cases, fuzz/fuzz_names.py families lq_counter lq_libcxx fq_counter ex_counter ex_libcxx, fe_diff7.py, scan_hazards).
Task 3 in progress: outputs into build/m4.5f3/s4/r7/; the test-mutator's 20 files appeared during the baseline: base-r7files/ (rejections, rej-out, 2 regen) re-run over them with frozen/base. Next: base re-capture of fe_sweep/walk into base-r7files, then r7 proofs, report 2.
Processes: none.

## 2026-12-14 ~14:50 UTC: Task 3 DONE, report 2 written. Nothing running. Hand back done.
