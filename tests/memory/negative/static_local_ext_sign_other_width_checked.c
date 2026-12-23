// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/static_local_ext_sign_other_width.c
// Pins: record 0076 item 8: the declared-only function carries `n`'s atom, so the value stored before its call is unknown after it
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
  CERASTES_CHECK(*q == 0);  // <- here
  return 0;
}
