// expect: rejected cerastes-unsupported_expression @ L24
// expect: rejected cerastes-unsupported_expression @ L33
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_quantified_callee_row.c
// Pins: 0065 item 10 ("Decided", owner, option (3); audit round C-f's finding F1, internal/pending/m4.5e2/s3/auditor-report-C-f.md section 1): an array (or an element address) under a WRITTEN pointer cast, `(const int *)b`, passed for a parameter that no atom and no quantified clause of a `pure` callee with a `cerastes_forall` clause names, is rejected at the application's C line. The tree before this milestone VERIFIED the form (a cast on top of the argument hid it from the encoder's syntactic refusal of `p + c` and `&p[c]`; a cast between pointer types with the same pointee returns its operand's node, so the cast leaves no trace in the VIR and `(const int *)b` is `ElemAddr(AddrOf b, 0)`, the node `&b[0]` builds). The rejection is deliberate and listed for M8 (theme (c), the rest), where an element address for an unnamed parameter is lifted with its rows. Two rows: the application in a `check` and in a loop invariant over a local array. A pointer variable that holds the same address works instead: `const int *q = b; mu(a, q, 3)` verifies and its wrong twin fails at its line (the auditor's probes e4/k10); a matrix ROW (`m[1]`) is accepted for the same parameter: ptr_spec_apply_quantified_callee_row.c
// Pre-registered from record 0065 item 10's "Decided" paragraph and the auditor's probes f01 (a check) and f20 (a loop invariant: exit 2 at the application's line in both modes), before any run in this file: one rejected row per application, tag cerastes-unsupported_expression (the category of the neighbouring pin ptr_spec_reject_apply_quantified_callee.c; the il-analyst is changing the MESSAGE, not the category); both modes
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int mu(const int *a, const int *u, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))
{
  return u == a ? a[0] : -1;
}

int cast_in_check(void)
{
  int a[4] = {9, 1, 2, 3};
  int b[3] = {1, 2, 3};
  CERASTES_CHECK(mu(a, (const int *)b, 3) == -1);  // <- here
  return a[0] + b[0];
}

int cast_in_invariant(void)
{
  int a[4] = {9, 1, 2, 3};
  int b[3] = {1, 2, 3};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && mu(a, (const int *)b, 3) == -1)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0] + b[0];
}
