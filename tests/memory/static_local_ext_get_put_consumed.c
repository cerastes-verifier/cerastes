// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the result of a declared-only function is given for good to another beside a counter nobody hands out (a RULE CHANGE: this program was pinned as a false alarm until the fix of the consuming call)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

void put(int* p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(true);

int counter(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

void use(void)
{
  int* p = get();
  *p = 3;
  put(p);
}
