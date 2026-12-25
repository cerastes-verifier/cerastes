#include <cerastes.h>
#include <stddef.h>
static int tab[3];
void bump(void)
    CERASTES_REQUIRES(cerastes_owns(tab))
    CERASTES_ENSURES(cerastes_owns(tab) && tab[1] == 1);
