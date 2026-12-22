// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 items 1, 5: a contract type whose contract names a file-scope variable: two calls through the pointer count it up
#include <cerastes.h>
#include <stddef.h>

static int counter = 0;

typedef void tick_fn(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter >= 0 && counter < 100)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1);

void tick(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter >= 0 && counter < 100)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == cerastes_old(counter) + 1)
{
  counter = counter + 1;
}

void run_twice(tick_fn *f)
    CERASTES_REQUIRES(f != NULL && cerastes_owns(counter) && counter == 0)
    CERASTES_ENSURES(cerastes_owns(counter) && counter == 2)
{
  f();
  f();
}

void use(void)
    CERASTES_REQUIRES(cerastes_owns(counter) && counter == 0)
    CERASTES_ENSURES(cerastes_owns(counter))
{
  run_twice(tick);
}
