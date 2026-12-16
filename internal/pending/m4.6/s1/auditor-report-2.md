# Auditor report 2 (M4.6 session 1): scoped re-read of the fix for should-fix 1 (refs/tmp/m4.6-s1-r 05e65cf8 -> refs/tmp/m4.6-s1-r2 da9bf706)

Saved by the orchestrator from the soundness-auditor's hand-back (the same instance as report 1), 2026-12-16 ~00:21 UTC.

PASS (0 blocking, 0 should-fix; 2 notes). Inside the 15-minute box; advisor not called; nothing written.

Decisions: (1) no code token changed: R vs R2 lexed, code identical (40707 lines, 3285 strings, 3761 comments each
side); exactly 3 string literals (814, 1229, 16947) and 2 comments (1215, 1216) differ; base vs R2: 18 strings and 8
comments; no collision with an existing string. (2) the new texts are true homes (plan item 11, s15.md); probe on
frozen/r2 (`const_arrays2.c`, c23, exit 2, 9 rejections): `const struct pt [2]` (global, local), `int *const [1]`,
`const char [4]`, `const int [3]` (global), `static const int [2]` print the two-home text; a `static const int`
scalar prints the 16947 text; a `const` array of structures' declaration and use no longer name different homes.
(3) nothing else changed under src/, tests/, doc/, include/, scripts/ (only encode.cpp, 5 lines); the working tree's
src/, tests/, doc/ equal R2; encode-R2.diff equals the ref diff.

Notes: 1. the row parameter (`array_rows_reject_const.c` L12/L17/L22, ruling 352: S15) reads the two-home text:
fail closed, tag and line unchanged; safe because the pin stays on F3's keep list and Part C's audit must check the
row parameter is not lifted with the local arrays when the gate is split. 2. a `const` array of integers with no
initializer also reads "M4.6" (item 11 says "with an initializer"): a label only; Part C's split can word it.

Reproduced: rejections.txt base vs commit-r2 identical (6048 lines); rejection texts re-derived (3937 files each,
exit 2): base->R2 29 files/49 lines, each the base line with the 18 substitutions; R->R2 9 files/13 lines
(array_rows_reject_const.c 3 per mode, array_reject_const_array.c 1 per mode, global_array_reject_qualifiers.c 1
c23, the 4 `static const` lines in static_local_const.c and reject_struct_static_const_local.c), matching report 6;
vpr/map 10738 + 10738 identical (only MANIFEST, .regen.lock differ); selftest identical; frozen R2 binaries hold all
17 distinct new texts and none of the old; `scripts/format.sh --check` exit 0 ("126 files conform").
Not reproduced: rejections.py, rejtexts.py, regen_vpr.py, the VIR self-test were not re-run (outputs compared on disk).
Scratch: /tmp/claude-1000/s/527576843222/scratchpad/ encode.r2.cpp, r2check.py, probe/const_arrays2.c.
