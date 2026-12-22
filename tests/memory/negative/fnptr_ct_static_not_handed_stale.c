// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_not_handed.c
// Pins: record 0076 item 8 with a contract type: a `static` local nobody hands out is still unknown after a call through the pointer in its exported owner
#include <cerastes.h>
#include <stddef.h>

typedef int *slot_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int probe(slot_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  static int s = 0;
  s = 1;
  int *p = f();
  *p = 2;
  CERASTES_CHECK(s == 1);  // <- here
  return s;
}
