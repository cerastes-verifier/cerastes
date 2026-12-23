// expect: error permission @ L43
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_range_decay.c
// Pins: R5: a part of the table that runs past its end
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
  return last(gt + 1, 3, 1) + 0 * r.h[0](1);  // <- here
}
