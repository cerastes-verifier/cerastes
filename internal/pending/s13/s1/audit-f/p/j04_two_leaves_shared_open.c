#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
struct pair { CERASTES_OWNING struct node *a; CERASTES_OWNING struct node *b; };
void tp(struct pair *p) CERASTES_REQUIRES(cerastes_owns_block(p)) CERASTES_ENSURES(cerastes_owns_block(p)) { (void)p; }
void f(struct pair *p) CERASTES_REQUIRES(cerastes_owns_block(p) && p->a != NULL && p->b != NULL)
{ struct node *x = p->a; struct node *y = p->b;
  struct node *x2 = x->next; if (x2 == NULL) abort();
  if (x2->next != NULL) abort();
  y->value = 1; x2->next = y; // y owned twice: under x2 and p->b
  tp(p);
  abort();
}
