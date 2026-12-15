# test-mutator-m report 1 (M4.5f3 s4, Part M tests) -- 2026-12-14

Outcome: all four assigned items written; nothing of run_tests.py / test_run_tests.py / the driver run (not started, per instruction). No build.
Silicon (java, one at a time, direct, not run_tests.py) was run on the two .vpr pins and on probes; all stopped. No process of mine left.

## Files
1. scripts/run_tests.py: `_VIPER_ERRORS` gains (r"Accessing predicate instance might fail\.", "predicateinstance.no.access", "termination") after the `Loop might not terminate.` row (as the orchestrator's message said); `_VIPER_REASONS` unchanged. [R: git diff]
2. scripts/test_run_tests.py: `CLASSIFY_ERROR_SAMPLES` gains "predicateinstance.no.access": "Accessing predicate instance might fail." The cover test (`test_error_samples_cover_every_row_of_the_table`) fails without it; the driver-vs-harness comparison reads this sample too (needs edg-backend's driver row; its report says the same id/category). [R]
3. tests/annotations/negative/decreases_tree_swapped.c (new; P3_both_swapped.c with a 6-line header, so P3's lines): `error termination @ L35` (the swapped call) and `error termination @ L29` (the CERASTES_DECREASES line, the new row); modes c23 and c++20; twin tests/memory/own_tree_rec_both_trees.c (it differs by the one swap). Pre-registered before any run. NOT RUN (needs the Part M build; the unmapped error gives exit 3 until it lands). [R lines 29, 35 by sed]
4. tests/viper-smoke/termination_instance_method.vpr (new, hand-made): `error termination:insufficient.permission @ L18` (the method's `decreases list(x)`).
5. tests/viper-smoke/termination_instance_loop.vpr (new, hand-made): `error termination:insufficient.permission @ L21` (the loop's `decreases list(y)`; the invariant is `true`, so Silicon has no permission to list(y) when it copies the measure at the body's start).
Silicon output on both files (direct run, flags as the harness: -Xss128m, --numberOfErrorsToReport 0, --exhaleMode=2): exactly one error each, "Accessing predicate instance might fail. There might be insufficient permission to access list(x.next)" at 18.13--18.20 and "... list(y)" at 21.15--21.22. [R]. `rt.read_header` accepts all three files; `rt.classify` of the loop's message gives ('termination','insufficient.permission','a.vpr',21). [R]

## Pre-registration and one deviation (disclosed)
Pre-registered (build/m4.5f3/s4/test-mutator-m-state.md, before the pins existed): method pin = two errors (instance at decreases, tuple.false at the call, P3's swapped-arguments shape over a list); loop pin = one error at the decreases line. The loop pin came out as registered. The method pin did NOT: a hand-made list with swapped arguments (variants a-h in build/m4.5f3/s4/test-mutator-m/v/) gives only the ordinary termination error. Bisecting the real P3.vpr (asserts, __wf methods, dispose body removable) showed the instance error comes only with the SECOND call after the first (q3 = first call only: termination only; q5 = second call only: verifies). A hand-made shape that gives the error with the same id/reason/line kind: a second recursive call whose measure instance (list(x.next)) the first call consumed (variant a2, one error). So the method pin is a2 with ONE expectation (instance error at the decreases line); the file's header says so. This is a pin of the row's id/message/reason/position kind, not of the P3 mechanism; decreases_tree_swapped.c is the C program through the driver. The pin's expect line was written before its first run of the final text; the earlier design was revised after probes, reason in the file header (question 160).

## What each pins (survivors of a viper_mutate-style check)
- The `_VIPER_ERRORS` row: dropped -> the two .vpr pins' error is `unknown` category -> the harness reports them; the sample test fails; changing its category from termination fails the pins' `termination` expectation.
- `_VIPER_REASONS` insufficient.permission: both pins need it (reason text "There might be insufficient permission to access list(y)").
- Method row of the driver map (second row on a decreases line): decreases_tree_swapped.c @ L29. Loop row: only the .vpr pin (no C program reaches it, owner Q-s1-1); the map's loop row has no C must-fail test by design (record 0074 item 20).
- Note for lint-owner/il-analyst: the lint's KIND_IDS second id on a loop's decreases line has no C witness; the .vpr pin pins Silicon only, it does not run through the lint's map check.

## Findings / questions for the orchestrator
- The loop `.vpr` pin does not "check the map" (a hand-made .vpr has no map); if the owner meant a map check, il-analyst's self-test case per form (loop) is where it lives. [I]
- Not run: test_run_tests.py, run_tests.py (--check-headers too), the C test. When allowed: run the three new tests + `test_run_tests.py -k Classify`.
- Another agent's Silicon java (pid 570661, program.vpr, 16 verifiers) was running while I probed; not mine.
