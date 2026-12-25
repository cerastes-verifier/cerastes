#include <cerastes.h>
#include <stddef.h>
namespace { struct T { int x; }; }
T slot[2];
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))
    CERASTES_ENSURES(cerastes_owns(slot) && slot[1].x == 1);
