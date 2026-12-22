// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_compare.c
// Pins: record 0076 item 8 with a contract type: once a function of this unit hands the `static` local out, the result of a call through the pointer may be that local
#include <cerastes.h>
#include <stddef.h>

typedef int *slot_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int *probe(slot_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s = 0;
  int *p = f();
  *p = 1;
  CERASTES_CHECK(p != &s);  // <- here
  return &s;
}
