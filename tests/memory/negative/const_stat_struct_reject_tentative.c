// expect: rejected cerastes-unsupported_declaration @ L15
// mode: c23
// c-only: C++ refuses a const object without an initializer
// twin: tests/memory/const_stat_struct_read.c
// Pins: C's external `const struct S z;`: a tentative definition of an object another unit may define (C only)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

const struct point z;  // <- here

int main(void)
{
  return z.x;
}
