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

// W cycle of two
void a3a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next == NULL) { n->next->next = n; }
}
// W self loop of the second
void a3b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next == NULL) { n->next->next = n->next; }
}
// W self loop of the third
void a3c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next != NULL && n->next->next->next == NULL) { n->next->next->next = n->next->next; }
}
// W the second node is lost
void a3d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { n->next = n->next->next; }
}
// OK the second node is freed
void a3e(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { struct node *m = n->next; n->next = n->next->next; free(m); }
}
// W the cycle handed over to a call
void a3f(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL && n->next->next == NULL) { n->next->next = n; }
  nodes_dispose(n);
}
// W the second handed over while the cycle stands, then the first
void a3g(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL && n->next->next == NULL) { n->next->next = n; nodes_dispose(n->next); } else { nodes_dispose(n); }
}
// OK swap of the first two nodes
struct node *a3h(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(r)) {
  if (n->next == NULL) { return n; }
  struct node *m = n->next;
  n->next = n->next->next;
  m->next = n;
  return m;
}
// W swap that keeps a wrong root
struct node *a3i(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(r)) {
  if (n->next == NULL) { return n; }
  struct node *m = n->next;
  n->next = n->next->next;
  m->next = n;
  return n;
}
