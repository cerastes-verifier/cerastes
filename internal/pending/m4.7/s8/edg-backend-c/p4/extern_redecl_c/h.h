#include <cerastes.h>
#include <stddef.h>
static int slot;
extern int slot;
int *where(void)
    CERASTES_ENSURES(r, r == &slot);
