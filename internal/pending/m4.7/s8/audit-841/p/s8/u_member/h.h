#include <cerastes.h>
#include <stddef.h>
struct { int x; } slot;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot.x) && slot.x < 100)
    CERASTES_ENSURES(cerastes_owns(slot.x) && slot.x == cerastes_old(slot.x) + 1);
