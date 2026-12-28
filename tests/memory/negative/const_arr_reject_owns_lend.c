// expect: rejected cerastes-unsupported_expression @ L33
// expect: rejected cerastes-unsupported_expression @ L38
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: an element of a static array of structures lent to an `owns` parameter and the array to `owns_range`
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};

static void one(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 9;
}

static void all(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  p[0].x = 9;
}

void element(void)
{
  one((int *)&T[0].x);  // <- here
}

void whole(void)
{
  all((struct P *)T);  // <- here
}

int main(void)
{
  return 0;
}
