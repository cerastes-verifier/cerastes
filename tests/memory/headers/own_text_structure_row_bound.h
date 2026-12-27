#ifndef OWN_TEXT_STRUCTURE_ROW_BOUND_H
#define OWN_TEXT_STRUCTURE_ROW_BOUND_H
#include <cerastes.h>

void put(int (*p)[5], int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));
#endif
