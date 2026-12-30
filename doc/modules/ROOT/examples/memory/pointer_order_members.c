// expect: verified
// expect: native-ok
// mode: c23, c++20
// tag::source[]
#include <cerastes.h>

struct point {
  int x;
  int y;
};

struct box {
  struct point lo;
  struct point hi;
};

int order(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct point s = {1, 2};
  struct box b = {{1, 2}, {3, 4}};
  int *px = &s.x;
  int *py = &s.y;
  CERASTES_CHECK(px < py);
  if (px < py) {
    return &b.lo.x < &b.lo.y;
  }
  return 0;
}
// end::source[]
