#ifndef OWN_TEXT_STRUCTURE_ROW_UNSIZED_H
#define OWN_TEXT_STRUCTURE_ROW_UNSIZED_H
#include <cerastes.h>

void put(int (*p)[], int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));
#endif
