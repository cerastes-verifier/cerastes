#include <cerastes.h>
#include <stddef.h>
unsigned long where(void)
    CERASTES_ENSURES(r, r == (__builtin_types_compatible_p(__typeof__(buf), char[1])) && r <= 4);
