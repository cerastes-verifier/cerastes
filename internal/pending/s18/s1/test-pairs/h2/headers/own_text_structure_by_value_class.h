#ifndef OWN_TEXT_STRUCTURE_BY_VALUE_CLASS_H
#define OWN_TEXT_STRUCTURE_BY_VALUE_CLASS_H
#include <cerastes.h>

struct widget;

int widget_take(widget v, int k)
    CERASTES_ENSURES(r, r == k);
#endif
