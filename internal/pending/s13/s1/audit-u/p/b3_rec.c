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

// W the recursion on the whole tree
void b3a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t != NULL && t->left != NULL && t->left->right != NULL) { t->left->right->value = 0; b3a(t); }
}
// W the same, read only
int b3b(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(t)) {
  int v = 0;
  if (t != NULL && t->left != NULL && t->left->right != NULL) { v = t->left->right->value; b3b(t); }
  return v;
}
// W t->left made the parent of t, then the recursion on it
void b3c(struct tree *t) CERASTES_REQUIRES(L(t)) {
  if (t != NULL) {
    if (t->left != NULL) {
      struct tree *l = t->left;
      t->left = t->left->left;
      l->left = t;
      b3c(l);
    } else { tree_dispose(t); }
  }
}
// OK recursion on a grandchild that the chain opened the way to
void b3d(struct tree *t) CERASTES_REQUIRES(L(t)) {
  if (t != NULL) {
    if (t->left != NULL) {
      struct tree *g = t->left->right;
      t->left->right = NULL;
      b3d(g);
      tree_dispose(t);
    } else { tree_dispose(t); }
  }
}
// OK recursion on a child after a chain was read
int b3e(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(t)) {
  if (t == NULL) { return 0; }
  int v = t->left != NULL ? t->left->value : 0;
  b3e(t->left);
  return v;
}
// W recursion on a child after a grandchild was written (false alarm allowed)
void b3f(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t == NULL) { return; }
  if (t->left != NULL && t->left->right != NULL) { t->left->right->value = 7; }
  b3f(t->left);
}
