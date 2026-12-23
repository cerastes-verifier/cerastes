// expect: error out-of-bounds @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_redecl.c
// Pins: R3: an index into the completed array
// Pre-registered from record 0076 items 10 and 11 before Part R's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static int dec(int x)
{
  return x > INT_MIN ? x - 1 : x;
}

extern unop_fn *tab[];
unop_fn *tab[2] = {inc, dec};

int get(int i)
    CERASTES_REQUIRES(cerastes_reads(tab) && 0 <= i && i <= 2)
    CERASTES_ENSURES(cerastes_reads(tab))
{
  return tab[i] != NULL;  // <- here
}
