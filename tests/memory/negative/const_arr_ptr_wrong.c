// expect: error check @ L16
// expect: error check @ L23
// mode: c23, c++20
// twin: tests/memory/const_arr_ptr.c
// Pins: a listed pointer and the zero-filled one claimed to be other pointers
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int x = 3;
static int y = 4;
static int *const Q[3] = {&x, &y};

static int listed(void)
{
  CERASTES_CHECK(Q[1] == &x);  // <- here
  int *e = Q[1];
  return e == &y ? 0 : 1;
}

int main(void)
{
  CERASTES_CHECK(Q[2] == &y);  // <- here
  return listed();
}
