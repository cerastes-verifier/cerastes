// expect: error check @ L43
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_mutable_table.c
// Pins: 749: the wrong value claimed after the call
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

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

static int run(unop const *t, int n, int i, int x)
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
  unop t[3] = {inc, dec, neg};
  int r = run(t, 3, 1, 5);
  CERASTES_CHECK(t[0] == dec);  // <- here
  return r == 4;
}
