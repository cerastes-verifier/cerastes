# test-mutator-g report 5 (M4.5f3 s3, Part G): the run on g3 (finished), the g3 corrections, pins for Audit G3's pasted-name route

**Outcome.** The one `run_tests.py -j 5` pass on g3 over 113 files FINISHED: **596 passed, 0 failed**, native-ok runs clang 189, GCC 189 [R: build/m4.5f3/s3/test-mutator-g/run4.out, run4.time; list files3.txt]. No verify test failed and no must-fail test verified. The full `python3 scripts/test_run_tests.py` on g3 was KILLED by me when you announced g4: **not run to the end** (no result; the earlier partial results are in reports 1 and 3). No process of mine is running; nothing committed. `--check-headers`: 8979 of 8979 ok. The run of everything, including the full self-test, is owed on g4.

## Corrections made before the g3 run (question 160, reasons in each header's `Pre-registered` line)
- `pp_cmdline_counter.c`: expects four lines now, L13, L14 (`#ifndef CTR`, `#define CTR 0`), L20, L21 (the uses); the build refuses the name of a tainted macro wherever the program writes it. The line numbers moved with the two added header lines.
- `pp_cmdline_pragma.c`: six lines, L15, L16 (`PUSH`), L18, L19 (`POP`), L26, L29 (the uses).
- `pp_system_regex_paste.c` (c23): one error, `@ L14`, the use in real code (the second use; the same place the probe d03 got), not one per use. Header one line shorter.
All passed on g3. The lines are the build's own report [R: edg-backend-p-report-2.md]; the verdicts and the tag are unchanged.

## New pins for Audit G3 finding 1 (a macro NAME formed by pasting), pre-registered, NOT RUN (g4 does not exist)
`rejected cerastes-preprocessor_state_change` at the first own-file line that contributes to the formed name (the first use of the pasting macro), one expect line each; the edg-backend confirms on g4:
- `tests/annotations/negative/pp_paste_name_cdefs.c` (p01; both modes; native-ok; twin pp_pragma_in_comment_string.c): `CAT(__glibc_macro_, warning1)(push_macro("N"))` in two ghost initializers around a real `#define N 2`, `<sys/cdefs.h>`: `@ L14`.
- `pp_paste_name_cmdline.c` (p02; c23 only; `// verify-options: -DXYZW=__COUNTER__`; twin pp_counter_in_comment_string.c): `CAT(XY, ZW)` in a ghost and in code: `@ L14`. **No native-ok:** the native compile gets no `-D`, and defaulting `XYZW` with `#ifndef` would write the name (a different refusal, as pp_cmdline_counter.c shows), so the test would not pin the pasted route alone.
- `pp_paste_name_regex.c` (p03; `// mode: c23; platform: linux`; native-ok): `CAT(__REPB_, PREFIX)(COUNTER__)` (glibc regex.h, `__##name`) in a ghost and in code: `@ L14`.
All three compile clean natively with gcc-16, clang-21 (and g++-16, clang++-21 for p01). The probe `w02_paste_name_walk.c` (walk mode exits 0) has no test: a `cerastes-fe.sh` golden test could pin the walk-mode refusal if the fix adds it; say so.
Generator: test-mutator-g/gen6.py. Files for the g4 run: files3.txt plus these three.
