// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R5: a table passed under `reads_range`, subscripted and called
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

static int run(unop_fn **t, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  (void)n;
  if (t[i] != NULL)
  {
    return t[i](x);
  }
  return x;
}

int main(void)
{
  unop_fn *t[2] = {inc, dec};
  return run(t, 2, 1, 5) == 4;
}
