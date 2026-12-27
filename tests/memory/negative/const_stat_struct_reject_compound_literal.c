// expect: rejected cerastes-unsupported_declaration @ L14
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: M8: an initializer that is a compound literal (the object is not a braced list)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = (struct point){3, 4};  // <- here

int main(void)
{
  return P.x;
}
