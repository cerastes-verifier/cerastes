// expect: error pointer-comparison @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_code.c
// Pins: 0088 item 1 and 0065 item 5: only the ordering asks for one complete object; a DIFFERENCE of two members stays undefined and is reported
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one pointer-comparison error at the subtraction (as today)
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int difference(void)
{
  struct S s = {1, 2};
  int *p = &s.x;
  int *q = &s.y;
  return (int)(q - p);  // <- here
}
