// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: two counters nobody hands out: the fact of `*r` is usable
// Pre-registered from record 0055 item 3 ("The read of a covered place") and record 0076 item 8 before the merge of S16's main; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 7);

int tick(void)
{
  static int a;
  static int b;
  a = 0;
  b = 0;
  int* q = get();
  CERASTES_CHECK(*q == 7);
  CERASTES_CHECK(q != &a);
  CERASTES_CHECK(q != &b);
  CERASTES_CHECK(*q == 7);
  return (*q > 0) && (a > 0) && (b > 0);
}
