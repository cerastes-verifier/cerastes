// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c23, c++20
// twin: tests/memory/static_local_ext_sign_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): the other direction, at width 64: the handed-out local is the unsigned one and the declared-only function returns a `long*`
#include <cerastes.h>
#include <stddef.h>

long* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

unsigned long* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static unsigned long n;  // <- here
  return &n;
}

int use(void)
{
  long* a = get();
  *a = 1;
  unsigned long* q = where();
  *q = 0u;
  CERASTES_CHECK(*a == 1);
  return 0;
}
