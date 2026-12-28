#ifndef OWN_TEXT_ENUMERATION_MEMBER_H
#define OWN_TEXT_ENUMERATION_MEMBER_H
#include <cerastes.h>

enum e;
struct ops {
  void (*f)(enum e v);
};

void ops_set(struct ops *o)
    CERASTES_REQUIRES(cerastes_owns(o->f))
    CERASTES_ENSURES(cerastes_owns(o->f) && o->f != nullptr);
#endif
