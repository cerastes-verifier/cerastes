#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK the first clause reads through a holder
int d3a(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  int i;
  CERASTES_INVARIANT(0 <= c && c <= 1)
  CERASTES_DECREASES(i < 0 ? 0 : i)
  for (i = s->head->value; i > 0; i--) { c = 1; }
  return c;
}
// OK a declaration in the first clause
int d3b(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= c && c <= 1 && i <= 3)
  CERASTES_DECREASES(3 - i)
  for (int lim = s->head->value > 0 ? 1 : 2; i < 3; i++) { c = lim > 1; }
  return c;
}
// OK a node chain in the first clause of a loop over the list
int d3c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL && n->next != NULL) {
  int c = 0;
  CERASTES_INVARIANT(L(n) && 0 <= c && c <= 1)
  for (c = n->next->value == 1; n != NULL; ) { struct node *q = n->next; free(n); n = q; }
  return c;
}
