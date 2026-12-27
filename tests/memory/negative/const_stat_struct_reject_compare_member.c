// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: M8: `&g.x` compared with another pointer
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int same(const int *q)
{
  return q == &P.x;  // <- here
}

int main(void)
{
  return 0;
}
