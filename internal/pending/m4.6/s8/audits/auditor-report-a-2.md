# auditor-a2 report 1 (M4.6 session 8: re-read of Commit A's fixes after Audit A1), saved by the orchestrator

(From the auditor's hand-back, 02:39Z-02:48Z; probes in /tmp/claude-1000/s/725945654988/scratchpad/a2/: rows.c,
nonvac.c and their .out files.)

**Verdict: PASS WITH SHOULD-FIX. Blocking: none.** B1 fixed and its proof reproduced (stand-in probe: new script exit 0,
"11 compilations as non-system files, no diagnostics"; HEAD script exit 1, "11 of 11 compilations had diagnostics", each
cerastes-fe's refusal of -D_FORTIFY_SOURCE). Nothing else in the macOS words is refused (verify_main.cpp adds only that
word; mac-static.log:601 shows the header check passing with the other words before Commit A). Linux unchanged (no
FORTIFY word in the probe; test_run_tests.py:20933-20947 pins its absence off macOS). The ten pins are sound (each
over-size call stays inside the whole object and leaves the subobject; positives not vacuous: nonvac.c gives exactly
five check errors). Record sentences true except the items below (glibc uses the same object-size modes:
bits/string_fortified.h:30,93; sys/cdefs.h:157-167).

Issues:
1. Should fix: the record says pins keep all six probed shapes; they keep four (no pin for an offset into a heap block,
   nor for a row of a three-dimensional array); the glob omits tests/vlibc/negative/.
2. Should fix: verifying.adoc states the _FORTIFY_SOURCE residual for macOS only; on Linux gcc -O2 predefines
   _FORTIFY_SOURCE 3 and cerastes passes none, so `#if _FORTIFY_SOURCE > 0` differs there too.
3. Note: the record's S2 sentence ("0 under cerastes on macOS and 2 in the default native build") is loose: before any
   header the native build leaves it undefined, so `#ifdef _FORTIFY_SOURCE` differs with no header at all.
4. Note: Audit A1's S4 (macOS pins for the routes that turn fortification back on) still open; the record says
   "by reading: not run".
5. Note (fail closed, older than Commit A): with `char (*m)[4]` under `cerastes_owns_range(m, n) && n >= 2`, the fitting
   `strcpy(m[0], "abc")` ends in "internal check: Silicon's own check of the precondition of `strcpy` (cerastes bug: ...
   insufficient permission to access lvloc(block_of(t__3)).lv"; the over-size calls fail `permission` at their lines;
   `memset(m[1], 0, 4)` with a true read-back verifies. [I] the known limit "a parameter's place lent to a callee beside
   a literal" (question 657's fix covers formal and entry places only). Not determined: a run with a non-literal source.
6. Note: on macOS the header check reads fortified headers while verify mode reads unfortified ones (said in the script
   comment and the record); vlibc's headers and sources have no _FORTIFY_SOURCE conditional.
Not reproduced: anything on macOS; Apple's headers (not saved in the session directory); the harness run of the ten
files and --check-headers (read from the implementer's log); string_reject_fortified.c not re-run.
