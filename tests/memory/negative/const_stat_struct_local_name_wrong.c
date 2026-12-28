// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_local_name.c
// Pins: the value of a member of a `static const` local: `f` claims 2
#include <cerastes.h>

struct S {
  int x;
  int y;
};

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  static const struct S k = {1, 2};
  return k.x;  // <- here
}
