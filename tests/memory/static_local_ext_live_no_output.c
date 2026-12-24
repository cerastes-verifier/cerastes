// expect: rejected cerastes-unsupported_declaration @ L13
// mode: c23, c++20
// twin: tests/memory/static_local_ext_stays.c
// Pins: record 0076 item 19 (question 828): `where` returns the address of `s` under no atom, so the address leaves without a permission beside a declared-only function with an output; accepted until session 7 of M4.7 on the trust that such a function returns no address it was not given a permission for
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
