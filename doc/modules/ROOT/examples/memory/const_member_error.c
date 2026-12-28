// expect: error permission @ L16
// mode: c23, c++20
// A write behind a cast into a const member of a structure that the function owns.
// tag::source[]
#include <cerastes.h>

struct account {
  const int number;
  int balance;
};

void renumber(struct account *a, int number)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(cerastes_owns(*a))
{
  *(int *)&a->number = number;
}
// end::source[]
