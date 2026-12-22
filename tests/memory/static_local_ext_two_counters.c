// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: two `static int` beside one `int` output, neither handed out: no cover is drawn and the contract is well formed (the first form of the rule ended in an internal error here)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int c1(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

int c2(void)
{
  static int m = 0;
  if (m < 100)
  {
    ++m;
  }
  return m;
}

int use(void)
{
  int* p = get();
  *p = 1;
  CERASTES_CHECK(*p == 1);
  return *p < 0;
}
