# test-mutator report 13 (instance #3): step 0, the twins for the A2r re-read's fixes (2026-12-10)

Outcome: six new must-reject twins written by hand under `tests/annotations/negative/`, NOT run (no build frozen yet; no
runner or verifier started). `python3 scripts/run_tests.py --check-headers`: 8773 of 8773 headers ok [R]. No expect
line of an existing test touched. The mutation (-14) and the harness self-test (-15) wait for the go and `frozen/a4`.

Files (all `rejected`, pre-registered from the audit's measured output; the header says the first run after the fix may
correct a tag or count by hand, question 160). Marker `// <- here` on each expected line [R, grep -n]:
1. `seq_redeclared_before_code.c` (probe r01; mode c23 only: in C++ the earlier declarations clash with the header's
   linkage, #337, measured in out/r01...c++20.a2.out): 2 x `spec_call_in_code @ L18` (`cerastes_seq_len_`, `cerastes_seq_new_`). Twin seq_empty.c.
2. `seq_redeclared_after_code.c` (r02; c23, c++20): 2 x `spec_call_in_code @ L15`. C already printed exactly these two
   on a2 [R, out/r02...c23.a2.out]; C++ accepted it (the bug). Twin seq_empty.c.
3. `seq_redeclared_after_all_four.c` (r08; c23, c++20): 2 x @ L19 (`_at_`, `_new_`) + 2 x @ L20 (`_new_`, `_op_`); C
   printed exactly these 4 on a2 [R]; C++ accepted. Twin seq_at.c.
4. `seq_defined_after_code.c` (r07; c23, c++20): 2 x `spec_call_in_code @ L15` (the user DEFINES `_new_` and `_len_` after the include). Both modes accepted on a2. Twin seq_empty.c.
5. `seq_noexcept_lookalike.c` (q07; c++20): `rejected cerastes-pure_function @ L11` (the function with the `nq` parameter, the tag seq_lookalike_const.c has; the plan allowed `sequence`: a guess, to confirm).
6. `seq_noexcept_lookalike_built.c` (q13; c++20): `pure_function @ L11`; a further error at the caller's `CERASTES_CHECK` (L19), if printed, is a hand correction after the run.

[I] Uncertain before the run: (a) whether the user definitions of r07 or the redeclarations draw an error of their own at the
declaration lines; (b) the noexcept tag; (c) q13's extra error. r06 (only `_len_` redeclared, C++: only `_new_` was reported) has no twin: r02 covers the same rule.
Twin note: no positive named seq_len.c exists; the noexcept twins point to seq_len_compare.c.
Processes started: none. Next: the run on `frozen/a4` when named (report 13 continues as the run's report? the brief names it -13 for the run: this file is step 0 only; the run's report will be -14, mutation -15, harness -16, unless told otherwise).
