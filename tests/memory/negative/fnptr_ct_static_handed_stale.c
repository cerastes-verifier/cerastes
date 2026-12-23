// expect: error check @ L25
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_static_handed.c
// Pins: record 0076 item 8 with a contract type: the implementer hands out its `static` local, so a second call through the pointer may change what the first result points to
#include <cerastes.h>
#include <stddef.h>

typedef int *slot_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int *slot(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r))
{
  static int s = 0;
  return &s;
}

void use_slot(slot_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  int *p = f();
  *p = 3;
  int *q = f();
  (void)q;
  CERASTES_CHECK(*p == 3);  // <- here
}

void use(void)
{
  use_slot(slot);
}
