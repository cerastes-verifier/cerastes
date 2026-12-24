#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void f(struct node *a, struct node *b)
 CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b)) && a != NULL && b != NULL)
{ struct node *x = a->next; struct node *y = b->next; if (x == NULL || y == NULL) abort();
  x->value = 1; y->value = 1;
  two(a, b);
  CERASTES_CHECK(0);
  abort();
}
