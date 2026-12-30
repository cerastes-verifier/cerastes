// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_code.c
// Pins: 0088 item 1b: the condition is turned round, so the excluded arm is taken
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

struct S {
  int x;
  int y;
};

void arms(void)
{
  struct S s = {1, 2};
  if (&s.y < &s.x) {
    s.x = 3;
  }
  else {
    CERASTES_CHECK(false);  // <- here
  }
}
