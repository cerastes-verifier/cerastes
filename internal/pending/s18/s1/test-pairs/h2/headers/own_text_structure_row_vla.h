#ifndef OWN_TEXT_STRUCTURE_ROW_VLA_H
#define OWN_TEXT_STRUCTURE_ROW_VLA_H
#include <cerastes.h>

void put(int n, int (*p)[n])
    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns_range(p, 1))
    CERASTES_ENSURES(cerastes_owns_range(p, 1));
#endif
