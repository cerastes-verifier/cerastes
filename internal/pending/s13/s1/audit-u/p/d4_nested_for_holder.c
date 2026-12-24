#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK? a holder chain in the first clause of an inner loop: not opened (limit), permission
int d4a(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && 0 <= k) CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int c = 0;
  int j;
  int i;
  CERASTES_INVARIANT(0 <= j && j <= k && 0 <= c && c <= 1)
  CERASTES_DECREASES(k - j)
  for (j = 0; j < k; j++) {
    CERASTES_INVARIANT(0 <= c && c <= 1)
    CERASTES_DECREASES(i < 0 ? 0 : i)
    for (i = s->head->value; i > 0; i--) { c = 1; }
  }
  return c;
}
