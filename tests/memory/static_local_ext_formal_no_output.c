// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: `claim` compares its parameter with `n` but has no output atom, so `n` is not handed out and neither result of `get` is `n`
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void claim(int* p)
    CERASTES_REQUIRES(cerastes_reads(*p))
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
  CERASTES_CHECK(*a == 1);
  (void)b;
  return 0;
}
