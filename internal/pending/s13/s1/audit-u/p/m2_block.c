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

void node_free(struct node *p) CERASTES_REQUIRES(cerastes_owns_block(p)) { nodes_dispose(p->next); free(p); }
// OK? a link handed over to a function that takes the block
void m2a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { struct node *m = n->next; n->next->value = 1; node_free(m); n->next = NULL; }
}
// W handed over twice
void m2b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) {
  if (n->next != NULL) { struct node *m = n->next; n->next->value = 1; node_free(m); }
  nodes_dispose(n);
}
