// expect: error check @ L16
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_global.c
// Pins: the value row of a leaf: `k.x` is claimed to be 2
#include <cerastes.h>

struct S {
  int x;
  int y;
};

static const struct S k = {1, 2};

int main(void)
{
  CERASTES_CHECK(k.x == 2);  // <- here
  return k.x;
}
