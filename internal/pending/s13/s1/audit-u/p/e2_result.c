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

struct node *nodes_map(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(r)) { return n; }
// W the result dropped while the old link stays
void e2a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { n->next->value = 1; struct node *x = nodes_map(n->next); if (x != NULL) { x->value = 3; } }
}
// W the result's link may be null
void e2b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { n->next->value = 1; n->next = nodes_map(n->next); n->next->value = 2; }
}
// OK stored, tested, read through the chain
void e2c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL && n->next->next != NULL) { n->next->next->value = 1; }
  n->next = nodes_map(n->next);
  if (n->next != NULL) { n->next->value = 2; CERASTES_CHECK(n->next->value == 2); }
}
// W handed over, then the whole
void e2d(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL) { n->next->value = 1; nodes_dispose(n->next); }
  nodes_dispose(n);
}
