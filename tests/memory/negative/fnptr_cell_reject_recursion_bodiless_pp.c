// expect: rejected cerastes-function_pointer_recursion @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_bodiless_struct.c
// Pins: record 0076 items 7 and 8 (C4): the same through `K **`
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

void fire(int (**pp)(int))
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(cerastes_reads(*pp));

static int handler(int x)
{
  struct ops o = {NULL};
  fire(&o.cb);
  return x;
}

int use(void)
{
  struct ops a = {handler};  // <- here
  return a.cb != NULL;
}
