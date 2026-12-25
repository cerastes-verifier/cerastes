#include <cerastes.h>
#include <stddef.h>

struct { int x; } slot;
typedef __typeof__(slot) slot_t;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == 1);  // <- here
