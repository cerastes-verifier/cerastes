// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/static_local_ext_hand_out.c
// Pins: record 0076 item 8: a wrong value read back through the possibly covered result is reported
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n = 0;
  return &n;
}

int use(int x)
{
  int* p = get();
  int* q = where();
  *q = x;
  if (p != NULL)
  {
    *p = 5;
    CERASTES_CHECK(*p == 6);  // <- here
  }
  return 0;
}
