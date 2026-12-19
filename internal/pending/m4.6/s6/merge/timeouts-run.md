# test-mutator-s6 report 6 (question 653: the three strcmp timeouts)

## Edits (done 2026-12-18, before the run) [R]
Each file already had a `// timeout:` line (line 6, value 900); replaced in place with `// timeout: 1800` (`sed` on that exact line): `tests/long/vlibc/negative/string_cxx_strcmp_wrong.cpp` (C++20 only) and `tests/long/vlibc/negative/string_strcmp_equal_wrong.c` (c23, c++20). Nothing else changed (`git diff --stat`: 2 files, 1 line each; no `expect:` line, no line number moved). `--check-headers` over the two files: **2 of 2 headers ok, 0 orphan golden files**.

## Run (result below when it ends)
`rt_m.py --long -j 3` (env copy pointed at `frozen/m`), both files, 3 verifier runs (one for the .cpp, two for the .c).

## Result [R]
`rt_m.py --long -j 3` on `frozen/m`, nothing else running: 01:19:14Z to 01:26:53Z, **458.6 s wall (7 m 39 s)**: **3 passed, 0 failed** (`string_cxx_strcmp_wrong.cpp [c++20]`, `string_strcmp_equal_wrong.c [c23]` and `[c++20]`). On this quiet machine with three runs, each is within the old 900 s as well; the 1800 s is the margin for the loaded box. Individual per-run times were not recorded (the three ran in parallel, the slowest at most 458 s). No process of mine is left.
