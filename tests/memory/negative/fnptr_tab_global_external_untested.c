// expect: error null-dereference @ L18
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_global_external.c
// Pins: R2: an element of an unknown table is called without a test
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int (*unop)(int);

unop gops[2];

int fire(int i, int x)
    CERASTES_REQUIRES(cerastes_reads(gops) && 0 <= i && i < 2)
    CERASTES_ENSURES(cerastes_reads(gops))
{
  return gops[i](x);  // <- here
}
