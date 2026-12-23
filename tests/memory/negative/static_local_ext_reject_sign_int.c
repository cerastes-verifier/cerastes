// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c23, c++20
// twin: tests/memory/static_local_ext_sign_not_handed_out.c
// Pins: record 0076 item 8 (C) (M8): two integer types of one width are read as one: an `int*` converts to `unsigned*` without a cast under the default flags of gcc, so the result of the declared-only function may be `&n`
#include <cerastes.h>
#include <stddef.h>

unsigned* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int* where(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int n;  // <- here
  return &n;
}

int use(void)
{
  unsigned* a = get();
  *a = 1u;
  int* q = where();
  *q = 0;
  CERASTES_CHECK(*a == 1u);
  return 0;
}
