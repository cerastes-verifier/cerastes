// expect: error permission @ L38
// mode: c23, c++20
// `list_push` returns the new node without folding it into the list the `ensures` promises.
// Derived from lists_nodes.c.
// tag::source[]
#include <cerastes.h>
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

struct node *list_new(void)
    CERASTES_ENSURES(r, nodes(r) && r == NULL)
{
  CERASTES_FOLD(nodes(NULL));
  return NULL;
}

struct node *list_push(struct node *n, int value)
    CERASTES_REQUIRES(nodes(n))
    CERASTES_ENSURES(r, nodes(r))
{
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) {
    abort();
  }
  m->next = n;
  m->value = value;
  return m;
}

void list_free_empty(struct node *n)
    CERASTES_REQUIRES(nodes(n) && n == NULL)
{
  CERASTES_UNFOLD(nodes(n));
  (void)n;
}

int main(void)
{
  struct node *l = list_new();
  list_free_empty(l);
  return 0;
}
// end::source[]
