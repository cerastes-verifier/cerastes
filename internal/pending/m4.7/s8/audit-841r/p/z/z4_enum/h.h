#include <cerastes.h>
#include <stddef.h>
inline enum { A0, B0 } slot;
typedef __typeof__(slot) E;
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(slot))
    CERASTES_ENSURES(cerastes_owns(slot) && slot == B0);
