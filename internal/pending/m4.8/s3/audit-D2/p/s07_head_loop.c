#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; int id; };
void dispose(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s))
{
  struct node *n = s->head;
  free(s);
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) { struct node *m = n->next; free(n); n = m; }
}
int c_ordinary_loop(struct node *h) CERASTES_REQUIRES(h == NULL || cerastes_owns_block(h))
{
  struct stack *s = (struct stack *)malloc(sizeof(struct stack));
  if (s == NULL) { exit(1); }
  s->head = h; s->id = 3;
  int i = 0; int k = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { if (s->head != NULL) { k = 1; } i = i + 1; }
  dispose(s);
  return k;
}
int d_ordinary_loop(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s))
{
  int i = 0; int k = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) { if (s->head != NULL) { k = 1; } i = i + 1; }
  return k;
}
