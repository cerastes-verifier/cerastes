// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_mem_two_atoms_result.c
// Pins: `check(false)` behind the call: the inhaled halves are consistent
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
  CERASTES_CHECK(false);  // <- here
  return 0;  // end
}
