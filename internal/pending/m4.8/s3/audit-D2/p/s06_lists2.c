#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; int id; };
int b_cond(struct node *n, struct node *m, int c) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && (m == NULL || cerastes_owns_block(m))) CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && (m == NULL || cerastes_owns_block(m)))
{ if (n == NULL || m == NULL) { return 0; } return (c ? n : m)->value; }
int c_ordinary_loop(void)
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { return 0; }
  s->head = NULL; s->id = 3;
  int i = 0; int k = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { if (s->head != NULL) { k = 1; } i = i + 1; }
  free(s);
  return k;
}
int d_walk_unguarded(struct node *h) CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h)) CERASTES_ENSURES(h == NULL || cerastes_owns_block(h))
{
  struct node *p = h; int last = 0;
  CERASTES_INVARIANT(p == NULL || cerastes_owns_block(p))
  for (; p != NULL; p = p->next, last = p != NULL ? p->value : 0) { last = 1; }
  return last;
}
