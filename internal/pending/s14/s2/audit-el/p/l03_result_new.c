#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
struct node { CERASTES_OWNING struct node *next; int value; };
void touch(struct node *h)
    CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
    CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{ }
struct node *mk(int v)
    CERASTES_ENSURES(r, r == NULL || cerastes_owns_block(r))
{
  struct node *p = malloc(sizeof *p);
  if (p == NULL) { return NULL; }
  p->next = NULL; p->value = v;
  return p;
}
struct node *mk2(int v)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns_block(r))
{
  struct node *p = mk(v);
  if (p == NULL) { abort(); }
  return p;
}
