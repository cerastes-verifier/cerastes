// expect: error function-type:postcondition @ L20
// mode: c23, c++20
// twin: tests/memory/fnptr_cell_global_init_impl.c
// Pins: record 0076 item 9: the dispatcher is proved for a function converted only by a global's initializer and never called: `function-type` at the declaration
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

static above_fn *g = same;  // <- here

int main(void)
{
  return g != NULL;
}
