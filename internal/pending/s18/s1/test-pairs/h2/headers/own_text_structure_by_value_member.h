#ifndef OWN_TEXT_STRUCTURE_BY_VALUE_MEMBER_H
#define OWN_TEXT_STRUCTURE_BY_VALUE_MEMBER_H
#include <cerastes.h>

struct widget;
struct widget_ops {
  struct widget (*make)(int k);
};

void ops_fill(struct widget_ops *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o) && o->make != nullptr);
#endif
