// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_code.c
// Pins: 0088 item 1a: siblings compare strictly by member index for all four operators: the later member is not <= the earlier one
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one postcondition error at the return
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int not_le(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct S s = {1, 2};
  return &s.y <= &s.x;  // <- here
}
