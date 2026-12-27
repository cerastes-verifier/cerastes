# il-analyst-V, report 4 (session 1): the `ru` twin of the getter-result case (auditor report 2, finding 1)
Added `fqk_lower_getter_result_at_a_quantified_parameter` to src/viper/selftest_cases109.inc (only file edited); it shares the builder `getter_at_result` with the `rc` case; expects "the root of a quantified read's ghost function".
Build (target cerastes-vir-selftest, under the lock, flags carry -Werror) exit 0; scripts/format.sh --check: 176 files conform.
Self-test: 5615 lowering, 1796 rejection, 0 problems, exit 0; its 11230 files identical to S/base/st (diff -rq).
Mutant (scratch copy of lower.cpp with the new return removed, relinked in S/il-analyst-v/mut; W's lower.cpp untouched): the self-test FAILS, exit 134,
"terminate called after throwing an instance of 'std::logic_error' what(): a quantifier has at least one trigger"; no summary line, no FAIL line, later cases do not run.
So it is loud but does not name the case (CERASTES_CASE_TRACE=1 shows this case last); the harness catches no exception around lower_program (selftest.cpp, not my file here).
check.sh assigns the self-test's output under `set -e` (read, not run), so it stops there. Owed: edg-backend moves check.sh's rejection floor to 1796.
Not run: the whole-tree build, any verifier or Silicon run, lint, regeneration (test-only change). No process of mine is left.
