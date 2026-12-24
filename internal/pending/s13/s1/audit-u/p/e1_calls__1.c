#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
void tree_dispose(struct tree *t) CERASTES_REQUIRES(L(t)) {
  if (t != NULL) { tree_dispose(t->left); tree_dispose(t->right); free(t); }
}
struct tree *tree_map(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(r)) {
  return t;
}

// W then hand over the whole
void e1c(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) {
  if (t->left != NULL) { t->left->value = 1; tree_dispose(t->left); }
  tree_dispose(t);
}
// OK store the result, then a chain
void e1d(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->left->right != NULL) { t->left->right->value = 1; }
  t->left = tree_map(t->left);
  if (t->left != NULL) { t->left->value = 2; CERASTES_CHECK(t->left->value == 2); }
}
