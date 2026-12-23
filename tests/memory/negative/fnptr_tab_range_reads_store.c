// expect: error permission @ L21
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_range_owns.c
// Pins: R5: a store through a read range
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

void install(unop_fn **t, int n)
    CERASTES_REQUIRES(cerastes_reads_range(t, n) && n >= 1)
    CERASTES_ENSURES(cerastes_reads_range(t, n))
{
  t[0] = inc;  // <- here
}
