# test-mutator-d report 1 (S14 session 1): the KEEPS set on the frozen build cb (front end only)

Outcome: the whole set matches its headers in both modes; no header line was changed; no defect in the reader's accept/refuse decisions was found. Nothing was written into $W/tests.

## Run [R]
- Binaries: copy of $S/frozen/cb (built 2026-12-25T03:48:35Z, snapshot f1f912fe74) in $S/test-mutator-d/cb; `cerastes verify <f> --std=c23|c++20 --cerastes_verify_selftest=silicon_timeout` through memrun, 4 at a time; no Silicon.
- Script: test-mutator-d/keeps_check.py (exit 2, one error, tag and line of the header): 29 files x 2 = 58 OK, 0 BAD, pred_keeps_reject_not_built.c (by hand set, R1 text "Part F") included.
- Added three gap files to test-mutator/KEEPS (drafts; same header check, both modes OK; now 32 files, 64 OK): pred_keeps_reject_old_param_getter.c (R10, L56), pred_keeps_reject_requires_more.c (R7 "more than one instance", L62), pred_keeps_reject_forall.c (R9 cerastes_forall, L63). `run_tests.py --check-headers` on the set: 32 of 32.
- Extra probes (test-mutator-d/probes/, not tests): `cerastes_old_value` over a parameter cursor, in `then`, and `cerastes_whole` over another variable / an expression / twice / a mixed memory read are each refused by the text of their row. `n != NULL` and a `?:` over a getter are accepted by the reader (R1), which item 11 allows.

## To know (no decision needed unless wanted)
1. pred_keeps_reject_old_getter.c does not pin R10: over a local cursor, record 0070 item 9's invariant rule refuses first, and its text says "in a loop invariant" for an expression that stands in CERASTES_KEEPS [R]. Refused correctly; the wording is edg-backend's if wanted. I rewrote its `// Pins:` comment (not the expect line); R10 is now pinned by old_param_getter.
2. pred_keeps_reject_address_cursor.c (0070 item 10) and pred_keeps_reject_side_effect.c are refused by rules other than the clause reader, as keeps-forms.md says.
3. `do ... while (0)` with an instance in its invariant is refused at the invariant (call_in_annotation, 0070 item 10) before the clause is read [R]; no file for it (R3 is pinned by the do_while file).
4. pred_keeps_reject_not_built.c stays out of the commit, as briefed.

## Counsel calls
None.
