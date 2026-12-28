// expect: error postcondition @ L19
// mode: c23, c++20
// The first plan has one seat, so the postcondition `r >= 5` is wrong.
// Derived from constants_table.c.
#include <cerastes.h>

// tag::source[]
struct plan {
  int price;
  int seats;
};

static const struct plan plans[3] = {{10, 1}, {25, 5}, {90, 20}};

int seats_of(int k)
    CERASTES_REQUIRES(k >= 0 && k < 3)
    CERASTES_ENSURES(r, r >= 5)
{
  return plans[k].seats;
}
// end::source[]
