// expect: error check @ L20
// expect: error check @ L26
// mode: c23, c++20
// twin: tests/memory/const_arr_struct_pointer.c
// Pins: a pointer member claimed to be another pointer: a listed one and a zero-filled one
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct ref {
  int *p;
  int n;
};

static int x = 3;
static const struct ref R[3] = {{&x, 1}, {NULL, 2}};

static int listed(void)
{
  CERASTES_CHECK(R[1].p == &x);  // <- here
  return R[1].n;
}

int main(void)
{
  CERASTES_CHECK(R[2].p == &x);  // <- here
  return listed();
}
