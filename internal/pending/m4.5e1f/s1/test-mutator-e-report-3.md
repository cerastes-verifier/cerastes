# test-mutator-e, M4.5e1f s1: report 3, the final binary (2026-12-27, 04:59Z to 05:03Z)

S = build/m4.5e1f/s1, M = S/test-mutator-e, R = M/r3. Binary S/frozen/p3 (sha 1d32ef43...), base S/frozen/d2. W's harness and test files (M/side3.py:
cp-wt's env.sh, kept Viper under R with --vpr-dir; W/build/vpr not written). At most 3 verifier runs at a time, through memrun.

- List: M/files-final.txt, written from W: 20 files.
- p3: all 20 in both modes at their `expect:` lines (R/run-p3-five.log 10 runs + run-p3-rest.log 30 runs; native-ok clang 12, GCC 12). two_ranges_pin stays refused.
- d2 on the five new or edited files: pointer.c and its vacuity twin report `permission` at the copy; gone, pin, local_gone at their lines (R/run-d2-five.log).
- Section 5 (R/times-table.txt): pointer, vacuity, gone, pin, local_gone, both modes: 10 of 10 inside (max p3 8.0 s, base 5.4 s). Longest of the other 30 runs 12.5 s.
- By emission (R/emit-p2, R/emit-p3, both modes): emitted Viper changed from p2 to p3 in pointer.c, pointer_vacuity, pointer_gone (0 -> 2 statements each); the other 17 are identical. The pin holds no statement.
- Smoke probes (R/smoke): pointer.c, pointer_vacuity, pointer_gone, pointer_local_gone (new file): 10 of 10 reported. local and local_vacuity are p2's bytes (8 of 8 then).
