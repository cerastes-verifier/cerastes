#ifndef OWN_TEXT_STRUCTURE_OWNING_PARAM_H
#define OWN_TEXT_STRUCTURE_OWNING_PARAM_H
#include <cerastes.h>

struct widget;

void widget_drop(struct widget *w CERASTES_OWNING);
#endif
