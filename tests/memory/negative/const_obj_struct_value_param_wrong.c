// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/const_obj_struct_value_param.c
// Pins: the frozen copy of a `const` structure parameter holds the argument member by member: the result is not the other member
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int f(const struct S s)
    CERASTES_ENSURES(r, r == s.y)
{
  return s.x;  // <- here
}
