#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
int f(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n))
{ int seen = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  while (n != NULL) {
    struct node *m = n->next;
    if (m != NULL) {
      struct node *k = m->next;
      if (k != NULL) { k->value = 0; }
      int j = 0;
      CERASTES_INVARIANT(m == NULL || cerastes_owns_block(m))
      CERASTES_INVARIANT(0 <= j && j <= 4)
      CERASTES_DECREASES(4 - j)
      while (j < 4) { if (m != NULL) { m->value = j; struct node *z = m->next; if (z != NULL) { z->value = 1; if (j == 2) break; } } j++; }
    }
    free(n);
    n = m;
  }
  return seen;
}
