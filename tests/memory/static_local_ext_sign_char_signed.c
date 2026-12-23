// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 (C), the accepted side: `char` and `signed char` are one type here, so the cover lists the handed-out `char` local for a declared-only `signed char*` and the program is accepted
#include <cerastes.h>
#include <stddef.h>

signed char* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

char* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static char n;
  return &n;
}

int use(void)
{
  char* q = where();
  signed char* a = get();
  *q = 0;
  *a = 1;
  CERASTES_CHECK(*a == 1);
  return 0;
}
