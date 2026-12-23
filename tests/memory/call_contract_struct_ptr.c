// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0006 item 6, 0037 (question 747): a function with no body but with a contract is called with a pointer to a structure: `reads` lends the object, so the caller keeps its value; `owns` in and out hands it over, so the caller forgets the value and writes it again
#include <cerastes.h>

struct pt {
  int x;
};

void look(const struct pt *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p));

void poke(struct pt *p)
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
