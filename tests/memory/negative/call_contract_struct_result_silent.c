// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/call_contract_struct_result.c
// Pins: 0006 item 6: the twin of call_contract_struct_result.c with a contract that says nothing of the result: the caller does not know the member
#include <cerastes.h>

struct pt {
  int x;
};

struct pt make(void)
    CERASTES_ENSURES(true);

int f(void)
{
  struct pt a = make();
  CERASTES_CHECK(a.x == 3);  // <- here
  return a.x;
}
