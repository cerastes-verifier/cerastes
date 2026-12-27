#ifndef OWN_TEXT_STRUCTURE_ROW_NESTED_H
#define OWN_TEXT_STRUCTURE_ROW_NESTED_H
#include <cerastes.h>

void put(int (*p)[][3], int n)
    CERASTES_REQUIRES(0 <= n && n <= 100 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));
#endif
