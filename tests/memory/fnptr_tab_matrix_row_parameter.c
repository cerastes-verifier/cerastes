// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: D1 R5: a matrix passed as a row parameter under `reads_range`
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

static int run(unop t[][2], int s, int e, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 2) && 0 <= s && s < 2 && 0 <= e && e < 2)
    CERASTES_ENSURES(cerastes_reads_range(t, 2))
{
  if (t[s][e] != NULL)
  {
    return t[s][e](x);
  }
  return x;
}

int main(void)
{
  unop m[2][2] = {{inc, dec}, {dec, inc}};
  return run(m, 1, 0, 5) == 4;
}
