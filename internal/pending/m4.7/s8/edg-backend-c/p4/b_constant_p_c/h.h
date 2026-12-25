#include <cerastes.h>
#include <stddef.h>
unsigned long where(void)
    CERASTES_ENSURES(r, r == (__builtin_constant_p(sizeof(buf))) && r <= 4);
