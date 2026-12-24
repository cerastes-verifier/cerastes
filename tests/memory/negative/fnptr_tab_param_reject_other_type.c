// expect: rejected cerastes-unsupported_expression @ L28
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_param.c
// Pins: record 0076 items 3 and 21: a table of another element type as the argument of a call through the pointer is a conversion between function types (M8)
// Written at session 6 after Part T's code; the program or its expectation was corrected after its first run (question 160)
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

typedef int pos_fn(int x)
    CERASTES_REQUIRES(0 <= x);

typedef int first_fn(pos_fn *const *t, int x)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL && 0 <= x)
    CERASTES_ENSURES(cerastes_reads_range(t, 1));

void go(first_fn *g)
    CERASTES_REQUIRES(g != NULL)
{
  unop_fn *tab[1] = {inc};
  g(tab, 1);  // <- here
}
