// expect: error check @ L30
// mode: c23, c++20
// twin: tests/memory/static_local_ext_two_handed_out.c
// Pins: record 0076 item 8: the result of the declared-only function may be either handed-out local, so the write through `q` may change it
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
  CERASTES_CHECK(*p == 1);  // <- here
  return 0;
}
