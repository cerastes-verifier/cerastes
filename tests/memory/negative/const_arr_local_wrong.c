// expect: error check @ L18
// expect: error check @ L25
// expect: error check @ L33
// mode: c23, c++20
// twin: tests/memory/const_arr_local_scalars.c
// Pins: a wrong element of a frozen `bool`, enumeration and typedef'd local array
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };
typedef const int C2[2];

int flag(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  const bool q[3] = {n > 0, n > 1, false};
  CERASTES_CHECK(q[0]);  // <- here
  return q[1];
}

int hue(void)
{
  const enum color c[2] = {BLUE};
  CERASTES_CHECK(c[1] == BLUE);  // <- here
  return c[0] == BLUE;
}

int lim(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  C2 a = {n, 2};
  CERASTES_CHECK(a[1] == n);  // <- here
  return a[0];
}

int main(void)
{
  return 0;
}
