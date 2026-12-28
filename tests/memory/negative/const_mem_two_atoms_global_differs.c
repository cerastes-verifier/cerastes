// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/const_mem_two_atoms_global.c
// Pins: an `owns` of the `requires` and one of the `ensures` teach the caller no difference: the body gives back `&g`
// Pre-registered from record 0078 item 10 (Part M), after Audit M, before any run
#include <cerastes.h>
#include <stddef.h>

struct k {
  const int v;
};

static struct k g = {1};

struct k *pick(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(r, cerastes_owns(*r))
{
  return &g;
}

int main(void)
{
  struct k *q = pick();
  (void)q;
  CERASTES_CHECK(q != &g);  // <- here
  return 0;  // end
}
