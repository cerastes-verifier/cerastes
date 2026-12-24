#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W both links to one node
void a4h(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right == NULL) { t->left->value = 1; t->right = t->left; t->right->value = 2; }
}
// W two levels, one node
void a4i(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL && t->left->right != NULL && t->right->left == NULL) { t->right->left = t->left->right; t->right->left->value = 3; }
}
// OK moved over
void a4j(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL && t->left->right != NULL && t->right->left == NULL) { t->right->left = t->left->right; t->left->right = NULL; t->right->left->value = 3; }
}
