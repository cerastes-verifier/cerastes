#include <cerastes.h>
#include <stddef.h>
int *where(void)
    CERASTES_ENSURES(r, r == &Q::slot);
