#ifndef OWN_TEXT_STRUCTURE_CLASS_H
#define OWN_TEXT_STRUCTURE_CLASS_H
#include <cerastes.h>

class widget;

void widget_set(widget *w)
    CERASTES_REQUIRES(cerastes_owns_block(w))
    CERASTES_ENSURES(cerastes_owns_block(w));
#endif
