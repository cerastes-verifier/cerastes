// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c23, c++20
// twin: tests/memory/static_local_ext_sign_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): the same for `char` beside `unsigned char`, the two of width 8
#include <cerastes.h>
#include <stddef.h>

unsigned char* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

char* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static char n;  // <- here
  return &n;
}

int use(void)
{
  unsigned char* a = get();
  *a = 1;
  char* q = where();
  *q = 0;
  CERASTES_CHECK(*a == 1);
  return 0;
}
