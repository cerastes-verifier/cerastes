#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
struct tree *tree_map(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(r)) {
  return t;
}

// W the result's link may be null
void e1e(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; t->left = tree_map(t->left); t->left->value = 2; }
}
// W the result dropped: the old child is still linked
void e1f(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; struct tree *x = tree_map(t->left); if (x != NULL) { x->value = 3; } }
}
