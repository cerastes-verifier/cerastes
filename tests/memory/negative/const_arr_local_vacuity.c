// expect: error check @ L25
// expect: error check @ L35
// expect: error check @ L46
// mode: c23, c++20
// twin: tests/memory/const_arr_local_struct.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail beside one, two and three frozen local arrays of each kind
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

enum color { RED, GREEN, BLUE };

static int g = 3;

int one(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  const struct P t[2] = {{n, 2}, {3, 4}};
  int v = t[0].x;
  CERASTES_CHECK(false);  // <- here
  return v;
}

int two(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  const int m[2][2] = {{n, 2}};
  const bool b[2] = {true};
  int v = m[0][0] + b[0];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int three(int n)
    CERASTES_REQUIRES(0 <= n && n < 10)
{
  const enum color c[2] = {BLUE};
  int *const q[2] = {&g};
  const struct P t[2] = {{n, 2}};
  int v = (c[0] == BLUE) + (q[1] == NULL) + t[0].y;
  CERASTES_CHECK(false);  // <- here
  return v;
}

int main(void)
{
  return 0;
}
