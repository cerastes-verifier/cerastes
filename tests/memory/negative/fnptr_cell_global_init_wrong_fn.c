// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init.c
// Pins: record 0076 item 9: `program_start` states the initializer's own function, not another of the signature
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

static int (*gi)(int) = inc;

int main(void)
{
  CERASTES_CHECK(gi == dec);  // <- here
  return gi(1) > 0;
}
