#ifndef OWN_TEXT_STRUCTURE_CONTRACT_TYPE_H
#define OWN_TEXT_STRUCTURE_CONTRACT_TYPE_H
#include <cerastes.h>

struct widget;

typedef void widget_fn(struct widget *w)
    CERASTES_REQUIRES(cerastes_owns_block(w))
    CERASTES_ENSURES(cerastes_owns_block(w));

widget_fn *widget_setter(void)
    CERASTES_ENSURES(r, r != nullptr);
#endif
