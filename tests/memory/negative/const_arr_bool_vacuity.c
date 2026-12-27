// expect: error check @ L19
// expect: error check @ L26
// expect: error check @ L33
// expect: error check @ L39
// mode: c23, c++20
// twin: tests/memory/const_arr_bool.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail at the end of each holder of one, two and three such objects and of `main`; `bool` arrays
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static const bool A[3] = {true, false, true};
static const bool B[3] = {false};
static const bool C[2] = {true, true};

int one(void)
{
  int v = A[0] + A[2];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int two(void)
{
  int v = A[0] + B[1];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int three(void)
{
  int v = A[0] + B[1] + C[1];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int main(void)
{
  CERASTES_CHECK(false);  // <- here
  return A[1] + B[2] + C[0];
}
