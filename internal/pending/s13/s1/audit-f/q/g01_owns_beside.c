#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
void setv(struct node *n, int *p) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && cerastes_owns(*p)) CERASTES_ENSURES((n == NULL || cerastes_owns_block(n)) && cerastes_owns(*p)) { *p = 1; }
void f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
{ struct node *m = n->next; if (m == NULL) abort();
  int *q = &m->value; setv(n, q);
  abort();
}
