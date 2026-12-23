// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 item 9: a write through `K **` under `reads` alone
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int inc(int x)
{
  return x < INT_MAX ? x + 1 : x;
}

static void set(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp))
{
  *pp = inc;  // <- here
}

int use(void)
{
  int (*p)(int) = NULL;
  set(&p);
  return p != NULL;
}
