// expect: error check @ L23
// expect: error check @ L27
// expect: error check @ L34
// expect: error check @ L41
// expect: error check @ L47
// mode: c23, c++20
// twin: tests/memory/const_arr_rows.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail at the end of each holder of one, two and three such objects and of `main`; matrices, and inside a loop
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const int A[3][2] = {{1, 2}, {3}};
static const int B[2][2] = {{5, 6}, {7, 8}};
static const int C[2][3] = {{9}};

int one(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    CERASTES_CHECK(false);  // <- here
    i = i + 1;
  }
  int v = A[1][0];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int two(void)
{
  int v = A[0][1] + B[1][1];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int three(void)
{
  int v = A[2][1] + B[0][0] + C[1][2];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int main(void)
{
  CERASTES_CHECK(false);  // <- here
  return A[0][0] + B[0][0] + C[0][0];
}
