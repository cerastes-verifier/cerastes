// expect: rejected cerastes-function_pointer_recursion @ L43
// mode: c23, c++20
// twin: tests/memory/fnptr_tab_param.c
// Pins: record 0076 items 7, 8 and 21: the cycle closes through two tables, by the table that the element type's own contract grants
// Written at session 6 after Part T's code, before its first run
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int unop_fn(int);

typedef int mid_fn(unop_fn **t)
    CERASTES_REQUIRES(cerastes_reads_range(t, 1))
    CERASTES_ENSURES(cerastes_reads_range(t, 1));

typedef void top_fn(mid_fn **m)
    CERASTES_REQUIRES(cerastes_reads_range(m, 1))
    CERASTES_ENSURES(cerastes_reads_range(m, 1));

static top_fn *chosen;

void keep(top_fn *p)
    CERASTES_REQUIRES(cerastes_owns(chosen))
    CERASTES_ENSURES(cerastes_owns(chosen))
{
  chosen = p;
}

int again(int x)
    CERASTES_REQUIRES(cerastes_reads(chosen))
    CERASTES_ENSURES(cerastes_reads(chosen))
{
  mid_fn *h[1] = {NULL};
  top_fn *v = chosen;
  if (v != NULL) {
    v(h);
  }
  return x;
}

int use(int x)
{
  unop_fn *k = again;  // <- here
  return k(x);
}
