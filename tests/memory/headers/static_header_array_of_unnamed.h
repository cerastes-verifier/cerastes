#include <cerastes.h>
#include <stddef.h>

struct { int x; } slot[2];

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot[1].x < 100)  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot[1].x == cerastes_old(slot[1].x) + 1);  // <- here
