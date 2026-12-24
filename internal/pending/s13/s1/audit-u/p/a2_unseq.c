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

// W unsequenced (C) or wrong target
void a2a(struct node *n, struct node *m) CERASTES_REQUIRES(L(n) && n != NULL && L(m) && m != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next == NULL) { m->value = 0; n->next = m; n->next->value = (n->next = NULL, 1); }  else { nodes_dispose(m); }
}
