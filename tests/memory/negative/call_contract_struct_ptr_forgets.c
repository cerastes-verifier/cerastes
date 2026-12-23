// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_ptr.c
// Pins: 0037: the twin of call_contract_struct_ptr.c: after the call that takes `owns(*p)` and gives it back the old value is not known
#include <cerastes.h>

struct pt {
  int x;
};

void poke(struct pt *p)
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
