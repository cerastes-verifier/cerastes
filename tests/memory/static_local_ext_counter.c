// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a counter nobody hands out beside a declared-only function: the result of the function is not the counter, so its value is kept across a call that changes the counter
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int count(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

int use(void)
{
  int* p = get();
  *p = 1;
  (void)count();
  CERASTES_CHECK(*p == 1);
  return 0;
}
