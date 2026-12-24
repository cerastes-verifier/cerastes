#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK? the local's list held by the invariant
int n5a(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  struct node *h = s->head;
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT(L(h) && h != NULL && 0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) { v = h->value; i = i + 1; }
  return v;
}
