#include <cerastes.h>
#include <stddef.h>

int get(void)
    CERASTES_ENSURES(r, r == (int)sizeof(char[N]));  // <- here
