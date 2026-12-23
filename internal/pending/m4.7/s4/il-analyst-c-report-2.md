# il-analyst-c report 2: Audit C's N1
Done [R]: `operand_accepted` now accepts a K argument only at a parameter of exactly its type; an argument beyond the parameters that is or leads to a K is its own error. Case `fnptr_rej_argument_beyond_parameters` (selftest_cases80.inc).
Proof [R]: `$W` built; self-test 4944 / 1511, 0 problems; `st-n1` against `st-c13` 0 differences (a rejection writes no file); formatted. Not run: a mutation of the new rule, `check.sh`.
Same `check.cpp` edit in `$S/sidestr` and `$S/side722` (not built there). `str.patch` still applies to `$W` except `selftest.cpp` (waits for `selftest_cases81.inc`, as before).
