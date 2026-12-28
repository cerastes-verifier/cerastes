// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function without a body whose `ensures` names two objects: the caller knows that they differ, by the liveness share of each atom (two `owns` atoms say two objects, as everywhere)
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct k {
  const int v;
};

// Another unit defines it.
struct k *same(struct k *a)
    CERASTES_REQUIRES(cerastes_owns(*a))
    CERASTES_ENSURES(r, cerastes_owns(*a) && cerastes_owns(*r) && a->v == cerastes_old(a->v));

int main(void)
{
  struct k x = {1};
  struct k *q = same(&x);
  (void)q;
  CERASTES_CHECK(q != &x);
  return 0;  // end
}
