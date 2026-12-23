// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: `where` returns the address of `s` under no atom, so `s` is not handed out
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
{
  static int s = 0;
  return &s;
}

int use(void)
{
  int* a = get();
  *a = 1;
  int* b = get();
  CERASTES_CHECK(*a == 1);
  (void)b;
  return 0;
}
