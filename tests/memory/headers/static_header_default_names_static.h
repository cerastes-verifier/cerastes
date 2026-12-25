#include <cerastes.h>
#include <stddef.h>

static int slot;

CERASTES_PURE static bool ok(int *p, int *q = &slot)  // <- here
{
  return p == q;
}

int *where()
    CERASTES_ENSURES(r, ok(r));
