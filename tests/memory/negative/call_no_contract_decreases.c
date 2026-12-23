// expect: rejected cerastes-call_without_contract @ L17
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_ptr.c
// Pins: 0011 item 5 (question 747): a `decreases` alone is no contract: a function with no body that has nothing else is not callable (accepted before the fix)
#include <cerastes.h>

struct pt {
  int x;
};

void touch(struct pt *p) CERASTES_DECREASES(0);

int caller(void)
{
  struct pt a;
  a.x = 1;
  touch(&a);  // <- here
  CERASTES_CHECK(a.x == 1);
  return a.x;
}
