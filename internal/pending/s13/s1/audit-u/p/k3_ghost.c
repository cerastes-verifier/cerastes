#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// OK a ghost local reads through a chain
void k3a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) {
    CERASTES_GHOST(int g = n->next->value);
    n->value = 3;
    CERASTES_CHECK(n->next->value == g);
  }
}
// W
void k3b(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL) CERASTES_ENSURES(L(n)) {
  if (n->next != NULL) {
    CERASTES_GHOST(int g = n->next->value);
    n->next->value = 3;
    CERASTES_CHECK(n->next->value == g);
  }
}
