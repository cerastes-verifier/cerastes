#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
struct node *mk(int v) CERASTES_ENSURES(r, cerastes_owns_block(r) && r->next == NULL);
void f(void)
{ struct node *a = mk(1); struct node *b = mk(2); struct node *c = mk(3);
  b->next = c; a->next = b;
  take(a);
  abort();
}
struct node *mk(int v) { struct node *n = malloc(sizeof *n); if (n == NULL) abort(); n->next = NULL; n->value = v; return n; }
