// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 9: `K **` with `owns` and `reads`; `(*pp)(x)` and `(**pp)(x)` both call the loaded pointer
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static void reset(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == inc)
{
  *pp = inc;
}

static int fire(int (**pp)(int), int x)
    CERASTES_REQUIRES(cerastes_reads(*pp) && *pp != NULL)
    CERASTES_ENSURES(r, cerastes_reads(*pp))
{
  int a = (*pp)(x);
  int b = (**pp)(x);
  return a + b * 0;
}

int use(void)
{
  int (*p)(int) = NULL;
  reset(&p);
  CERASTES_CHECK(p == inc);
  return (fire(&p, 3) > 0) + (p(1) > 0);
}
