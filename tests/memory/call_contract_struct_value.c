// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0006 item 6, 0037 (question 747): a function with no body but with a contract takes a structure by value: a contract without atoms leaves the caller its global; `owns(g)` in and out takes the global's value away, and the caller's own structure is a copy's source and keeps its value
#include <cerastes.h>

struct pt {
  int x;
};

int g;

void touch(struct pt p)
    CERASTES_ENSURES(true);

void poke(struct pt p)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g));

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  struct pt a = {1};
  g = 1;
  touch(a);
  CERASTES_CHECK(g == 1);
  poke(a);
  CERASTES_CHECK(a.x == 1);
  g = 2;
  CERASTES_CHECK(g == 2);
  return a.x;
}
