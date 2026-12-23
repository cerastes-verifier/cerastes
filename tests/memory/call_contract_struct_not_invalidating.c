// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0058 item 2 (question 747): a function with no body with a contract and `not_invalidating` on its structure pointer parameter is called: the mark adds its promise, the contract says what happens to the values
#include <cerastes.h>

struct pt {
  int x;
};

void look(const struct pt *p CERASTES_NOT_INVALIDATING)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void poke(struct pt *p CERASTES_NOT_INVALIDATING)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct pt a;
  a.x = 1;
  look(&a);
  CERASTES_CHECK(a.x == 1);
  poke(&a);
  a.x = 2;
  return a.x;
}
