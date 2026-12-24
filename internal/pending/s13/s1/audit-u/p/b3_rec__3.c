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
