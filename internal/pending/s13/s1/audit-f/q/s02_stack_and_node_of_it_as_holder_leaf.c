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
void pn(struct pair *p, struct node *n) CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(p) && cerastes_owns_block(n)) { (void)p; (void)n; }
void f(struct pair *p) CERASTES_REQUIRES(cerastes_owns_block(p) && p->a != NULL && p->b != NULL)
{ struct node *x = p->a; struct node *y = p->b; struct node *y2 = y->next; if (y2 == NULL) abort();
  x->value = 1; y2->value = 3;
  pn(p, y2); // second node of the second leaf
  abort();
}
void g(struct pair *p, struct node *n) CERASTES_REQUIRES(cerastes_owns_block(p) && cerastes_owns_block(n) && p->a != NULL)
{ struct node *x = p->a; struct node *x2 = x->next; if (x2 == NULL) abort();
  struct node *t = n->next; if (t == NULL) abort(); t->value = 1;
  if (x2->next != NULL) abort();
  x2->next = t; // t below p->a and below n
  pn(p, n);
  abort();
}
