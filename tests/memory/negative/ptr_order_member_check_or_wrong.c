// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_check.c
// Pins: 0088 item 1c: under || in a check the order is C's too
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

struct S {
  int x;
  int y;
};

void checks(void)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.y;
  CERASTES_CHECK(q < p || false);  // <- here
  *p = 0;
  *q = 0;
}
