// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), the accepted side: integer types of different widths stay two types, so a handed-out `int` beside a declared-only `unsigned long*` is accepted
#include <cerastes.h>
#include <stddef.h>

unsigned long* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;
  return &n;
}

int use(void)
{
  int* q = where();
  *q = 0;
  unsigned long* a = get();
  *a = 1u;
  CERASTES_CHECK(*a == 1u);
  return 0;
}
