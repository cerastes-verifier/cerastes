#include <cerastes.h>
#include <stddef.h>
struct { int x; } slot;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == 1);
