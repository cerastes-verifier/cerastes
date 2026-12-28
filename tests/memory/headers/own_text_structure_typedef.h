#ifndef OWN_TEXT_STRUCTURE_TYPEDEF_H
#define OWN_TEXT_STRUCTURE_TYPEDEF_H
#include <cerastes.h>

struct widget;
typedef struct widget widget_t;

void widget_set(widget_t *w, int k)
    CERASTES_REQUIRES(cerastes_owns(*w) && 0 <= k)
    CERASTES_ENSURES(cerastes_owns(*w));
#endif
