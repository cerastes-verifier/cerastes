#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n))
{
  struct node *h = s->head;
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) { struct node *x = h->next; free(h); h = x; }
  free(s);
  h = n->next;
  free(n);
  CERASTES_INVARIANT(h == NULL || cerastes_owns_block(h))
  while (h != NULL) { struct node *x = h->next; free(h); h = x; }
}
void caller(struct stack *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL)
{
  struct node *h = s->head;
  struct node *n = h->next;
  if (n == NULL) { abort(); }
  n->value = 1;
  both(s, n);
}
