// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 1: a type's contract is read in order: `reads(*p)` before `*p` in the `requires` and in the `ensures`
#include <cerastes.h>
#include <stddef.h>

typedef int zero_fn(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p) && *p == 0)
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p);

int peek(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}

int apply(zero_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 0)
{
  int x = 0;
  return f(&x);
}

int use(void)
{
  return apply(peek);
}
