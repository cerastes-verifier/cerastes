// expect: error overflow @ L32
// expect: error overflow @ L41
// mode: c23, c++20
// twin: tests/memory/forall_quotient.c
// Pins: 0010 item 11, 0061 item 7: a divisor that the preconditions make nonzero and no more may be -1 with the smallest value of `int` as the dividend: the overflow row of the quantified division, over two members of an element and over an element and a scalar, one error each at the quantifier (no other quantifier test expects this row)
// Pre-registered from record 0010 item 11 and record 0061 item 7, before any run: one `overflow` at each quantifier
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool y_nonzero(int k, const struct P *p, int n)
{
  return !(0 <= k && k < n) || p[k].y != 0;
}

CERASTES_PURE bool quotient_nonneg(int k, const struct P *p, int n)
{
  return !(0 <= k && k < n) || p[k].x / p[k].y >= 0;
}

CERASTES_PURE bool ratio_nonneg(int k, const int *a, int n, int d)
{
  return !(0 <= k && k < n) || a[k] / d >= 0;
}

void over_members(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(y_nonzero, p, n))
    CERASTES_REQUIRES(cerastes_forall(quotient_nonneg, p, n))  // <- here
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
}

void over_array(const int *a, int n, int d)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && d != 0)
    CERASTES_REQUIRES(cerastes_forall(ratio_nonneg, a, n, d))  // <- here
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  (void)a;
  (void)n;
  (void)d;
}
