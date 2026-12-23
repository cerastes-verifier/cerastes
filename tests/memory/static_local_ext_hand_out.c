// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, 0052 item 2 "Covered": the result of a declared-only function may be the handed-out `n`; the caller reads and writes it either way, through `n`'s own atom where it is `n`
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
    CERASTES_CHECK(*p == 5);
  }
  return 0;
}
