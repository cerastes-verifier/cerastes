// expect: error check @ L21
// expect: error check @ L30
// expect: error check @ L40
// expect: error check @ L46
// mode: c23, c++20
// twin: tests/memory/const_arr_ptr.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail at the end of each holder of one, two and three such objects and of `main`; arrays of pointers
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int x = 3;
static int y = 4;
static int *const A[3] = {&x, &y};
static int *const B[2] = {&y};
static int *const C[2] = {NULL, &x};

int one(void)
{
  int v = A[2] == NULL;
  CERASTES_CHECK(false);  // <- here
  return v;
}

int two(void)
{
  int *p0 = A[0];
  int *p1 = B[1];
  int v = (p0 == &x) + (p1 == NULL);
  CERASTES_CHECK(false);  // <- here
  return v;
}

int three(void)
{
  int *p0 = A[1];
  int *p1 = B[0];
  int *p2 = C[1];
  int v = (p0 == &y) + (p1 == &y) + (p2 == &x);
  CERASTES_CHECK(false);  // <- here
  return v;
}

int main(void)
{
  CERASTES_CHECK(false);  // <- here
  return A[0] == C[1] && B[0] != NULL ? 0 : 1;
}
