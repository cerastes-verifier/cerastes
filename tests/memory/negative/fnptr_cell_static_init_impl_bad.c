// expect: error function-type:postcondition @ L22
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init_impl.c
// Pins: record 0076 item 9: a `static` local's initializer is a conversion site: its implementer is proved though the local's value is unknown on each entry
// Pre-registered from record 0076 before Part C's code; an outcome is a prediction
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

typedef int above_fn(int x)
    CERASTES_REQUIRES(0 <= x && x < 1000)
    CERASTES_ENSURES(r, r > x);

static int same(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}

int use(void)
{
  static above_fn *g = same;  // <- here
  return g != NULL;
}
