// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_not_invalidating.c
// Pins: 0037: the twin of call_contract_struct_not_invalidating.c: `not_invalidating` keeps the object alive, not its value
#include <cerastes.h>

struct pt {
  int x;
};

void poke(struct pt *p CERASTES_NOT_INVALIDATING)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int f(void)
{
  struct pt a;
  a.x = 1;
  poke(&a);
  CERASTES_CHECK(a.x == 1);  // <- here
  return a.x;
}
