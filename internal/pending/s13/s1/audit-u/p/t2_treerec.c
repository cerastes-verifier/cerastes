#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W the same, only read
int t2a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(t)) {
  int v = 0;
  if (t != NULL && t->left != NULL) { v = t->left->value; t2a(t); }
  return v;
}
