// expect: error permission @ L22
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_ptr_ptr.c
// Pins: 0037: the twin of call_contract_struct_ptr_ptr.c: after the call that takes `owns(*slot)` the pointer may point to anything, so reading through it is refused (the contract says it is not null, so the one failing row is the permission)
#include <cerastes.h>
#include <stddef.h>

struct pt {
  int x;
};

void reset(struct pt **slot)
    CERASTES_REQUIRES(cerastes_owns(*slot))
    CERASTES_ENSURES(cerastes_owns(*slot) && *slot != NULL);

int f(void)
{
  struct pt a;
  a.x = 1;
  struct pt *p = &a;
  reset(&p);
  return p->x;  // <- here
}
