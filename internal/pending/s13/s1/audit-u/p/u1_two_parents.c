#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W the left child put below the right one too
void u1a(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL && t->right->left == NULL) { t->right->left = t->left; }
}
