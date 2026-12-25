#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE static bool ok2(int x);
CERASTES_PURE static bool ok(int x) { return ok2(x); }
int get(void)
    CERASTES_ENSURES(r, ok(r));
