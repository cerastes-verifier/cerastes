// expect: error pointer-comparison @ L17
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_code.c
// Pins: 0088 item 1b: members of two structure variables lie in two complete objects (CH2O: s1.a <= s2.a is undefined)
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one pointer-comparison error
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int two(void)
{
  struct S a = {1, 2};
  struct S b = {3, 4};
  return &a.x <= &b.y;  // <- here
}
