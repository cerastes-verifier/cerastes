#include <cerastes.h>
#include <stddef.h>
static int slot;
constexpr int *CP = &slot;
int *where()
    CERASTES_ENSURES(r, r == CP);
