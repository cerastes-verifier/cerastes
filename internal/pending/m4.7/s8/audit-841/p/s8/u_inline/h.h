#include <cerastes.h>
#include <stddef.h>
inline struct { int x; } slot;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot.x < 100)
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == cerastes_old(slot.x) + 1);
