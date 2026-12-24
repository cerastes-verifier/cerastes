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
void nodes_touch(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(L(n)) {
  if (n != NULL) { n->value = 0; }
}

// W m aliases n->next
void a4a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { m->value = 1; n->next->value = 2; CERASTES_CHECK(m->value == 1); }
}
// OK
void a4b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { m->value = 1; n->next->value = 2; CERASTES_CHECK(m->value == 2); }
}
// OK m closed when the chain opens it
void a4c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; CERASTES_CHECK(m->value == 2); }
}
// W m disposed of, then read through the chain
int a4d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; nodes_dispose(m); int v = n->next->value; free(n); return v; }
  free(n);
  return 0;
}
// W double dispose
void a4e(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next;
  if (m != NULL) { n->next->value = 2; nodes_dispose(m); }
  nodes_dispose(n);
}
// OK two subtrees of one tree are distinct
void a4f(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL) { t->left->value = 1; t->right->value = 2; CERASTES_CHECK(t->left->value == 1); }
}
// W
void a4g(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->right != NULL) { t->left->value = 1; t->right->value = 2; CERASTES_CHECK(t->left->value == 2); }
}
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
// OK two stacks
void a4k(struct stack *a, struct stack *b) CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b)) {
  a->head->value = 1; b->head->value = 2; CERASTES_CHECK(a->head->value == 1);
}
// W
void a4l(struct stack *a, struct stack *b) CERASTES_REQUIRES(cerastes_owns_block(a) && cerastes_owns_block(b) && a->head != NULL && b->head != NULL)
    CERASTES_ENSURES(cerastes_owns_block(a) && cerastes_owns_block(b)) {
  a->head->value = 1; b->head = a->head; b->head->value = 2;
}
// W the callee may change it
void a4m(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) {
    int x = n->next->value; nodes_touch(n);
    if (n->next != NULL) { CERASTES_CHECK(n->next->value == x); }
  }
}
// OK
void a4n(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { int x = n->next->value; n->value = 5; CERASTES_CHECK(n->next->value == x); }
}
