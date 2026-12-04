# Audit A1 (M4.5e2 session 4): F1's src/ diff and its pin, snapshot refs/tmp/e2-s4-a1 (29af38f5)
(Saved by the orchestrator from the auditor's hand-back; probes and outputs in build/m4.5e2/s4/audit-A1/.)

Result: nothing blocking. The diff changes no behaviour but the message text, the message is true, and the pin is sound
in both modes. Two comments the diff adds are not true as written (issues 1 and 2, should fix, text only).

## Issues
1. Should fix (comment false). src/viper/selftest_cases43.inc:6300: "(the loop-invariant form of audit probes d03 and
   d13 is a test file, not a case here)". d13 (matrix row for the unnamed parameter in a loop invariant) is in no test
   file: tests/memory/ptr_spec_apply_quantified_callee_row.c:4 says "The loop-invariant position is NOT pinned here"
   (the lint's application-guard gap, S9's list). The accepted row-in-invariant path (`apply_inv`) has neither a
   self-test case nor a test (the cases were removed in session 3, C-f note N-d; this diff removes the helper branch).
   The gap is older than this diff; the comment should say "not pinned" and why.
2. Should fix (wording). src/vir/vir.h:1240 ("the cast form is the same node as the bare decay `b` or `&b[1]`") and
   src/vir/check.cpp:6479 ("the form is the bare decay"): a bare `b` as an application's argument is not that node (the
   encoder collapses it to AddrOf b / GlobalAddr, encode.cpp:8851-8900, and other rules reject it: probe p3b L17). What
   the rule cannot tell apart is `(const int *)b` from `&b[0]`, and `(const int *)&b[1]` from `&b[1]` (as
   internal/encoding.md:1389 and the pin's line 5 say). Same phrase in record 0065 L583-584.
3. Note. The cast form's workaround (`const int *q = b; mu(a, q, 3)`) is in no test; evidence is probes (C-f k10, p2).
   build/m4.5e2/s4/audit-A1/p2_var.c is a ready shape (a check and an invariant, each with a wrong twin, ~45 s/mode).
4. Note. The advice followed literally prints warning #550-D (`q` set but never used) when `q` is used only in the
   annotation; the existing workaround test writes `[[maybe_unused]] const int *q`.
5. Note. A matrix row under a cast (`(const int *)m[1]`) is accepted for the unnamed parameter; the message prints only
   on a rejection; no change needed.
6. Note. The auditor's probe p5 held run.lock ~60 s while another agent waited; stopped by pid.

## Check 1 (no behaviour change except the message): holds
Comment-stripped vir.h, vir.cpp, lower.cpp identical between e2-s4-wt0 and e2-s4-a1; check.cpp differs only in the one
err(...) string; selftest_cases43.inc: eight expectation substrings, mu_row's dead branch (its two callers passed
false), the 372 quoted case names identical; the new substring occurs in one message only; no inhale/assume/axiom
added; session worktree src/ identical to the snapshot's; build/cerastes newer than the last edit, prints the new text.

## Check 2 (message and comments true): holds except issues 1 and 2
Forms reaching the message (exit 2, both modes): unnamed (ii) `b + 1`, `1 + b`, `&b[k]`, `(const int *)s.a`,
`(const int *)&b[1]`, `(const int *)b` (p3b, p1); named (i) `a + 1`, `&a[1]`, `p + 1` (p4b); contract `mu(p, p + 1, n)`
(p7). Forms rejected earlier by other rules: `b + 2 - 1`, `q - 1`, bare `s.a`, `&m[1][0]`, `m[1] + 1`, bare `b` for the
unnamed parameter, `m[1]` and `(const int *)a` for the named parameter, a string literal. The advice works in both
modes, each wrong twin failing at its line only: pointer variable for the cast form in a check and an invariant (p2),
named parameter at an offset (p6), element form (p6), contract form (p7b). Comments checked true against
encode.cpp:17587-17600, 2867-2869, vir.cpp:2315-2320, 2395-2396; M8 listing internal/notes/m8.md:305.

## Check 3 (the pin): holds
Byte-identical in worktree and snapshot; both modes exit 2, exactly two errors, unsupported_expression at L24 (check)
and L33 (invariant), the new text, no warning; not vacuous (the pointer-variable variant verifies, p2); header and twin
correct.

## Not reproduced / not determined
Base verdict not re-run (base binary gone; C-f's stored outputs read: rc=1 with only the twin's L6 error, both modes).
VIR self-test not re-run (il-analyst's log read: 4079/726/0). run_tests.py on the pin not run (driver run on a copy).
p5 verdict not determined (stopped at 60 s). The advice for a global/static/member array not probed. Field equality of
the decay's node and &b[0]'s not read.
Probes: p1_pin, p2_var, p3_unnamed_forms, p3b_unnamed_forms, p4_named_forms, p4b_named_forms, p5_row_cast (stopped),
p6_advice_named, p7_contract, p7b_contract_ok, p8_literals (outputs S4/audit-A1/<probe>.c.<mode>.out). Exit codes of
the first runner for p1-p4 were wrong (script bug); p1 and p3b re-run with a fixed runner.
