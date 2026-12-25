#include <cerastes.h>
#include <stddef.h>
static char buf[3];
unsigned long where(void)
    CERASTES_ENSURES(r, r == sizeof(sizeof(buf) + 0));
