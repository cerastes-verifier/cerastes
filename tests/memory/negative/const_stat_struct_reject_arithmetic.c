// expect: rejected cerastes-unsupported_expression @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: M8: pointer arithmetic on the address of a structure block
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int f(void)
{
  const struct point *p = &P + 1;  // <- here
  return p != NULL;
}

int main(void)
{
  return 0;
}
