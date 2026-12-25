#include <cerastes.h>
#include <stddef.h>

using S = struct { int x; };
inline S slot;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == 1);  // <- here
