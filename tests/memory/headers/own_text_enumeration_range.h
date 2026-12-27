#ifndef OWN_TEXT_ENUMERATION_RANGE_H
#define OWN_TEXT_ENUMERATION_RANGE_H
#include <cerastes.h>

enum e;

void mode_first(enum e *p, int n)
    CERASTES_REQUIRES(n == 1 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));
#endif
