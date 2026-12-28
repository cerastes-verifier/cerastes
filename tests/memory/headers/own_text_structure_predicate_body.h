#ifndef OWN_TEXT_STRUCTURE_PREDICATE_BODY_H
#define OWN_TEXT_STRUCTURE_PREDICATE_BODY_H
#include <cerastes.h>

struct widget;

CERASTES_PREDICATE bool has_widget(struct widget *w)
{
  return cerastes_owns_block(w);
}
#endif
