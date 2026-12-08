// expect: error permission @ L32
// mode: c23, c++20
// A store into an owning member of a pointer that is neither a block the function holds nor a list it holds.
// tag::source[]
#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

void nodes_dispose(struct node *n)
    CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *next = n->next;
    free(n);
    n = next;
  }
}

void link_node(struct node *m)
    CERASTES_REQUIRES(cerastes_live(m))
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) {
    abort();
  }
  n->value = 0;
  n->next = m;
  nodes_dispose(n);
}
// end::source[]
