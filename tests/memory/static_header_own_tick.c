// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, question 841: a function type and an exported function written in the `.c` file name that file's own `static`
// Drafted from record 0076 item 8 (question 841) before its code, and run on it
#include <cerastes.h>
#include <stddef.h>

static int ticks;

typedef void tick_fn(void)
    CERASTES_REQUIRES(cerastes_owns(ticks) && 0 <= ticks && ticks < 100)
    CERASTES_ENSURES(cerastes_owns(ticks) && ticks == cerastes_old(ticks) + 1);

static void tick(void)
    CERASTES_REQUIRES(cerastes_owns(ticks) && 0 <= ticks && ticks < 100)
    CERASTES_ENSURES(cerastes_owns(ticks) && ticks == cerastes_old(ticks) + 1)
{
  ticks = ticks + 1;
}

void run(tick_fn *f)
    CERASTES_REQUIRES(cerastes_owns(ticks) && ticks == 0 && f != NULL)
    CERASTES_ENSURES(cerastes_owns(ticks) && ticks == 1)
{
  f();
}

int main(void)
{
  ticks = 0;
  run(tick);
  CERASTES_CHECK(ticks == 1);
  return 0;
}
