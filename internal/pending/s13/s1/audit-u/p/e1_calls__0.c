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
// OK dispose of a child after a chain was read
void e1a(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  int v = 0;
  if (t->left != NULL) { v = t->left->value; }
  tree_dispose(t->left);
  t->left = NULL;
  t->value = v;
}
// W then read through the dangling link
int e1b(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) {
  int v = 0;
  if (t->left != NULL) { t->left->value = 1; tree_dispose(t->left); v = t->left->value; }
  tree_dispose(t->right); free(t);
  return v;
}
