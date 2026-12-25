#include <cerastes.h>
#include <stddef.h>

namespace {
struct T { int x; };
}
T slot;

void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot) && slot.x < 100)  // <- here
    CERASTES_ENSURES(cerastes_owns(slot) && slot.x == cerastes_old(slot.x) + 1);  // <- here
