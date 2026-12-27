// expect: rejected cerastes-unsupported_expression @ L20
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: M8: `&g.x` stored into a global
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

static const int *gp;

int main(void)
{
  gp = &P.x;  // <- here
  return gp == NULL;
}
