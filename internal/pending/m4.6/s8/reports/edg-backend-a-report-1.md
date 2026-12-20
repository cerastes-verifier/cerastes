# edg-backend-a report 1 (M4.6 session 8, Commit A driver change)

**Outcome: done. Linux build proven unchanged; the macOS effect is unverifiable here (CI's macOS runner after a push).**

## Change [R] (only file touched: src/driver/verify_main.cpp)
```
@@ build_edg_command, edg = {
         "-D__CERASTES__=1", // before the user's options (0008)
+#if defined(__APPLE__)
+        // Decision 0075 item 14 (macOS): Apple's <_types.h> defines _FORTIFY_SOURCE as 2 when nothing has, and <_string.h> then (C only)
+        // includes <secure/_string.h>, which turns a call of memcpy, memset, strcpy and kin into __builtin___memcpy_chk and kin, a
+        // builtin with no contract.  Linux, and Windows/WSL, get nothing.
+        "-D_FORTIFY_SOURCE=0",
+#endif
         std::string("--clang_version=") + CERASTES_TOOL_CLANG_VERSION,
```
The word sits after `-D__CERASTES__=1` and before the user's options (user options are appended later in the same function).
`grep -n FORTIFY` of the diff: only these lines (plus the comment). `grep FORTIFY` of `--cerastes_print_edg_command c23|c++20` output on Linux: 0 lines each. `strings frozen/a/cerastes | grep -c FORTIFY` = 0.

## Step 2: src/driver/main.cpp:47 (cerastes-fe path), NOT edited [R]/[I]
- [R] main.cpp's `main` is the `cerastes-fe` binary: it adds only `-D__CERASTES__=1` and `--diag_error=1665` to the caller's options. Its users: scripts/cerastes-fe.sh (which adds the scraped system includes and include/, NOT the vlibc shim directories), run_tests.py's walker / IL / `frontend-refused` modes (FE_COMMAND = scripts/cerastes-fe.sh), walker_oracle.py, check_edg_options.sh and similar evidence scripts.
- [R] That path runs `--cerastes_walk` (back_end.cpp:44-48 prints the IL listing) or `--il_display`; no verification, no VIR, no `call_without_contract`. [I] So on macOS a C test reaching <string.h> there would see the `__builtin___memcpy_chk` calls in the IL listing but nothing refuses them; the fortification does not affect soundness there, and no verification verdict comes from it. [I] An IL/walker golden on macOS for a C program that calls memcpy would show the builtin (differs from Linux) only if such a test exists; I did not search the tests for one (not run).
- Conclusion: main.cpp needs no word for soundness. But the record's sentence "the one function that builds the EDG command" is true only of the verification commands (`cerastes verify`, regeneration hook, command probe); the cerastes-fe path is a second, evidence-only EDG command. Suggest the orchestrator reword the record to "the one function that builds the EDG command for verification (the `cerastes-fe` evidence binary, which runs no verification, is not changed)". Alternatively amend the record and give main.cpp the same `#if` (one line); I did not.

## Build and freeze [R]
`flock build/m4.6/build.lock cmake --build build/cmake -j 6` exit 0. Frozen to `$S/frozen/a/` with SHA256SUMS and README:
```
c223b1aabe316237e8212f9997f502bcd3b35908288165a093a98a5de7f6f521  cerastes
169712399a6898ec9c19a7dec632496685dd8652578ac557666aa3e0e5304d8d  cerastes-fe
53f17dce308abb5a130eb140ba76812a23701e9e0dbfb8d152f5b8c9d5567ce9  cerastes-vir-selftest
```

## Proofs on Linux [R]
(a) `scripts/format.sh --check`: "137 files conform".
(b) `python3 scripts/object_identity.py --before 07708f61 -j 6 --tokens none --expected-tus 34 --expected-files 33` (log `$S/edg-backend-a/object_identity.log`):
 - **Deviation found:** without the two (suppressed) flags the tool refuses ("PROOF INVALID: build/cmake/compile_commands.json has 34 cerastes TU entries over 33 files, expected 33 over 32 (EXPECTED_TU_ENTRIES/EXPECTED_TU_FILES)"). The count is stale at HEAD (src/driver/edg_args.cpp is compiled twice, once per binary; one TU entry/file more than the constants say). I did not edit the script (not mine); I passed the counts the database has. The orchestrator may want scripts/object_identity.py's constants 33/32 -> 34/33 (the tool's own message demands it).
 - Result: `summary: 34 TUs: 34 identical, 0 identical modulo..., 0 identical by objdump only, 0 DIFFER, 0 failed to compile` (obj, IR and all-decls IR the same for every TU, including verify_main.cpp).
 - The token pass reports exactly the expected difference: `TOKENS DIFFER src/driver/verify_main.cpp ... after: '# if defined ('` (150 files, 149 identical, 1 differs: the inserted preprocessor block, inactive on Linux). It makes the tool exit nonzero; it is the intended edit, not a regression.
 - Side effect: the tool wrote exports under build/s7/before-07708f61-07708f61 and build/s7/after-worktree (scratch inside build/, untracked/ignored).
(c) Probe equality: `--cerastes_print_edg_command c23` and `c++20` of frozen/a vs frozen/base differ in two lines only, `--sys_include=<root>/include`, which is the base worktree's path (build/m4.6/s8/base-wt/include) against the real one; everything else byte-identical (diff in `$S/edg-backend-a/`: a-*.txt, base-*.txt).

## Not run
No macOS run (impossible here); no run_tests.py, no verifier run (none needed: change preprocessed away on Linux). Not verified: that `-D_FORTIFY_SOURCE=0` on the real macOS command removes `<secure/_string.h>`'s macros, and that `check_vlibc_headers.sh` on macOS accepts the extra probe line (it reads `--cerastes_print_edg_command` output; [I] it should tolerate an extra `-D`, I did not read the script on this point).

## Processes
None left running by me (build and object_identity finished; the z3/java processes seen in `ps` belong to the `selftest-tip` run_tests.py of another agent).
