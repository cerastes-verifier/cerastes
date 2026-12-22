// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/fnptr_ct_global.c
// Pins: record 0076 items 1, 6: the type's `ensures` over a file-scope variable: one call counts it up once, a claim of two fails
#include <cerastes.h>
#include <stddef.h>

int counter = 0;

typedef void tick_fn(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter >= 0 && counter < 100)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1);

void run_once(tick_fn *f)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(counter) && counter == 0)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == 2)
{
  f();
}  // <- here
