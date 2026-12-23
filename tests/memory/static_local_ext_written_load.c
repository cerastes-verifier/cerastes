// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: 0045 item 5's distinctness assert between the implicit `owns` of an `int` `static` local and a written `owns` through a load of the same type follows from the written tie
#include <cerastes.h>

void bump(int** pp)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_owns(**pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && cerastes_owns(**pp));

int g(int x)
{
  static int n = 0;
  n = x;
  int y = 0;
  int* q = &y;
  bump(&q);
  CERASTES_CHECK(q == &y);
  return n < *q;
}
