// probe g04_reference
#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n);

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

void keep_ref(struct node *&r)
    CERASTES_REQUIRES(cerastes_owns(r) && nodes(r))
    CERASTES_ENSURES(cerastes_owns(r) && nodes(r))
{
  CERASTES_CHECK(1 == 0); // WRONG check (or refused)
}

void keep_ptr_ref(struct node **&n)
    CERASTES_REQUIRES(cerastes_owns(*n) && nodes(*n))
    CERASTES_ENSURES(cerastes_owns(*n) && nodes(*n))
{
  CERASTES_CHECK(1 == 0); // WRONG check (or refused)
}
