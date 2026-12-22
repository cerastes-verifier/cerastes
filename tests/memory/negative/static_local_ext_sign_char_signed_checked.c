// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/static_local_ext_sign_char_signed.c
// Pins: record 0076 item 8: the result of the declared-only function may be the handed-out `n` (covered), so the write through `a` may change `*q`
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
  CERASTES_CHECK(*q == 0);  // <- here
  return 0;
}
