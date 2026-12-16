# test-mutator-b report 1 (M4.6 session 2, Part B): the pre-registered list; no test file written, no run made

Outcome: the list is written at `build/m4.6/s2/test-mutator-b/part-b-tests.md`: **28 positives (P01 to P28), 59 twins (N01 to N59),
28 pins (R01 to R28) = 115 files** in `tests/memory/` (+ 19 `tests/viper-smoke/memory/s61_a_*.vpr`, group V, counted apart). That is
25 over "about 90"; a cut order to 98 (96 if (iv)'s tie is not built) is in the file. I made no cut on my own. [R: counted by script,
115 distinct names, none existing yet under `tests/`.] No process started, no verifier or test run made, nothing under `src/`,
`include/` or `tests/` touched.

The four to run first (the briefing's order): P01 `str_strlen_index.c`, P02 `str_call_array.c`, P03 `str_call_offset.c`, P04
`str_upcase.c` (P05 `str_upcase_caller.c` right after: S61 splits `upcase` and its caller). Each of the 28 has at least one twin
(checked by hand against the table); each of the 6 Audit B attacks has named files (the section "How the Audit B attacks are covered").

Not read: `part-b-vir.md` and `part-b-encoder.md` did not exist (`ls build/m4.6/s2/` at 03:3x UTC), so every category or tag marked
[I] in the list is inferred from record 0075 and S61 (a)'s twins, not read from an interface file.

## What I need from you (each with my default if unanswered)
1. **Q1:** the category of a failed row of item 6 (ii) (`0 <= i && i <= sl_p`, N09, N10, N35). Default `out-of-bounds` at the call.
2. **Q2:** the string atom written in a loop invariant or `check` on the parameter: I pin it refused (R15, tag `string`, home M8) as a
   deviation from item 3's text, which lists only `requires` and `ensures`.
3. **Q3:** no pins for a `const`-array, read-only-block or counted-heap-block argument (unreachable: the declaration or the
   allocation is already refused by an existing pin); only the string literal (R21, R22, home Part C).
4. **Q4:** the C++ spellings (P28/N59: `cerastes::string`, `cerastes::owns_string`, `cerastes::strlen` assumed).
5. **Q5:** whether (iv)'s walking pointer tied by 0065 item 13 (P11, N26) is built in Part B; if not both become a pin.
6. **Q6:** N33 (an alias written in the argument list of a string call) expects `unsequenced`; a verified outcome would be a soundness
   finding.

## Notes on the design
- Items of the audit that I could only cover with `==` claims: the ghost "is the first zero" is shown by positives that state the
  exact length (P12, P13: a later zero known, a zero before the offset, two strings in one array, a write between a pointer's
  formation and the call) and twins that claim the stale or joined length (N27 to N32).
- Dependencies: Part A's `char buf[4] = "abc"` (item 2); `str_fz_schar` and `str_fz_uchar` both print in P23.
- Two shapes need Silicon time I cannot predict: P04's `cerastes_forall` with `cerastes_old` and a `cerastes_strlen` count (S61 used
  hand-emitted rows; the C shape of the two invariants may need a first-run correction, question 160) and P18/N41 (the `strcpy`
  shape, S61's 5.9 s, Part V's consumer).
- Session budget: this report is about 15 minutes of work and ~110k tokens of context; no state-file handover is needed yet.

State file: `build/m4.6/s2/test-mutator-b-state.md`. Processes: none.
