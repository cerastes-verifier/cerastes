#ifndef OWN_TEXT_STRUCTURE_MEMBER_DEEP_H
#define OWN_TEXT_STRUCTURE_MEMBER_DEEP_H
#include <cerastes.h>

struct widget;
struct mid {
  struct widget *in CERASTES_OWNING;
};
struct handle {
  struct mid *mid CERASTES_OWNING;
};

void handle_set(struct handle *h, int k)
    CERASTES_REQUIRES(cerastes_owns(*h) && 0 <= k && h->mid != nullptr && h->mid->in != nullptr)
    CERASTES_ENSURES(cerastes_owns(*h) && h->mid == cerastes_old(h->mid) && h->mid->in == cerastes_old(h->mid->in));
#endif
