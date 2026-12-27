#ifndef OWN_TEXT_STRUCTURE_GLOBAL_MEMBER_H
#define OWN_TEXT_STRUCTURE_GLOBAL_MEMBER_H
#include <cerastes.h>

struct widget;
struct handle {
  struct widget *in CERASTES_OWNING;
  int n;
};

extern struct handle *own_text_holder CERASTES_OWNING;

void holder_keep(void)
    CERASTES_REQUIRES(cerastes_owns(own_text_holder) && own_text_holder != nullptr)
    CERASTES_ENSURES(cerastes_owns(own_text_holder) && own_text_holder == cerastes_old(own_text_holder));
#endif
