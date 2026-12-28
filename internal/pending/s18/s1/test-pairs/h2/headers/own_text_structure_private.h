#ifndef OWN_TEXT_STRUCTURE_PRIVATE_H
#define OWN_TEXT_STRUCTURE_PRIVATE_H
#include <cerastes.h>

struct widget;

void widget_set(struct widget *w, int k)
    CERASTES_REQUIRES(cerastes_owns(*w) && 0 <= k)
    CERASTES_ENSURES(cerastes_owns(*w));
#endif
