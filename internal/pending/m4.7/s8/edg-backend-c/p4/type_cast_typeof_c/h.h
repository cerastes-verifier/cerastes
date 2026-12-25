#include <cerastes.h>
#include <stddef.h>
unsigned long where(void)
    CERASTES_ENSURES(r, r == (unsigned long)(__typeof__(buf[0]))0);
