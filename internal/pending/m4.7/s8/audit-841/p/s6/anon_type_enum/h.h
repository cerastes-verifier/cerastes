#include <cerastes.h>
#include <stddef.h>
namespace { enum E { A0, B0 }; }
E slot;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))
    CERASTES_ENSURES(cerastes_owns(slot) && slot == B0);
