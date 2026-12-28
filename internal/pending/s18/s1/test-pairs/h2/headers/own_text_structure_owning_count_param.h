#ifndef OWN_TEXT_STRUCTURE_OWNING_COUNT_PARAM_H
#define OWN_TEXT_STRUCTURE_OWNING_COUNT_PARAM_H
#include <cerastes.h>

struct widget;

void widget_drop_all(int n, struct widget *v CERASTES_OWNING_N(n))
    CERASTES_REQUIRES(n == 2);
#endif
