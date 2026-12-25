#include <cerastes.h>
#include <stddef.h>
enum { A0, B0 } slot;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))
    CERASTES_ENSURES(cerastes_owns(slot) && slot == B0);
