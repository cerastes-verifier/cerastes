#ifndef OWN_TEXT_STRUCTURE_PREDICATE_H
#define OWN_TEXT_STRUCTURE_PREDICATE_H
#include <cerastes.h>

struct widget;

CERASTES_PREDICATE bool has_widget(struct widget *w)
{
  return cerastes_owns_block(w);
}

void widget_set(struct widget *w)
    CERASTES_REQUIRES(has_widget(w))
    CERASTES_ENSURES(has_widget(w));
#endif
