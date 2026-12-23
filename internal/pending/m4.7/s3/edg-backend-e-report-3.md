# edg-backend-e report 3 (M4.7 s3): Commit 3b's final object 5aead166: PASS, no difference beyond the additions [R]

Lane at 5aead166, pin 0fb5ec0f, 24 jobs, 16:49Z to 16:59Z. Logs `$S/c3b/box-final/`.
(The orchestrator log names a documents-only recut b939e061 with the same src and tests; not run separately.)
`edg_tree.py check` after `git -C third_party/edg fetch origin cerastes` (f60b5cabed..c7c4769bca), exit 0:
`EDG tree: fork third_party/edg @ 0fb5ec0f (gitlink, clean)`, no warning; `describe --verify-build` exit 0.
- `vprdiff.py`: 13376 identical, 0 differences; bytes: 0 gone, only `MANIFEST` differs, new 22 `.vpr` + 22 `.map`, all tagless tests.
- `rejections.py --base`: 4927 runs, 7069 lines; 19 runs added, one `cerastes-unsupported_declaration` line each, all from the
  `static_local_ext_reject_tagless_*` files; nothing removed or changed. `rejtexts.py`: 19 new files, 0 gone, 0 differ.
- The 23 new files (`run_tests.py -j 12`): 67 passed, 0 failed, 0 skipped, native-ok clang 11, GCC 11; 41 verify runs
  (22 Silicon), slowest 10.6 s.
- Self-test: 4867 lowering cases (as at 63c1c6ef, not 4868), 1493 rejection cases (one more), 0 problems.
- `lint_viper.py`: self-test output 4867 files clean; new tests' Viper 22 files clean.
Self-test cases through Silicon: not run (not asked).
