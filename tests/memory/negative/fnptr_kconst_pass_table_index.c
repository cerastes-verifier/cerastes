// expect: error out-of-bounds @ L35
// expect: error permission @ L35
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_pass_table.c
// Pins: 749: the index may be `n`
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

static unop const table[3] = {inc, dec, neg};

static int run(unop const *t, int n, int i, int x)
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
  return run(table, 3, 1, 5) == 4;
}
