#ifndef OWN_TEXT_STRUCTURE_RANGE_H
#define OWN_TEXT_STRUCTURE_RANGE_H
#include <cerastes.h>

struct widget;

void widget_clear(struct widget *v, int n)
    CERASTES_REQUIRES(n == 2 && cerastes_owns_range(v, n))
    CERASTES_ENSURES(cerastes_owns_range(v, n));
#endif
