// probe o04: a user predicate over a node type, the cell an `owning` member
#include <cerastes.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

struct oholder {
  CERASTES_OWNING struct node *head;
  int tag;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void keep(struct node **n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  (void)n;
}

void user(struct oholder *h)
    CERASTES_REQUIRES(cerastes_owns_block(h))
    CERASTES_ENSURES(cerastes_owns_block(h))
{
  keep(&h->head);
  CERASTES_CHECK(1 == 0); // WRONG check (or refused: an owning member)
}
