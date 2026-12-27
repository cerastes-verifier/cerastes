#ifndef OWN_TEXT_STRUCTURE_MEMBER_H
#define OWN_TEXT_STRUCTURE_MEMBER_H
#include <cerastes.h>

struct widget;
struct handle {
  struct widget *in CERASTES_OWNING;
};

void handle_set(struct handle *h, int k)
    CERASTES_REQUIRES(cerastes_owns(*h) && 0 <= k && h->in != nullptr)
    CERASTES_ENSURES(cerastes_owns(*h) && h->in == cerastes_old(h->in));
#endif
