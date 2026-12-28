#ifndef OWN_TEXT_STRUCTURE_OUT_POINTER_H
#define OWN_TEXT_STRUCTURE_OUT_POINTER_H
#include <cerastes.h>

struct widget;

int widget_open(struct widget **out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out));
#endif
