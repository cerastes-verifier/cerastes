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
