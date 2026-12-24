#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
void nodes_touch(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(L(n)) {
  if (n != NULL) { n->value = 0; }
}
int nodes_len(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(n) && 0 <= r && r <= 1000) {
  return n == NULL ? 0 : 1;
}
struct node *nodes_push(struct node *n, int v) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r) && r != NULL) {
  struct node *m = (struct node *)malloc(sizeof(struct node));
  if (m == NULL) { abort(); }
  m->next = n; m->value = v; return m;
}
void tree_dispose(struct tree *t) CERASTES_REQUIRES(L(t)) {
  if (t != NULL) { tree_dispose(t->left); tree_dispose(t->right); free(t); }
}
struct tree *tree_map(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(r, L(r)) {
  return t;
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
// W the result's link may be null
void e1e(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; t->left = tree_map(t->left); t->left->value = 2; }
}
// W the result dropped: the old child is still linked
void e1f(struct tree *t) CERASTES_REQUIRES(L(t) && t != NULL) CERASTES_ENSURES(L(t)) {
  if (t->left != NULL) { t->left->value = 1; struct tree *x = tree_map(t->left); if (x != NULL) { x->value = 3; } }
}
// OK a chain read again after the call gave the list back
int e1g(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  int v = 0;
  if (n->next != NULL) { struct node *m = n->next; m->value = 1; nodes_touch(m); v = n->next->value; }
  return v;
}
// OK two declarators, the chain before and after the call
int e1h(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL && n->next != NULL) CERASTES_ENSURES(r, L(n)) {
  int a = n->next->value;
  int b = nodes_len(n);
  return a > b;
}
// OK push on the holder's list, then the chain
void e1i(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  s->head = nodes_push(s->head, 3);
  s->head->value = 4;
  if (s->head->next != NULL) { s->head->next->value = 5; }
  s->head = nodes_push(s->head, 3);
}
// W the list pushed on is lost
void e1j(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL) { s->head->value = 4; }
  s->head = nodes_push(NULL, 3);
}
// OK the opened holder handed to a call that takes the holder
void e1k_take(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) { s->head = nodes_push(s->head, 1); }
// OK
void e1k(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next != NULL) { s->head->next->value = 4; }
  e1k_take(s);
  if (s->head != NULL) { s->head->value = 1; }
}
// W the open second node cut, then the holder handed over
void e1l(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next != NULL) { s->head->next->value = 4; s->head->next = NULL; }
  e1k_take(s);
}
// W the open second node cut after the call
void e1m(struct stack *s) CERASTES_REQUIRES(cerastes_owns_block(s)) CERASTES_ENSURES(cerastes_owns_block(s)) {
  if (s->head != NULL && s->head->next != NULL) { s->head->next->value = 4; }
  e1k_take(s);
  if (s->head != NULL) { s->head->next = NULL; }
}
