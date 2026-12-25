// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/const_obj_struct_object.c
// Pins: a wrong member value of a `const` structure local
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int const_local(void)
{
  const struct S s = {1, 2};
  CERASTES_CHECK(s.y == 3);  // <- here
  return s.x;
}
