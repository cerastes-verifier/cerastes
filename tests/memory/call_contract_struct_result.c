// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0006 item 6 (question 747): a function with no body but with a contract returns a structure: the caller knows of the result what the contract says, and keeps the global the contract does not name
#include <cerastes.h>

struct pt {
  int x;
};

int g;

struct pt make(void)
    CERASTES_ENSURES(r, r.x == 3);

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g = 1;
  struct pt a = make();
  CERASTES_CHECK(a.x == 3);
  CERASTES_CHECK(g == 1);
  return a.x;
}
