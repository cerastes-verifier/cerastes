// expect: rejected cerastes-unsupported_attribute @ L15
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: a weak object: another definition could replace its value
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

extern const struct point P;
__attribute__((weak)) const struct point P = {3, 4};  // <- here

int main(void)
{
  return P.x;
}
