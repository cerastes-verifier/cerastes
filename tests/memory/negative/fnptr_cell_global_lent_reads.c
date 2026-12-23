// expect: error permission @ L29
// mode: c23, c++20
// twin: tests/memory/fnptr_block_extern.c
// Pins: record 0076 item 9: the share of a `reads` lent through the address of a function pointer global to a function that keeps it is not there to give back at the return
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

typedef int unop_fn(int);

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

int (*hook)(int) = inc;

// Another unit defines it: it keeps the share it is given.
void keep(unop_fn **p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int use(int x)
    CERASTES_REQUIRES(cerastes_reads(hook) && hook != NULL)
    CERASTES_ENSURES(cerastes_reads(hook))
{
  int r = hook(x);
  keep(&hook);
  return r;  // <- here
}
