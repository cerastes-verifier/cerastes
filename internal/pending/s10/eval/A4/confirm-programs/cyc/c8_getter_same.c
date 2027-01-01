#include <cerastes.h>
#include <limits.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

CERASTES_PURE int bad(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, r == 7)
{
  return cerastes_unfolding(nodes(n), n == NULL ? 0 : bad(n->next));
}

CERASTES_PURE int bad2(struct node *n)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, r == 7)
{
  return bad2(n);
}

int main(void)
{
  return 0;
}
