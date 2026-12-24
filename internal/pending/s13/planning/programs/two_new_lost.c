#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct node *node_new(int v)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->next == NULL)
{
  struct node *n = (struct node *)malloc(sizeof(struct node));
  if (n == NULL) { abort(); }
  n->next = NULL;
  n->value = v;
  return n;
}
struct node *two(void)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *a = node_new(1);
  struct node *b = node_new(2);
  struct node *c = node_new(3);
  a->next = b;
  c->next = NULL;
  return a;
}
