#ifndef OWN_TEXT_STRUCTURE_PREDICATE_MEMBER_H
#define OWN_TEXT_STRUCTURE_PREDICATE_MEMBER_H
#include <cerastes.h>

struct widget;
struct wrap {
  struct widget *in;
};

CERASTES_PREDICATE bool has_widget(struct widget *w)
{
  return cerastes_owns_block(w);
}

CERASTES_PREDICATE bool has_inner(struct wrap *w)
{
  return cerastes_owns_block(w) && has_widget(w->in);
}

void wrap_set(struct wrap *w)
    CERASTES_REQUIRES(has_inner(w))
    CERASTES_ENSURES(has_inner(w));
#endif
