// expect: rejected cerastes-call_without_contract @ L21
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_value.c
// Pins: 0006 item 6, 0011 item 5 (question 747): a function with no body and no contract that takes a structure by value is not callable: it may write any global, so the caller may not keep `g` (accepted before the fix)
#include <cerastes.h>

struct pt {
  int x;
};

int g;

void touch(struct pt p);

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  struct pt a = {1};
  g = 1;
  touch(a);  // <- here
  CERASTES_CHECK(g == 1);
  return a.x;
}
