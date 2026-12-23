// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0006 item 6, 0037 (question 747): a function with no body but with a contract takes a pointer to a pointer to a structure: `reads(*slot)` leaves the caller's pointer as it was; `owns(*slot)` in and out takes the pointer's value away but not the structure it pointed to
#include <cerastes.h>

struct pt {
  int x;
};

void look(struct pt *const *slot)
    CERASTES_REQUIRES(cerastes_reads(*slot))
    CERASTES_ENSURES(cerastes_reads(*slot));

void reset(struct pt **slot)
    CERASTES_REQUIRES(cerastes_owns(*slot))
    CERASTES_ENSURES(cerastes_owns(*slot));

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct pt a;
  a.x = 1;
  struct pt *p = &a;
  look(&p);
  CERASTES_CHECK(p == &a);
  CERASTES_CHECK(p->x == 1);
  reset(&p);
  CERASTES_CHECK(a.x == 1);
  p = &a;
  return p->x;
}
