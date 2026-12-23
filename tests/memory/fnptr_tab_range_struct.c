// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: R5: a range over a pointer to structures that hold a callback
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
    CERASTES_REQUIRES(cerastes_reads_range(c, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_reads_range(c, n))
{
  (void)n;
  if (c[i].run != NULL)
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
