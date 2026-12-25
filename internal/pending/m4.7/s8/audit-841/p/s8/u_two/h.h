#include <cerastes.h>
#include <stddef.h>
struct { int x; } slot, slot2;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot.x < 100)
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == cerastes_old(slot.x) + 1);
