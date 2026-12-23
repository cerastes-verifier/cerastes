// expect: rejected cerastes-unsupported_expression @ L33
// mode: c23, c++20
// twin: tests/memory/fnptr_kconst_cell.c
// Pins: 749 advisor (g): a `K2 **` given for a `K1 *const *`: K is compared through the `const`
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int low_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

static int take(low_fn *const *pp)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp))
{
  return *pp != NULL;
}

int use(void)
{
  other_fn *t = one;
  return take(&t);  // <- here
}
