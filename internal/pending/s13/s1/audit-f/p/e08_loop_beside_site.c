#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void f(struct stack *s, struct node *n) CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n))
  CERASTES_ENSURES(cerastes_owns_block(s))
{ struct node *h = s->head;
  struct node *m = n->next;
  if (m != NULL) { m->value = 1; }
  struct node *x = n;
  CERASTES_INVARIANT(x == NULL || cerastes_owns_block(x))
  while (x != NULL) { struct node *y = x->next; free(x); x = y; }
  (void)h;
}
