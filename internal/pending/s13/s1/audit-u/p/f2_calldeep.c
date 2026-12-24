#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
void nodes_dispose(struct node *n) CERASTES_REQUIRES(L(n)) {
  if (n != NULL) { nodes_dispose(n->next); free(n); }
}

// W the tail handed over by itself, then again within the list
void f2a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL && n->next->next != NULL) { n->next->next->value = 1; struct node *k = n->next->next; nodes_dispose(k); }
  nodes_dispose(n);
}
// OK
void f2b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL && n->next->next != NULL) { n->next->next->value = 1; struct node *k = n->next->next; n->next->next = NULL; nodes_dispose(k); }
  nodes_dispose(n);
}
// OK a tree, two levels on both sides
void f2c(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; }
  if (t->right != NULL) { t->right->value = 2; }
}
// W the right one replaced
void f2d(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; }
  if (t->right != NULL) { t->right->value = 2; t->right = NULL; }
}
