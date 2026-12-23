// expect: error out-of-bounds @ L34
// expect: error permission @ L34
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_range_struct.c
// Pins: R5: the index may be `n`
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

struct cmd
{
  int id;
  unop run;
};

static int call(const struct cmd *c, int n, int i, int x)
    CERASTES_REQUIRES(cerastes_reads_range(c, n) && 0 <= i && i <= n)
    CERASTES_ENSURES(cerastes_reads_range(c, n))
{
  (void)n;
  if (c[i].run != NULL)  // <- here  // <- also
  {
    return c[i].run(x);
  }
  return x;
}

int main(void)
{
  struct cmd c[2] = {{1, inc}, {2, dec}};
  return call(c, 2, 1, 5) == 4;
}
