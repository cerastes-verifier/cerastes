// expect: rejected cerastes-function_pointer_recursion @ L27
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_bodiless_struct.c
// Pins: record 0076 items 7 and 8 (C3, C4): the implementer on the cycle is converted by a `static` local's initializer only, and the edge comes from a function without a body: the edges are computed after every initializer is read (UNSURE: the line is the initializer's, the only conversion)
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

struct ops {
  int (*cb)(int);
};

void fire(const struct ops *s)
    CERASTES_REQUIRES(cerastes_reads(*s))
    CERASTES_ENSURES(cerastes_reads(*s));

static int handler(int x)
{
  struct ops o = {NULL};
  fire(&o);
  return x;
}

int use(void)
{
  static int (*registered)(int) = handler;  // <- here
  return registered != NULL;
}
