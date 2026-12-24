#include <cerastes.h>
#include <stdlib.h>
struct node { CERASTES_OWNING struct node *next; int value; };
struct stack { CERASTES_OWNING struct node *head; };
void take(struct node *n) CERASTES_REQUIRES(n == NULL || cerastes_owns_block(n)) CERASTES_ENSURES(n == NULL || cerastes_owns_block(n)) { (void)n; }
void both(struct stack *s, struct node *n)
    CERASTES_REQUIRES(cerastes_owns_block(s) && cerastes_owns_block(n)) CERASTES_ENSURES(cerastes_owns_block(s) && cerastes_owns_block(n)) { (void)s; (void)n; }
void two(struct node *a, struct node *b)
    CERASTES_REQUIRES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) CERASTES_ENSURES((a == NULL || cerastes_owns_block(a)) && (b == NULL || cerastes_owns_block(b))) { (void)a; (void)b; }
int f(struct node *n, int rounds) CERASTES_REQUIRES((n == NULL || cerastes_owns_block(n)) && 0 <= rounds)
  CERASTES_ENSURES(r, n == NULL || cerastes_owns_block(n))
{ int i = 0;
  CERASTES_INVARIANT(n == NULL || cerastes_owns_block(n))
  CERASTES_INVARIANT(0 <= i && i <= rounds)
  CERASTES_DECREASES(rounds - i)
  while (i < rounds) {
    if (n != NULL) { struct node *m = n->next; if (m != NULL) { struct node *k = m->next;
      if (k != NULL) { k->value = i; if (i == 2) { m->next = NULL; return 1; } if (i == 3) break; if (i == 4) { i++; continue; } } } }
    i++;
  }
  return 0;
}
