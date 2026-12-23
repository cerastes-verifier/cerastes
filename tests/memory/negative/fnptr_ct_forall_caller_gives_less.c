// expect: error precondition @ L43
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_forall.c
// Pins: record 0076 item 6: a call through the pointer with an element that breaks the type's `cerastes_forall`
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

typedef int pick_fn(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r >= 0);

int first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r >= 0)
{
  (void)n;
  return a[0];
}

int apply(pick_fn *f, const int *a, int n)
    CERASTES_REQUIRES(f != NULL && cerastes_reads_range(a, n) && n > 0 && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r >= 0)
{
  return f(a, n);
}

int use(void)
    CERASTES_ENSURES(r, r >= 0)
{
  int a[2] = {1, 2};
  return apply(first, a, 2);
}

int other(pick_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  int a[2] = {1, -2};
  return f(a, 2);  // <- here
}
