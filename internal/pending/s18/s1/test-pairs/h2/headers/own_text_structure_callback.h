#ifndef OWN_TEXT_STRUCTURE_CALLBACK_H
#define OWN_TEXT_STRUCTURE_CALLBACK_H
#include <cerastes.h>

struct node;
typedef void node_fn(struct node *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n));

struct node {
  int value;
  node_fn *visit;
};

static inline void node_run(struct node *n)
    CERASTES_REQUIRES(cerastes_owns(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && n->visit == cerastes_old(n->visit))
{
  n->value = 1;
}
#endif
