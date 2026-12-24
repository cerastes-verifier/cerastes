#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK? the head opened before the loop, then read in the loop through the holder
int n3a(struct stack *s, int k) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL && 0 <= k)
    CERASTES_ENSURES(r, cerastes_owns_block(s)) {
  int first = s->head->value;
  int v = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= k)
  CERASTES_DECREASES(k - i)
  while (i < k) { v = s->head->value; i = i + 1; }
  return v + (first > 0 ? 0 : 0);
}
