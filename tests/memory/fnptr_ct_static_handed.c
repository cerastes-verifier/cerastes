// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 with a contract type: `ensures(r, owns(*r))` of the type and an implementer that hands out its `static` local: the caller writes and reads the result whether or not it is that local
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

int use_slot(slot_fn *f)
    CERASTES_REQUIRES(f != NULL)
    CERASTES_ENSURES(r, r == 3)
{
  int *p = f();
  *p = 3;
  CERASTES_CHECK(*p == 3);
  return *p;
}

int use(void)
{
  return use_slot(slot);
}
