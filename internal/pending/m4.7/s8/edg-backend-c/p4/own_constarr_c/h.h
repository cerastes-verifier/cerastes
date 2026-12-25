#include <cerastes.h>
#include <stddef.h>
int get(void)
    CERASTES_ENSURES(r, r == N[0]);
