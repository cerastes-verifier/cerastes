// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: M8: `return &g.x`
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

const int *get_x(void)
{
  return &P.x;  // <- here
}

int main(void)
{
  return 0;
}
