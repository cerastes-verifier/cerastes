// expect: error check @ L28
// expect: error check @ L32
// expect: error check @ L39
// expect: error check @ L46
// expect: error check @ L52
// mode: c23, c++20
// twin: tests/memory/const_arr_struct.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail at the end of each holder of one, two and three such objects and of `main`; arrays of structures of two scalars, and inside a loop
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P A[3] = {{1, 2}, {3, 4}, {5, 6}};
static const struct P B[2] = {{7, 8}};
static const struct P C[2] = {{9, 10}, {11, 12}};

int one(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    CERASTES_CHECK(false);  // <- here
    i = i + 1;
  }
  int v = A[2].y;
  CERASTES_CHECK(false);  // <- here
  return v;
}

int two(void)
{
  int v = A[0].x + B[1].y;
  CERASTES_CHECK(false);  // <- here
  return v;
}

int three(void)
{
  int v = A[1].x + B[0].y + C[1].y;
  CERASTES_CHECK(false);  // <- here
  return v;
}

int main(void)
{
  CERASTES_CHECK(false);  // <- here
  return A[0].x + B[0].x + C[0].x;
}
