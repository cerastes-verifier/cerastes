// expect: error check @ L16
// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/const_arr_local_ptr.c
// Pins: a wrong element of a frozen array of pointers
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

static int x = 3;
static int y = 4;

static int listed(void)
{
  int *const q[3] = {&x, &y};
  CERASTES_CHECK(q[0] == &y);  // <- here
  int *e = q[1];
  return e == &y ? 0 : 1;
}

int main(void)
{
  int *const q[3] = {&x, &y};
  CERASTES_CHECK(q[2] == &x);  // <- here
  int *e = q[2];
  return listed() + (e != NULL);
}
