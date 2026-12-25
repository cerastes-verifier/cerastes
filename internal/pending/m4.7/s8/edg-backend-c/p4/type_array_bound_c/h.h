#include <cerastes.h>
#include <stddef.h>
unsigned long where(void)
    CERASTES_ENSURES(r, r == sizeof(char[sizeof(buf)]));
