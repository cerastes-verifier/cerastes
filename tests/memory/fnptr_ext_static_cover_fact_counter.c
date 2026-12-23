// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: nobody hands the two locals out (counters): nothing covers, the fact of `*r` is usable and the result is neither local
// Pre-registered from record 0055 item 3 ("The read of a covered place") and record 0076 item 8 before the merge of S16's main; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct two
{
  int a;
  int b;
};

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r) && *r == 7);

int tick(void)
{
  static struct two s;
  static int g;
  s.b = 0;
  g = 0;
  int* q = get();
  CERASTES_CHECK(*q == 7);
  CERASTES_CHECK(q != &g);
  CERASTES_CHECK(q != &s.b);
  CERASTES_CHECK(*q == 7);
  return (*q > 0) && (s.a > 0) && (g > 0);
}
