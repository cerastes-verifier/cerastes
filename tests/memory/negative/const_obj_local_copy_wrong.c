// expect: error check @ L18
// mode: c23, c++20
// twin: tests/memory/const_obj_local_copy.c
// Pins: a copy from a frozen structure holds its values, not others
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

struct S {
  int x;
  int y;
};

int use(void)
{
  const struct S c = {1, 2};
  struct S m = c;
  CERASTES_CHECK(m.y == 3);  // <- here
  return m.x;
}
