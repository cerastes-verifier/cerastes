// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 749: one cell read through a `K *const *` under `reads`
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int one(unop const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp))
{
  if (*pp != NULL)
  {
    return (*pp)(1);
  }
  return 0;
}

int main(void)
{
  unop a = inc;
  return one(&a) == 2;
}
