# il-analyst-4 report 1: table T-P for Part Q (read-only forms), 2026-12-29 05:56 to 06:06 UTC
Survey: S/t-q.md.  Probes, outputs, .vpr: S/il-analyst-4/q/.  Side tree: S/q-wt (own build; holds prototype B in lower.cpp).  W not edited.
(One `--keep-vpr` run without a path wrote b2_main_call.vpr(.map) into W's root; moved to S/il-analyst-4/q/b2.vpr at once.)

## Answer first: a non-entry function that holds a `const` array and keeps a share CANNOT return
Today: `permission: f does not give back the share of the read-only array K it holds` (a_ret.c).  The holder's `ensures` promises the group at write / 2, and no
language form gives a kept share back (read predicates on `const` refused).  F1/F2 are correct programs only in `main` or in a function that never returns.
The pinned test tests/memory/negative/range_const_array_after_keep_pin.c (non-entry) would NOT verify after any fix: its error moves from `permission @ L31`
to the return (`permission @ L33`, measured with prototype A).  "Session 2 flips both" cannot mean "verified" for this file.

## F1 (call): not worth it alone, small
Fails today only in `main` with TWO keeps of a non-first element (one keep verifies).  Prototype A (+10 lines, `may_be_read_only`: an argument that IS a `const` integer
array is not read-only for the least): b2 verifies (3.6 s); a false check after it is `check` (r_false); 5 of 4 elements is `permission` (r_len); two tables with four keeps
5.6 s (3.7 s without keeps), its wrong twin `check` in 22 s.  Not run: lint, tests, smoke probe.  Removed from S/q-wt again.

## F2 (loop): the real defect is exit 3 "cerastes bug", and it is wider than the plan says
Any memory-touching loop in a holder after any keep of any read-only share, the array untouched or not, scalars and literals too, wrong programs included (S/t-q.md).
- Proper fix (verify it in `main`): the group rows of the loop at a snapshot of the least, per leaf and field, plus liveness; the lint pins those rows byte for byte.
  Not prototyped; guess 150+ lines with the lint.  Value: a `main` that loses part of a `const` share for ever.  Recommend: NOT build, pin.
- Prototype B (diagnostic only, S/il-analyst-4/diag-prototype.diff, +25 lines): where the function has a keeping call, assert the group's rows as marked rows before the loop
  and at the end of its body (what calls and returns do).  Exit 3 becomes `permission` at the loop line (c, c2, g2, n, j2, o_body_keep, a_const_loop); wrong programs still
  report (p_bad, u_false, t_false `check`); without a keep verified, and a kept mutable cell verifies (u_ok.c, 4.0 s against 3.6 s).  Without a keeping call: the .vpr is
  unchanged by construction (the gate); c_main_loop_nokeep .vpr and .map byte-identical to p4's.  The 3 group-carrying loop tests among the 321 keeper files of the baseline keep
  their verdicts and lines.
  Cost: the lint refuses the new position (RO3a, scripts/lint_viper.py ~32100 to 32170: "rows a holder asserts of the read-only blocks"; 7 problems in 3 probe files), so a
  lint rule plus its self-test cases; the liveness row must be added as held_group_call_rows has it (the prototype asserts value and flag rows only, for globals).
  The driver cannot do it instead (it refuses `invariant...[insufficient.permission]`, report.cpp 48; src/driver is out of bounds).
  Tests: a_const_loop.c -> `permission` at the loop; g2_loop_other.c shape; a literal twin; the no-keep twin verified.
  Gaps of B: keeps through a loop's own shape not tried (do-while, early return); run_tests.py not run.

## Recommendation
1. Close Part Q's least-statement work: pin F1 and F2 (and the const pin's text "session 2 flips both" corrected; m8.md).
2. Build B (or file it as its own row): a "cerastes bug" on ordinary wrong programs is worth about 25 lines + one lint rule.  It changes a diagnostic's category only,
   but that is the orchestrator's word (record 0075 item 9 / 0081 item 6).
Counsel calls: none.  Provers: one at a time.
