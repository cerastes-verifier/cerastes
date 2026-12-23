// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: nobody hands `n` out, so the result of the declared-only function is not `n`; the caller reads and writes it
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int use(int x)
{
  static int n = 0;
  n = x;
  int* p = get();
  if (p != NULL)
  {
    *p = 1;
    CERASTES_CHECK(*p == 1);
  }
  return n < 0;
}
