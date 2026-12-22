// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: two handed-out `static int` beside one `int` output of a declared-only function: the cover is the disjunction of both, and the contract is well formed (Audit X found an internal error in this shape)
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int a = 0;
  static int b = 0;
  if (k > 0)
  {
    return &a;
  }
  return &b;
}

int use(int k)
{
  int* p = get();
  *p = 1;
  CERASTES_CHECK(*p == 1);
  int* q = where(k);
  *q = 2;
  CERASTES_CHECK(*q == 2);
  return 0;
}
