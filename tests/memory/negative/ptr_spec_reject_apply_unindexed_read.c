// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L41
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_quantified_callee_second_pointer.c
// Pins: 0065 item 10 (audit round C-c, finding X1, probes A/b/b5a.c, b5b.c and b5d.c; BLOCKING on the audited build, which ended in exit 3 where the frozen build before this session refused cleanly): a callee whose quantified `requires` holds a read the bound variable does not index (`ge_first`: `a[i] >= a[0]`) applied at an OFFSET (`minfirst(p + 1, n - 1)`) is refused, in a contract, in a `check` and in a loop invariant. Since question 543 (record 0065 item 10, "Amended before the code (session 3, 2026-12-04; question 543)") this is one case of the general rule, not a rule of its own: ANY `pure` application at an offset of a callee whose contract holds a `cerastes_forall` is rejected at the application's C line, whatever the clause reads (ptr_spec_reject_apply_quantified_callee.c has the indexed callee, the `ensures` clause and the other positions); the tag `cerastes-unsupported_expression` and the three lines are those of the frozen build's older refusal, only the message changed ("... a function whose contract holds a quantified clause cannot be applied to a pointer at an offset ..."). The same application with a BARE argument in a contract is accepted (b5e); its check form is refused (record 0086 item 7, question 2208, M8; it ended in exit 3 before, the auditor's N1)
// Pre-registered from the audit's finding X1 and the frozen build's output (A/base-out/b5a, b5b, b5d), before any run in this file: rejected, tag cerastes-unsupported_expression, at the application's line. First run after the checker's fix: matched at L22, L33, L41, both modes; the header re-worded for question 543's rule (comment text only, rows and lines unchanged)
#include <cerastes.h>

CERASTES_PURE bool ge_first(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= a[0];
}

CERASTES_PURE int minfirst(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n))
{
  return a[0];
}

int in_contract(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(ge_first, p, n) && minfirst(p + 1, n - 1) >= 0)  // <- here
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
  return 0;
}

int in_check(void)
{
  int a[4] = {9, 1, 2, 3};
  CERASTES_CHECK(minfirst(a + 1, 3) == 1);  // <- here
  return a[0];
}

int in_invariant(void)
{
  int a[4] = {9, 1, 2, 3};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && minfirst(a + 1, 3) == 1)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}
