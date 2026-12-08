// expect: verified
// expect: native-ok
// mode: c23, c++20
// The list is owned: the node may point to it.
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
    CERASTES_REQUIRES(m == NULL || cerastes_owns_block(m))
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
