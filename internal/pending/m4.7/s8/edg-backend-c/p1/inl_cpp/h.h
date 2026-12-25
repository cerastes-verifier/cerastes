#include <cerastes.h>
#include <stddef.h>
static int slot;
inline int *where()
    CERASTES_ENSURES(r, r == &slot)
{ return &slot; }
