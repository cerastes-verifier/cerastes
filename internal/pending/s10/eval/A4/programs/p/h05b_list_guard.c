#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct node {
  struct node *next;
  int value;
};

CERASTES_PREDICATE bool nodes(struct node *n)
{
  return n == NULL || (cerastes_owns_block(n) && nodes(n->next));
}

struct node *one(void)
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->next = NULL;
  n->value = 1;
  CERASTES_FOLD(nodes(NULL));
  CERASTES_FOLD(nodes(n));
  return n;
}

void maybe_keep(struct node *n, int keep)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(keep == 0 || nodes(n))
{
  (void)n;
  (void)keep;
}

int main(void)
{
  struct node *n = one();
  maybe_keep(n, 0);
  return 0;
}
