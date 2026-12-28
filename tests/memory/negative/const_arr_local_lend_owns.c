// expect: error permission @ L36
// expect: error permission @ L42
// expect: error invalid-free @ L48
// expect: error invalid-free @ L54
// mode: c23, c++20
// twin: tests/memory/const_arr_local_struct.c
// Pins: a frozen array lent to `owns_range` and `owns`, and given to `free`
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

#include <stdlib.h>

struct P {
  int x;
  int y;
};

static void take(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  p[0].x = 9;
}

static void one(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p))
{
  *p = 9;
}

void range(void)
{
  const struct P t[2] = {{1, 2}, {3, 4}};
  take((struct P *)t);  // <- here
}

void cell(void)
{
  const int m[2][2] = {{1, 2}, {3, 4}};
  one((int *)&m[1][0]);  // <- here
}

void release(void)
{
  const struct P t[1] = {{1, 2}};
  free((void *)t);  // <- here
}

void release_cell(void)
{
  const int m[1][2] = {{1, 2}};
  free((void *)&m[0][0]);  // <- here
}

int main(void)
{
  return 0;
}
