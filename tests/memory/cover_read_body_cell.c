// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a correct body with a value fact of *r, where a static cell covers beside a static structure with two leaves: the postcondition and the return read one value
// Pre-registered from record 0055 item 3, "The read of a covered place" (the same holds for every read of *r in the ensures) before any run with the fix: verified; on the frozen base exit 3, the internal check of the postcondition (measured)
#include <cerastes.h>
#include <stdlib.h>

struct two {
  int a;
  int b;
};

int *make(int k)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 5)
{
  static struct two s;
  static int g;
  if (k == 1) {
    s.a = 5;
    return &s.a;
  }
  g = 5;
  s.b = 7;
  return &g;
}
