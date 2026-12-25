#include <cerastes.h>
#include <stddef.h>
unsigned long where(void)
    CERASTES_ENSURES(r, r == (1 ? 1 : sizeof(buf)) && r <= 4);
