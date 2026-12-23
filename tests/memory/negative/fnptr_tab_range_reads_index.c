// expect: error out-of-bounds @ L28
// expect: error permission @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_range_reads.c
// Pins: R5: the index may be `n`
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
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  (void)n;
  if (t[i] != NULL)  // <- here  // <- also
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
