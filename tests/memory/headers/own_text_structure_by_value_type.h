#ifndef OWN_TEXT_STRUCTURE_BY_VALUE_TYPE_H
#define OWN_TEXT_STRUCTURE_BY_VALUE_TYPE_H
#include <cerastes.h>

struct widget;

typedef int widget_take_fn(struct widget v, int k)
    CERASTES_REQUIRES(0 <= k)
    CERASTES_ENSURES(r, r == k);

widget_take_fn *widget_taker(void)
    CERASTES_ENSURES(r, r != nullptr);
#endif
