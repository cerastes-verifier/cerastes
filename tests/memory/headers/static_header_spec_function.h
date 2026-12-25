#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE static bool ok(int x);

int get(void)
    CERASTES_ENSURES(r, ok(r));  // <- here
