// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R6: two elements of one K compared under a quantifier, a copy's contract
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

CERASTES_PURE bool same(int i, unop_fn **a, unop_fn **b, int n)
{
  return !(0 <= i && i < n) || a[i] == b[i];
}

static void copy2(unop_fn **d, unop_fn **s)
    CERASTES_REQUIRES(cerastes_owns_range(d, 2) && cerastes_reads_range(s, 2))
    CERASTES_ENSURES(cerastes_owns_range(d, 2) && cerastes_reads_range(s, 2) && cerastes_forall(same, d, s, 2))
{
  d[0] = s[0];
  d[1] = s[1];
}

int main(void)
{
  unop_fn *src[2] = {inc, dec};
  unop_fn *dst[2] = {NULL, NULL};
  copy2(dst, src);
  CERASTES_CHECK(dst[1] == src[1]);
  return dst[1](1) == 0;
}
