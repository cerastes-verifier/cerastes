#include <cerastes.h>
#include <stddef.h>

int length(void)
    CERASTES_ENSURES(r, r == (int)sizeof(__typeof__(buffer)));  // <- here
