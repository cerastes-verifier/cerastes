#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
// OK recursion on a child after a chain was read
int b3e(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(t)) {
  if (t == NULL) { return 0; }
  int v = t->left != NULL ? t->left->value : 0;
  b3e(t->left);
  return v;
}
