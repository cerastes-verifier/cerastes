#ifndef OWN_TEXT_STRUCTURE_BY_VALUE_PARAM_H
#define OWN_TEXT_STRUCTURE_BY_VALUE_PARAM_H
#include <cerastes.h>

struct widget;

int widget_take(struct widget v, int k)
    CERASTES_REQUIRES(0 <= k)
    CERASTES_ENSURES(r, r == k);
#endif
