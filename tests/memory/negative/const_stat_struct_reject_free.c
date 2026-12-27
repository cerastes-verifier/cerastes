// expect: rejected cerastes-unsupported_expression @ L19
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: `free` of the address of the object
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int main(void)
{
  free((void *)&P);  // <- here
  return 0;
}
