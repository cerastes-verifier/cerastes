#include <cerastes.h>
#include <stddef.h>
int *where()
    CERASTES_ENSURES(r, r == CP);
