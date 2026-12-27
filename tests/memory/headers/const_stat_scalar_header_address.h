#include <cerastes.h>
#include <stddef.h>

static const int limit = 4;

int above(const int *p)
    CERASTES_REQUIRES(p == &limit)  // <- here
    CERASTES_ENSURES(r, r == 0);
