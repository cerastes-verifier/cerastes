// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 2, 6: `while (p)` gives the body its `fp != NULL`; the body sets the pointer to null
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void once(void)
{
}

int drain(void (*p)(void))
{
  int n = 1;
  CERASTES_INVARIANT(n == 1 || (p == NULL && n == 0))
  CERASTES_DECREASES(n)
  while (p) {
    p();
    p = NULL;
    n = 0;
  }
  return n;
}

int use(void)
{
  return drain(once);
}
