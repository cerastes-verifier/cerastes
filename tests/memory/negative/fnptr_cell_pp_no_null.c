// expect: error null-dereference @ L14
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_pp.c
// Pins: record 0076 item 9: the loaded pointer of a `K **` may be null without the fact
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

static int fire(int (**pp)(int), int x)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp))
{
  return (*pp)(x);  // <- here
}

int use(void)
{
  int (*p)(int) = NULL;
  return fire(&p, 3);
}
