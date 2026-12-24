#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

int node_get(struct node *p) CERASTES_REQUIRES(p != NULL && cerastes_reads(p->value)) CERASTES_ENSURES(r, cerastes_reads(p->value) && r == p->value) { return p->value; }
void node_set(struct node *p, int v) CERASTES_REQUIRES(p != NULL && cerastes_owns(p->value)) CERASTES_ENSURES(cerastes_owns(p->value) && p->value == v) { p->value = v; }
// OK a chain as the argument of a function that takes one member
int m1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  node_set(n->next, 4);
  CERASTES_CHECK(n->next->value == 4);
  return node_get(n->next);
}
// W a null link
int m1b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) { return node_get(n->next); }
// W the value changed by the callee
int m1c(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(r, L(n)) {
  if (n->next == NULL) { return 0; }
  n->next->value = 3;
  node_set(n->next, 4);
  CERASTES_CHECK(n->next->value == 3);
  return 0;
}
