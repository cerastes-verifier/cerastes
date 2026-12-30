// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1b: <, <=, >, >= of two members of one structure object are defined in code and follow the declaration order; the arm that C excludes holds a check(false)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
#include <cerastes.h>
struct S {
  int x;
  int y;
};

void arms(void)
{
  struct S s = {1, 2};
  if (&s.x < &s.y) {
    s.x = 3;
  }
  else {
    CERASTES_CHECK(false);
  }
  if (&s.y > &s.x) {
    s.y = 4;
  }
  else {
    CERASTES_CHECK(false);
  }
  if (&s.x >= &s.y) {
    CERASTES_CHECK(false);
  }
  if (&s.y <= &s.x) {
    CERASTES_CHECK(false);
  }
}

int less(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct S s = {1, 2};
  return &s.x < &s.y;
}

int not_greater(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct S s = {1, 2};
  return &s.x > &s.y;
}

int both(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.y;
  int below = p <= q;
  int above = q >= p;
  return below && above;
}
