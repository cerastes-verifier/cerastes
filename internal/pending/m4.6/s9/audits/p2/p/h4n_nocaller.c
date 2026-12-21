#include <cerastes.h>
#include <stddef.h>
void tie(char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && !(*pp != cerastes_old(*pp)) && *pp == q);
