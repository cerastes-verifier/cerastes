// expect: rejected cerastes-unsupported_expression @ L19
// expect: rejected cerastes-unsupported_expression @ L26
// expect: rejected cerastes-unsupported_annotation @ L33
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_offset_check.c
// Pins: 0065 item 10 (advisor point 5, edg-backend report 5 section 3): the argument's top node may be built, nothing nested in it: a conditional with pointer arithmetic below the top, `(a + 1) + 1`, a conditional of element addresses
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes n01, n04, n02 (gate open))
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int f_cond(int *p, int n, int c)
    CERASTES_REQUIRES(n > 3 && cerastes_owns_range(p, n))
{
  int *q = p;
  CERASTES_CHECK(cerastes_forall(nonneg, c ? q + 1 : q, 2));  // <- here
  return q[0];
}

int f_nested(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, (a + 1) + 1, 2));  // <- here
  return a[0] + c;
}

int f_cond_addr(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(cerastes_forall(nonneg, c ? &a[1] : a, 2));  // <- here
  return a[0];
}
