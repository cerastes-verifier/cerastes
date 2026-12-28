// expect: rejected expr_not_a_modifiable_lvalue @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: a store by name is the front end's error
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int main(void)
{
  P.x = 1;  // <- here
  return 0;
}
