# il-analyst-V, report 3 (session 1, fixes after Audit K)

check.cpp `apply`: a getter's `result` stays admitted only for a parameter that no quantified clause of the callee names (`result_arg`
and `quantified.count(k) == 0`); otherwise "argument N of the application of 'g' is the result, and is a trailing argument of a
quantified clause of the callee (record 0082 item 5: M8)". vir.h: the comment above BoundRead names encode.cpp. New
src/viper/selftest_cases109.inc (formatted), two lines in selftest.cpp: fqk_rej_getter_result_at_a_quantified_parameter,
fqk_rej_check_subtracted_element (BadIndex), fqk_guard_read_names_the_bound_variable_twice (`ru`, p[i][i], Unmatched: the lowering's
internal error). ALL THREE fail on the base build (linked with base-wt's libraries: il-analyst-v/base-st/selftest-base, st-base.log):
the first two because base check_program accepts them (0 diagnostics), the third because base lowering aborts with the uncaught
logic_error "a quantifier has at least one trigger".
Proof: build -Werror exit 0; format.sh --check 176 files conform (only the .inc was rewritten); self-test 5615 lowering, 1795
rejection, 0 problems, the 11230 files identical to base/st. No regeneration (check.cpp only adds a refusal of hand-built VIR).
Floor of scripts/check.sh for rejection cases: 1795, edg-backend-b's to move.
