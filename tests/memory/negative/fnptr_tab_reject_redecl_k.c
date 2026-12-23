// expect: rejected cerastes-annotation_mismatch @ L24
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_redecl.c
// Pins: R3: two declarations of one table give two contract types
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int low_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

typedef int other_fn(int x)
    CERASTES_ENSURES(r, r >= 0);

static int one(int x)
    CERASTES_ENSURES(r, r == 1)
{
  (void)x;
  return 1;
}

extern low_fn *tab[2];
other_fn *tab[2] = {one, one};  // <- here
