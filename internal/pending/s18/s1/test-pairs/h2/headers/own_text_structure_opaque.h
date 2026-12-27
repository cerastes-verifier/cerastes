#ifndef OWN_TEXT_STRUCTURE_OPAQUE_H
#define OWN_TEXT_STRUCTURE_OPAQUE_H
#include <cerastes.h>

struct widget;

struct widget *widget_pick(struct widget *a, struct widget *b)
    CERASTES_ENSURES(r, r == a);

int widget_check(struct widget *a, struct widget *b)
    CERASTES_REQUIRES(a != nullptr && a == b)
    CERASTES_ENSURES(r, r == 1);
#endif
