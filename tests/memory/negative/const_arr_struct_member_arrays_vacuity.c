// expect: error check @ L41
// expect: error check @ L48
// expect: error check @ L55
// expect: error check @ L61
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_member_arrays.c
// Pins: vacuity: `CERASTES_CHECK(false)` must fail at the end of each holder of one, two and three such objects and of `main`; arrays of structures with array, pointer and callback members
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct rec {
  bool on[2];
  int w[2];
  int *p;
};

typedef int step_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100);

static int same(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, 0 <= r && r <= 100)
{
  return x;
}

struct op {
  step_fn *f;
};

static int x = 3;
static const struct rec A[2] = {{{true}, {1, 2}, &x}};
static const struct op B[2] = {{same}, {same}};
static const struct rec C[2] = {{{false, true}, {3}, NULL}};

int one(void)
{
  int v = A[0].w[1];
  CERASTES_CHECK(false);  // <- here
  return v;
}

int two(void)
{
  int v = A[0].w[0] + B[1].f(2);
  CERASTES_CHECK(false);  // <- here
  return v;
}

int three(void)
{
  int v = A[1].w[0] + B[0].f(1) + (C[0].on[1] ? 1 : 0);
  CERASTES_CHECK(false);  // <- here
  return v;
}

int main(void)
{
  CERASTES_CHECK(false);  // <- here
  return A[0].w[0] + B[0].f(0) + C[1].w[1];
}
