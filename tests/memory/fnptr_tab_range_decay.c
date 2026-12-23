// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R5: a global table, a member table and a part of a table decayed to an array parameter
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

static int last(unop_fn *t[], int n, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 < n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  if (t[n - 1] != NULL)
  {
    return t[n - 1](x);
  }
  return x;
}

static unop_fn *gt[3] = {inc, dec, inc};

struct reg
{
  unop_fn *h[2];
};

int main(void)
{
  struct reg r = {{inc, dec}};
  int a = last(gt, 3, 1);
  int b = last(r.h, 2, 1);
  int c = last(gt + 1, 2, 1);
  return a + 0 * b + 0 * c;
}
