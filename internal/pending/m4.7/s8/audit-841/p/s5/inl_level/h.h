#include <cerastes.h>
#include <stddef.h>
int get(void)
    CERASTES_ENSURES(r, r == __INCLUDE_LEVEL__);
