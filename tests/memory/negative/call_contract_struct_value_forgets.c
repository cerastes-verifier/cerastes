// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_value.c
// Pins: 0037: the twin of call_contract_struct_value.c: after the call that takes `owns(g)` and gives it back the old value of the global is not known
#include <cerastes.h>

struct pt {
  int x;
};

int g;

void poke(struct pt p)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g));

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  struct pt a = {1};
  g = 1;
  poke(a);
  CERASTES_CHECK(g == 1);  // <- here
  return a.x;
}
