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

// W old next lost
void a1w(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  n->next = m, n->next->value = 1;
}
// OK? (limit: the chain is read before the store)
void a1b(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL) { n->next = m, n->next->value = 1; } else { nodes_dispose(m); }
}
// OK m opened by a local first
void a1c(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL) { m->value = 0; n->next = m, n->next->value = 1; CERASTES_CHECK(m->value == 1); } else { nodes_dispose(m); }
}
// W wrong value after the store
void a1d(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL) { m->value = 0; n->next = m, n->next->value = 1; CERASTES_CHECK(m->value == 0); } else { nodes_dispose(m); }
}
// W old second node kept open and lost
void a1e(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { m->value = 0; n->next = m, n->next->value = 1; } else { nodes_dispose(m); }
}
// W old second node's value read through the new link
void a1f(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) {
  if (n->next != NULL) {
    struct node *o = n->next;
    o->value = 3; m->value = 4;
    n->next = m, n->next->value = 1;
    CERASTES_CHECK(o->value == 1);
    nodes_dispose(o);
  } else { nodes_dispose(m); }
  nodes_dispose(n);
}
// OK the same, right
void a1g(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) {
  if (n->next != NULL) {
    struct node *o = n->next;
    o->value = 3; m->value = 4;
    n->next = m, n->next->value = 1;
    CERASTES_CHECK(o->value == 3);
    nodes_dispose(o);
  } else { nodes_dispose(m); }
  nodes_dispose(n);
}
