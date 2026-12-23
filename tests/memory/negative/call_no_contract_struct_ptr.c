// expect: rejected cerastes-call_without_contract @ L17
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_ptr.c
// Pins: 0006 item 6, 0011 item 5 (question 747): a function with no body and no contract that takes a pointer to a structure is not callable: nothing says what it does to the structure, so the caller may not keep `a.x` (accepted before the fix)
#include <cerastes.h>

struct pt {
  int x;
};

void touch(struct pt *p);

int caller(void)
{
  struct pt a;
  a.x = 1;
  touch(&a);  // <- here
  CERASTES_CHECK(a.x == 1);
  return a.x;
}
