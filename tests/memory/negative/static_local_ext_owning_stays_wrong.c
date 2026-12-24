// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/static_local_ext_owning_stays.c
// Pins: the twin of static_local_ext_owning_stays: `x` holds what was stored in it, not what was stored through `t`
// Pre-registered from record 0076 item 19 as Part S2 rewrites it, before its code; an outcome is a prediction
#include <cerastes.h>
#include <stddef.h>

int x;

void tick(void)
    CERASTES_ENSURES(1 == 1);

int* where(void)
    CERASTES_REQUIRES(cerastes_owns(x))
    CERASTES_ENSURES(r, r == NULL && cerastes_owns(x))
{
  CERASTES_OWNING static int* t = NULL;
  tick();
  if (t != NULL)
  {
    x = 5;
    *t = 3;
    CERASTES_CHECK(x == 3);
  }
  return NULL;
}
