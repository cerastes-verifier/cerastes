// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0061 item 7 and 0082 items 3 and 12: the obligations of a quantified division, over two members of an element and over an element and a scalar (two arrays are refused: question 261): a divisor that the preconditions make positive is never zero and never -1
// Pre-registered from record 0010 item 11 and record 0061 item 7, before any run: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool y_positive(int k, const struct P *p, int n)
{
  return !(0 <= k && k < n) || p[k].y > 0;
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
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_forall(y_positive, p, n))
    CERASTES_REQUIRES(cerastes_forall(quotient_nonneg, p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n))
{
  (void)p;
  (void)n;
}

void over_array(const int *a, int n, int d)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && d > 0)
    CERASTES_REQUIRES(cerastes_forall(ratio_nonneg, a, n, d))
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  (void)a;
  (void)n;
  (void)d;
}
