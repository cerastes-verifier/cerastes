// expect: rejected cerastes-unsupported_expression @ L20
// expect: rejected cerastes-unsupported_expression @ L28
// expect: rejected cerastes-unsupported_annotation @ L36
// expect: rejected cerastes-unsupported_annotation @ L43
// mode: c23, c++20
// twin: tests/memory/ptr_spec_apply_offset_check.c
// Pins: 0065 item 10: the same refusals for a `pure` application that reads through its pointer argument: `p - c` (Q3), the result, `&x` of a cell, a conditional argument
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: rejected at each marked line (edg-backend report 5 probes a24, a32, a26, n03 (gate open)) UNSURE: `f_sub` DEPENDS ON Q3 as in ptr_spec_reject_forall_base_forms.c
#include <cerastes.h>

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

int f_sub(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n) && sum_to(p - 1, n - 1) == 0)  // <- here
{
  (void)p;
  return 0;
}

const int *f_result(const int *p, int n)
    CERASTES_REQUIRES(n > 3 && cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, sum_to(r + 1, 1) == 0)  // <- here
{
  return p;
}

int f_cell(void)
{
  int x = 1;
  CERASTES_CHECK(sum_to(&x, 1) == 1);  // <- here
  return x;
}

int f_cond(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(sum_to(c ? &a[1] : a, 2) == 0);  // <- here
  return a[0];
}
