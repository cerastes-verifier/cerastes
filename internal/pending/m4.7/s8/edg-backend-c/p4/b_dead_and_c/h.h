#include <cerastes.h>
#include <stddef.h>
unsigned long where(void)
    CERASTES_ENSURES(r, r == (0 && &buf[0] != 0) && r <= 4);
