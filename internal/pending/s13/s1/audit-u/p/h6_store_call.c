#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };
int nodes_len(struct node *n) CERASTES_REQUIRES(L(n)) CERASTES_ENSURES(r, L(n) && 0 <= r && r <= 1000) {
  return n == NULL ? 0 : 1;
}

// OK? a call stored through a chain
void h6a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) { n->next->value = nodes_len(n->next); }
}
