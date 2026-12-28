#ifndef OWN_TEXT_STRUCTURE_LIVE_H
#define OWN_TEXT_STRUCTURE_LIVE_H
#include <cerastes.h>

struct widget;

void widget_seen(struct widget *w)
    CERASTES_REQUIRES(cerastes_live(w));
#endif
