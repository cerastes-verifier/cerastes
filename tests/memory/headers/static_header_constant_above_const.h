#include <cerastes.h>
#include <stddef.h>

int measure(void)
    CERASTES_ENSURES(r, r == limit);  // <- here
