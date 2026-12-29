# check, second commit (clang4, container cxxlib-s2; last run). No unexpected FAIL anywhere.
## c2a de3e722e40, tree /work/c2 (parent ea5ea37979)
- bootstrap, --selftest (1842), format, --check-headers (15863 of 15863): rc 0
- default, -j 32, tests/{annotations,scalar,vlibc,il,edg-smoke,memory} + doc examples: 43513 passed, 3 failed, 12 skipped; native-ok clang 8581, GCC 8573; 5536 s, ended 23:07:07Z
- the 3 FAILs (red by design; each "verified" instead of cerastes-line_directive_in_verify): tests/vlibc/negative/header_name_build_line_{both,build_only,in_header}.cpp
- --stdlib=libc++, same paths: 257 passed, 0 failed, 115 skipped; 208 s
## c2b 837a66bfa8, tree /work/c2f
- bootstrap, --selftest (1889), format (185 files), --check-headers (15872 of 15872), shim_fingerprint --all (6365 runs, 0 not allowed, 0 stale), stdlib_macros (903 runs, 0 not listed, 0 stale): rc 0
- run_selftests.py --jobs 12, whole: OK, 17 suites, 6701 tests, 696 units, 9 skipped, 1 expected failure; 1685 s, 22:39-23:07Z
- prover run started at -j 16 and stopped on the coordinator's word (load 200), then replaced by the c2c run below; no FAIL in the partial log
## c2c 7feef02813, tree /work/c2t (c2b build; c2c's tests copied in; src/scripts/include/CMake identical to c2c, tests and doc equal c2c)
- the 74 .c/.cpp files of tests/** and doc examples that differ from ea5ea37979, -j 32
- default: 122 passed, 0 failed, 0 skipped; native-ok clang 19, GCC 19; 53 s
- --stdlib=libc++: 48 passed, 0 failed, 8 skipped (tied to --stdlib=libstdc++); 46 s
- the four header_name_build_line_* negatives: no FAIL now
## Not run on c2c
- whole test areas (c2a covers, as directed), self-tests/selftest/format/check-headers (ran on c2b)
## State
- logs: S/check-c2/logs, S/check-c2f/logs (c2b), S/check-c2f/logs-c2c
- left for the close: /work/c1, c2, c2f, c2t (7.5 to 8.5 GB each), scripts and bundles in /work and ~/cerastes-cxxlib-s2; no process of mine running; the transient zombies seen belong to another agent's live run (/work/h-new)
