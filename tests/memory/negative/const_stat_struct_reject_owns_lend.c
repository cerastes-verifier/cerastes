// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: `&g` lent to an `owns` parameter
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

void take(const struct point *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));

int main(void)
{
  take(&P);  // <- here
  return 0;
}
