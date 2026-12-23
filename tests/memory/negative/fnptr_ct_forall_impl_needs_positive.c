// expect: error function-type:precondition @ L41
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_forall.c
// Pins: record 0076 item 5: an implementer whose `cerastes_forall` asks more of the elements than the type's gives does not satisfy it
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE bool positive(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

typedef int pick_fn(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && cerastes_forall(nonneg, a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r >= 0);

int first(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 0 && cerastes_forall(positive, a, n))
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
  return apply(first, a, 2);  // <- here
}
