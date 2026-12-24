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
void tree_dispose(struct tree *t) CERASTES_REQUIRES(L(t)) {
  if (t != NULL) { tree_dispose(t->left); tree_dispose(t->right); free(t); }
}

// W the freed node is read through the link
int a5a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  int v = 0;
  if (n->next != NULL && n->next->next == NULL) { free(n->next); v = n->next->value; }
  free(n);
  return v;
}
// W the freed node's link is read
int a5b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  int v = 0;
  if (n->next != NULL && n->next->next != NULL) { struct node *r = n->next->next; free(n->next); v = n->next->next == r; nodes_dispose(r); }
  free(n);
  return v;
}
// W dangling link handed over
void a5c(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) {
  if (t->left != NULL && t->left->left == NULL && t->left->right == NULL) { free(t->left); }
  tree_dispose(t);
}
// W the children of the freed one are lost
void a5d(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { free(t->left); t->left = NULL; }
}
// W one child is lost
void a5e(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->left->right == NULL) { free(t->left); t->left = NULL; }
}
// OK the child takes its parent's place
void a5f(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL && t->left->right == NULL) { struct tree *k = t->left->left; free(t->left); t->left = k; }
}
// W double free through the chain
void a5g(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) {
  if (t->left != NULL && t->left->right == NULL && t->left->left == NULL) { free(t->left); free(t->left); t->left = NULL; }
  tree_dispose(t);
}
// W the root is freed, then the chain read
int a5h(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  struct node *m = n->next; free(n); int v = n->next->value; nodes_dispose(m); return v;
}
// W the holder's head is freed and handed back
void a5i(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next == NULL) { free(s->head); }
}
// OK pop through the holder
void a5j(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL) { struct node *r = s->head->next; free(s->head); s->head = r; }
}
// W pop that loses the rest
void a5k(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL) { free(s->head); s->head = NULL; }
}
// W the holder is freed, its head read
int a5l(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s) && s->head != NULL) {
  struct node *h = s->head; free(s); int v = s->head->value; nodes_dispose(h); return v;
}
// OK free in a comma
void a5m(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next == NULL) { free(n->next), n->next = NULL; }
}
// W free in a comma, then read
void a5n(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next == NULL) { free(n->next), n->next->value = 1, n->next = NULL; }
}
