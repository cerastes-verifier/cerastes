// expect: rejected cerastes-unsupported_annotation @ L19
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: M8: an atom on the object in a loop invariant
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(cerastes_reads(P) && i <= 3)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return 0;
}
