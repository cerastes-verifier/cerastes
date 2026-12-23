// expect: rejected cerastes-call_without_contract @ L20
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_result.c
// Pins: 0006 item 6, 0011 item 5 (question 747): a function with no body and no contract that returns a structure is not callable: it may write any global (accepted before the fix)
#include <cerastes.h>

struct pt {
  int x;
};

int g;

struct pt make(void);

int f(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g = 1;
  struct pt a = make();  // <- here
  CERASTES_CHECK(g == 1);
  return a.x;
}
