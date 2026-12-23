// expect: rejected cerastes-call_without_contract @ L22
// mode: c++20
// twin: tests/memory/call_contract_struct_value.c
// Pins: 0006 item 6, 0011 item 5 (question 747): a call of an overloaded operator with no body and no contract that takes structures by value is refused as any such call is: it may write any global (accepted before the fix)
#include <cerastes.h>

struct pt {
  int x;
};

int g;

pt operator+(pt a, pt b);

int f()
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  pt a{1};
  pt b{2};
  g = 1;
  pt c = a + b;  // <- here
  CERASTES_CHECK(g == 1);
  return c.x;
}
