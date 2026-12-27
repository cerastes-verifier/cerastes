// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_read.c
// Pins: M8: an atom on the object (it is held through the implicit read group)
// Tag and line first read from a front-end run of the same form (the refusals are not predictions)
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int f(void)
    CERASTES_REQUIRES(cerastes_reads(*&P))  // <- here
{
  return 0;
}

int main(void)
{
  return 0;
}
