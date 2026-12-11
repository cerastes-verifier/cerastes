# test-mutator state (M4.5f3 s3), Fri Dec 11 01:38:20 PM UTC 2026
Started. Reading record 0074. Next: Task 1 pins (tests/annotations/negative/ghost_e_*.c).

## Update Fri Dec 11 01:39:48 PM UTC 2026
Task 1 done: 6 pins tests/annotations/negative/ghost_e_{local_macro,local_raw,assign,lemma,lemma_call,global}.c (check-headers: only 'unknown cerastes diagnostic cerastes-ghost' until the edg-backend registers the tag; native compile with gcc-16/clang-21 -Werror: macro forms ok, raw forms (local_raw, global) fail as expected -> no native-ok on those). Not run. Next: Task 2 drafts under build/m4.5f3/s3/test-mutator/g/.

## Update Fri Dec 11 01:44:41 PM UTC 2026
Pins ghost_e_assign.c and ghost_e_lemma_call.c re-expected BEFORE any run to two lines each: edg-backend's annotation_checks.cpp refuse_ghost_code (work in progress, read in the tree) reports EVERY spec-only routine, variable and marked statement, not only the first (the briefing said first only). check-headers 6/6 ok (tag ghost now in diagnostics.def).
Task 2: writing generator build/m4.5f3/s3/test-mutator/g/gen_g.py (one-shot; output to build/m4.5f3/s3/test-mutator/g/tests/...). Questions: raw-attribute verified positive cannot be native-ok (policy) -> draft w/o header.

## Update Fri Dec 11 01:49:26 PM UTC 2026
Report 1 written (build/m4.5f3/s3/test-mutator-report-1.md): Task 1 done (6 pins in tests/), Task 2 drafted (74 files under g/tests/, mv_g.sh copies them; GHOST_RAW=1 for tests/ghost_raw). Waiting for: frozen build + run permission; answers on tests/ghost_raw, the -Wpedantic probe edit (test_run_tests.py), the drop list. No process running.
Update: ghost_e_macro_define.c added; test-mutator-e-done.txt written (7 files).

## Update Fri Dec 11 02:10:06 PM UTC 2026
Report 3 written. Drafts moved into tests/ (74), 4 retired (rm), SF1/SF2 pins added (6 files + 1 header). check-headers 8948 ok. Open: confirmatory run of RealDriverTests/RealFrontEndGoldenTests on a stable build; first Part G run on a frozen build (ask before). No process running.
