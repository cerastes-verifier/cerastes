# edg-backend-C4, report 1 (S = build/m5b-keep-written/b1): done; proof clean on frozen/dev21
Change: `#__VA_ARGS__` / `__VA_ARGS__` handed on count like a parameter (GNU `args...` refused; no `__VA_OPT__`, no `##` beside `__VA_ARGS__` in any link); beside the chain only invocations whose whole subtree is <cerastes.h> macros (no `#`, not empty). Diff: edg-backend-C4/encode-c4.diff; functions: function-text.cpp.
Comparison (compare4.py, results_*.tsv.gz): C 20,444 texts read by all, 15,606 accepted; C++ 20,044 / 15,346; 0 accepted and wrong. No cerastes.h macro or accepted variadic form differs; differences (other than macros the two readings treat differently) all have a program macro (EMPTY) inside: refused. Old comparison 241 / 249 accepted (was 219 / 227), 0 wrong.
Still refused though equal: `XS(CERASTES_H)` (empty), `BOTH(x, __VA_ARGS__)` chains, GNU `args...`, `__VA_OPT__` links.
Self-test class + header class 9/9; `--selftest` 1391 passed; format clean. q1-q3, w1, file-bound: refused; S/orch/str v1-v4: accepted.
14,261 probe programs, dev20 against dev21: only 81 go refused to accepted; their lengths equal gcc's (and clang's but for 2 literal-suffix texts clang rejects, question 2029's shape, `#` operand unexpanded).
Proof (proof-dev21): VIR self-test 0 problems; regeneration 17,923, 0 missing; record 6,742 runs; compare.txt, rejections.txt and texts identical to C3's on dev20 (so to Commit 1's as C3 showed).
drafts/commit2.diff rewritten against 3ee6c2b8fa (applies; = S/dev); commit2-generic.diff unchanged. W/src/backend/encode.cpp equals S/dev's now (not copied by me).
Not run: run_tests.py, run_selftests.py, check.sh, lint, docs, Silicon beyond the self-test. Counsel 0 of 1. Nothing of mine is running.
