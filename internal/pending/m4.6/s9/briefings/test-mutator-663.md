# test-mutator-663 (M4.6 session 9): the tests of question 663's rule (a pointer comparison in a trusted contract)

Read first: `$S/briefings/common.md` (S = `$W/build/m4.6/s9`). Role `test-mutator-663`: report
`$S/test-mutator-663-report-<k>.md`, state `$S/test-mutator-663-state.md`, scratch `$S/test-mutator-663/`. **Machine
share: 4 verifier runs** (probes through `$S/frozen/base/cerastes` now; the new rule's binary is `$S/frozen/p/` when
its README appears). Wait for `$S/frozen/base/README` before any probe.

**Your files:** new tests under `$W/tests/memory/` and `$W/tests/memory/negative/`, and the rewrite of exactly two
existing tests (below). Nothing in `src/`, `scripts/`, `doc/`.

**The rule** is decision 0037 item 12 as amended this session (`$W/internal/decisions/0037-pointer-parameters-and-contracts.md`,
item 12, "Amended in M4.6 session 9"). Design and probes: `$W/internal/pending/m4.6/s8/662/design-P.md` (§3 escapes,
§6 the tests it proposes), probes `$W/internal/pending/m4.6/s8/662/probes/`. The refusal is `error
#cerastes-unsupported_expression` at the comparison's line (exit 2), in both modes; its text names decision 0037 item 12.
Name the files `trusted_ptr_cmp_*.c` (accepted, `expect: verified`), `negative/trusted_ptr_cmp_*.c` (must-fail twins)
and `negative/reject_trusted_ptr_cmp_*.c` (refusals); `// mode: c23, c++20` unless a form is C-only.

**1. Pre-register, then write** (each header's `Pre-registered ...` line before its first run, as the suite does):
- **Refused** (design-P §6's list): `pc.c` (`r == (a == b)`); `pc_polar.c`; `pc_polar2.c` (the second clause);
  `e6_toplevel.c`; `e1_and2.c` (and the same `&&` across two `ensures` clauses: two designations of `r`); `e2_valout.c`;
  `e3_readsload.c`; `r != (a == b)`; a `?:` condition `((a == b) ? r == 1 : r == 0)`; one operand stated only; `live`
  only; `owns_block`; a guarded atom; `r == (*pp == *qq)`; `r == eqp(a, b)` with a `pure` `eqp` comparing pointers (and
  transitively through a second `pure` function); `old(a == b)`; `!(!(a == b))`; `r == (a == b ? p : q)`. **The mirror**
  (`requires`): `requires(a != b)` (`req_ne.c`), `requires(n == 0 || a != b)`, `requires(!(a == b))`, a VALUE in a
  `requires`.
- **The advisor's escapes** (each is probed on `frozen/base` first and reported with its outcome; whatever it does,
  it becomes a pin of what the new binary does; any that VERIFIES a wrong claim on `frozen/p` is a STOP, report at once):
  equality without `==`/`!=` in a bodiless `ensures` (`a <= b && b <= a`; `a - b == 0`; an integer cast of each
  pointer compared; `(uintptr_t)` if it parses); a predicate instance whose body compares two pointers, in a bodiless
  contract; a bodiless `pure` function or lemma with such an `ensures` (does the encoder accept one at all?); a STATED
  claim on a non-bare operand (`reads_range(a, 2)` beside `a + 2 == b`: must be refused); Audit M0's note 1 (the
  equality from which `ARGV_LIVE` of another block follows in `main(argc, argv)`, `internal/notes/m8.md` line 719 and
  record 0075 item 17's amendment premise (ii)): a pin.
- **Accepted**, each a must-verify with a must-fail twin that makes the claim wrong at a marked line: weak
  (`e5_weak.c` and `e5_weak_twin.c`); `(P && r == a) || (Q && r == b)` with a caller that tells them apart; the stated
  forms (a `cerastes_string(a) && cerastes_string(b)` pair; range atoms with literal counts; `reads` pairs; `&g` beside a
  `reads` operand; an atom after the comparison in clause order); a member of the result (`r.q == &g` style, as
  `restrict_body_callee_pointer.c` has); a null comparison `r == (p == NULL)`; a declaration with a body elsewhere in
  the unit (not trusted); the mirror's strong (`requires(a == b)`) and stated forms. Existing tests already cover
  `r == a`, `r == (c ? a : b)`, `*pp == old(*pp)` (design-P §4.2): name them in your report, write no new file for them.
- **The two rewrites** (the owner's answer (a) to question 663; pre-approved, these two files only):
  `tests/memory/old_loop_entry_given_plain.c` (`expect: verified`) and `tests/memory/negative/old_loop_entry_given_equal.c`
  (`expect: error permission @ L27`). Replace the trusted `eq` (a VALUE occurrence between two inputs) by a
  designation that gives the loop the same premise (`q == a + n && owns(*q)`), e.g. `int *get(int *a, int n)
  ensures(r, r != NULL && cerastes_owns(*r) && r == a + n)` (design-P §4.1 suggests an out-parameter: use whichever the
  encoder accepts). **The verdict and the cause must stay**: the plain file verifies; the negative fails `permission`
  at the invariant for the same reason ("reads the entry value of `a[k]`, which no range of the function's `requires`
  owns"); its `expect:` line may change **only in its line number**, to the invariant's new line. Say in each header
  why it was rewritten (question 663). Keep the old `eq` form as a new pin `negative/reject_trusted_ptr_cmp_loop_eq.c`.
  If no designation reproduces the verdict and cause, STOP and report (do not rewrite them).
- Write the pins as they behave on `frozen/p` where that differs from your pre-registration only after reporting it:
  a pre-registered refusal that verifies is a STOP.

**2. Run** (on `frozen/p`, when it is there; ask the orchestrator before starting `run_tests.py`; one runner in the
session): every new and rewritten file through `python3 $S/tools/wrap_run_tests.py $S/frozen/p <files>` at `-j 4`,
timed. Then `viper_mutate.py` on the new must-fail tests in a background lane with its own `--vpr-dir` under your
scratch (share 2 while nothing else of yours runs). Report: every file, its pre-registration, its outcome; every
expectation corrected after its first run (question 160) with the reason in its header.
