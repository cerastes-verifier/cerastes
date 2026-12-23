// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R4 R5: `p++`, `p + i`, difference and comparison over a `K **`, and `*(t + i)`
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

static int neg(int x)
{
  return x > INT_MIN ? -x : x;
}

static void walk(unop_fn **t, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 3))
    CERASTES_ENSURES(cerastes_reads_range(t, 3))
{
  unop_fn **p = t;
  p++;
  unop_fn **q = t + 2;
  CERASTES_CHECK(q - p == 1);
  CERASTES_CHECK(p < q && p != t);
  if (*p != NULL)
  {
    (*p)(x);
  }
  if (*q != NULL)
  {
    (*q)(x);
  }
  if (*(t + 0) != NULL)
  {
    (*(t + 0))(x);
  }
}

int main(void)
{
  unop_fn *t[3] = {inc, dec, neg};
  walk(t, 1);
  return 0;
}
