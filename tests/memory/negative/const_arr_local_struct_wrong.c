// expect: error check @ L20
// expect: error check @ L27
// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/const_arr_local_struct.c
// Pins: a wrong leaf of a frozen array of structures with a run-time initializer: a listed one, a zero-filled one and one in a copy
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int listed(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  const struct P t[3] = {{n, n + 1}, {3, 0}};
  CERASTES_CHECK(t[0].y == n);  // <- here
  return t[0].x;
}

int zero(void)
{
  const struct P t[3] = {{1, 2}};
  CERASTES_CHECK(t[2].y == 2);  // <- here
  return t[0].x;
}

int copy(void)
{
  const struct P t[2] = {{1, 2}, {3, 4}};
  struct P c = t[1];
  CERASTES_CHECK(c.y == 3);  // <- here
  return c.x;
}

int main(void)
{
  return 0;
}
