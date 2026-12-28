// expect: rejected cerastes-unsupported_expression @ L16
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: `&g.x` (a member's address) in a static initializer stays refused (M8, record 0078 item 11)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

static const int *gp = &P.x;  // <- here

int main(void)
{
  return *gp;
}
