// expect: error permission @ L40
// mode: c23, c++20
// twin: tests/memory/forall_call_argument.c
// Pins: record 0086 item 6: the expression argument points one element from the end, so the callee's range is not there
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int total(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && cerastes_forall(nonneg, a, n))
{
  return a[0] + 0 * n;
}

int g(const int *a, int n)
    CERASTES_REQUIRES(2 <= n && n <= 3 && cerastes_reads_range(a, n) && a[0] >= 0 && a[1] >= 0 && total(a, 2) >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == 0)
{
  (void)a;
  (void)n;
  return 0;
}

int literal_call(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, 4};
  return g(a, 3);
}

int expression_call(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, 4};
  return g(a + 3, 2);
}
