// expect: rejected cerastes-call_without_contract @ L18
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_ptr_ptr.c
// Pins: 0006 item 6, 0011 item 5 (question 747): a function with no body and no contract that takes a pointer to a pointer to a structure is not callable: it may store another address into `p` (accepted before the fix)
#include <cerastes.h>

struct pt {
  int x;
};

void reset(struct pt **slot);

int f(void)
{
  struct pt a;
  a.x = 1;
  struct pt *p = &a;
  reset(&p);  // <- here
  CERASTES_CHECK(p == &a);
  return p->x;
}
