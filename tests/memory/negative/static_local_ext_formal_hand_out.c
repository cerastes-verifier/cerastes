// expect: error check @ L28
// mode: c23, c++20
// twin: tests/memory/static_local_ext_formal_no_output.c
// Pins: record 0076 item 8: a formal is a handing output too: `claim`'s `ensures(owns(*p))` has no `requires` partner and `cov_of` covers it with `n`, so a result of `get` may be `n`, which the second call may change (a test of types: no caller can pass `&n` to `claim`, whose `requires` reads `*p`)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void claim(int* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  static int n = 0;
  if (p != &n)
  {
    abort();
  }
}

int use(void)
{
  int* a = get();
  *a = 1;
  int* b = get();
  CERASTES_CHECK(*a == 1);  // <- here
  (void)b;
  return 0;
}
