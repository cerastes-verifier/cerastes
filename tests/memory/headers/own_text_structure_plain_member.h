#ifndef OWN_TEXT_STRUCTURE_PLAIN_MEMBER_H
#define OWN_TEXT_STRUCTURE_PLAIN_MEMBER_H
#include <cerastes.h>

struct widget;
struct handle {
  struct widget *in;
};

void handle_keep(struct handle *h)
    CERASTES_REQUIRES(cerastes_owns(*h))
    CERASTES_ENSURES(cerastes_owns(*h));
#endif
