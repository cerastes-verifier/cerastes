// expect: rejected cerastes-call_without_contract @ L12
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_not_invalidating.c
// Pins: 0006 item 6, 0011 item 5 (question 747): 0058 item 2: `not_invalidating` on a parameter is a promise about lifetimes, not a contract: the call of a function with no body that has only the mark is rejected (accepted before the fix, with the caller keeping `a`)
#include <cerastes.h>

void touch(int *p CERASTES_NOT_INVALIDATING);

int f(void)
{
  int a = 1;
  touch(&a);  // <- here
  CERASTES_CHECK(a == 1);
  return a;
}
