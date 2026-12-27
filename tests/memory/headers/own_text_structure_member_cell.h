#ifndef OWN_TEXT_STRUCTURE_MEMBER_CELL_H
#define OWN_TEXT_STRUCTURE_MEMBER_CELL_H
#include <cerastes.h>

struct widget;
struct node {
  struct widget *payload;
};

void node_clear(struct node *n)
    CERASTES_REQUIRES(cerastes_owns(n->payload))
    CERASTES_ENSURES(cerastes_owns(n->payload));
#endif
