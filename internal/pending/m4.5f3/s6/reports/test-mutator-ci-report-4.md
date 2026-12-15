# test-mutator-ci report 4 (2026-12-15)
Outcome: DONE. 7 new must-fail tests + 7 new must-verify twins; one `run_tests.py -j 2` on the 14 files: 88 passed, 0 failed (4 canaries; native-ok clang 28, GCC 28); `--check-headers`: 9319 of 9319 headers ok, 0 orphan golden files. No expect line corrected after the run.
Binary [R]: build/cerastes (9eef369f...) and build/cerastes-fe (4ca674f2...) equal frozen/q1x (sha256sum checked before the run). Before the run I probed each must-fail file once with `build/cerastes verify --std=c23` (-P 2): each gave exactly one error, at the line pinned (scratch build/m4.5f3/s6/test-mutator-ci/pr/).
Tests (negative/ = tests/annotations/negative/lemma_seq_row_line_<x>.c; twin = tests/annotations/lemma_seq_row_line_<x>_ok.c; all `mode: c23, c++20`, native-ok):
| x | rule pinned | expect |
| take (a) | `CERASTES_CHECK(len(take(s, 5)) <= 5)` in a lemma body, `1 <= len(s)` | out-of-bounds @ L14 (the check) |
| callarg (b) | `need_any(cerastes_seq_drop(s, 3));` in a lemma body (plain call: a lemma body has no CERASTES_GHOST), requires `1 <= len(s)`, need_any requires 1==1 | out-of-bounds @ L19 (the call) |
| clausefallback (c) | `CERASTES_REQUIRES(1 == 1 && cerastes_seq_at(cerastes_seq_empty(int), 0) <= 3)` on its own line | out-of-bounds @ L12 (the clause's line, probed: not the lemma's first line L11) |
| bodylimit (d) | body check over `at(cerastes_seq_empty(int), 0)`: no anchor, no clause; header says it pins a listed limit of record 0074 item 16 | out-of-bounds @ L11 (the lemma's first line) |
| bodylen (e) | pin_body.c shape: `size_t k = cerastes_seq_len(s);` in a lemma body, requires 1==1; twin requires `len(s) <= 1000` | conversion @ L14 (the local) |
| macrooperand (f) | `#define AT_S0 cerastes_seq_at(s, 0)` above the lemma, used in a body check | out-of-bounds @ L13 (the lemma's first line, not the #define at L11) |
| ordmulti (g) | ordinary function, 3-line `CERASTES_CHECK(cerastes_seq_at(\n s,\n 0) <= INT_MAX)` | out-of-bounds @ L14 (the check's first line) |
Twins: take/callarg/bodylen/macrooperand: the same program with the length requirement (5 / 3 / <=1000 / 1<=len); clausefallback, bodylimit, ordmulti: the same operation over `cerastes_seq_of(int, 3)`; all verified first run.
Deviation from the briefing text: (b) uses a plain lemma call, not `CERASTES_GHOST(other(...))` (a lemma body takes plain calls; GHOST is for ordinary functions). Processes: none left; nothing committed.
