#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W the recursion on the whole tree after a child was written through its link
void t1a(struct tree *t) CERASTES_REQUIRES(L(t)) CERASTES_ENSURES(L(t)) {
  if (t != NULL && t->left != NULL) { t->left->value = 0; t1a(t); }
}
