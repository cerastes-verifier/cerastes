// The record's rule for a declared-only function that takes the pointer. Fails: the check.
// The same through a function this unit only declares, which takes the pointer (record 0076 item 8).
#include <cerastes.h>

int get_hook(void) CERASTES_REQUIRES(true);

static int n;

void run(int fp, int x)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_REQUIRES(fp != 0)
    CERASTES_ENSURES(cerastes_owns(n));

int g(int x)
    CERASTES_REQUIRES(cerastes_owns(n))
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(cerastes_owns(n))
{
  int h = get_hook();
  n = x;
  if (x > 0 && h != 0) {
    run(h, 0);
    CERASTES_CHECK(n == x);
  }
  return 0;
}
