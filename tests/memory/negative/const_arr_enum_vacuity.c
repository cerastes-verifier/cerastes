// expect: error check @ L22
// expect: error check @ L29
// expect: error check @ L36
// expect: error check @ L42
// mode: c23
// c-only: a `const` object without an initializer is an error in C++
// twin: tests/memory/const_arr_enum.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail at the end of each holder of one, two and three such objects and of `main`; enumeration arrays
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

enum color { RED, GREEN, BLUE };

static const enum color A[2] = {BLUE};
static const enum color B[2] = {GREEN, BLUE};
static const enum color C[2];

int one(void)
{
  int v = A[0] == BLUE;
  CERASTES_CHECK(false);  // <- here
  return v;
}

int two(void)
{
  int v = (A[0] == BLUE) + (B[1] == BLUE);
  CERASTES_CHECK(false);  // <- here
  return v;
}

int three(void)
{
  int v = (A[1] == RED) + (B[1] == BLUE) + (C[0] == RED);
  CERASTES_CHECK(false);  // <- here
  return v;
}

int main(void)
{
  CERASTES_CHECK(false);  // <- here
  return A[0] == B[1] && C[1] == RED ? 0 : 1;
}
