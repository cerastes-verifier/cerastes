#include <cerastes.h>
#include <stdlib.h>
#include <stdbool.h>
#define L(x) (x == NULL || cerastes_owns_block(x))
struct node { CERASTES_OWNING struct node *next; int value; };
struct tree { CERASTES_OWNING struct tree *left; CERASTES_OWNING struct tree *right; int value; };
struct stack { CERASTES_OWNING struct node *head; };
struct plant { CERASTES_OWNING struct tree *root; };

// W one past the node
int h1a(struct node *n) CERASTES_REQUIRES(L(n) && n != NULL && n->value == 0) CERASTES_ENSURES(r, L(n)) { return n->next[1].value; }
