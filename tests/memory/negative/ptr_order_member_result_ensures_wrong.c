// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_result.c
// Pins: 0088 item 1c: the ensures turns the ordering round, which members in order contradict
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one postcondition error at the return
#include <cerastes.h>

struct S {
  int x;
  int y;
};

bool less(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && (p < q) == 1)
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == (q < p))
{
  return p < q;  // <- here
}
