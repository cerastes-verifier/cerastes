#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
int f(struct node *n) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && n != NULL)
  CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{ struct node *a = malloc(sizeof *a); if (a == NULL) return 0;
  struct node *b = malloc(sizeof *b); if (b == NULL) return 0; // leaks a
  a->next = b; b->next = n->next; a->value = 1; b->value = 2; n->next = a;
  return 1;
}
