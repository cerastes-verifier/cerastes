// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8 with a contract type: a `static` local nobody hands out is not what the method for the type returns, though the method carries its atom (the dispatcher hands nothing out)
#include <cerastes.h>
#include <stddef.h>

typedef int *slot_fn(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int probe(slot_fn *f)
    CERASTES_REQUIRES(f != NULL)
{
  static int s = 0;
  int *p = f();
  *p = 1;
  CERASTES_CHECK(p != &s);
  return s;
}
