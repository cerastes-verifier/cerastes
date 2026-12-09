#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct both {
  CERASTES_OWNING struct node *items;
  CERASTES_OWNING struct tree *root;
};

void both_release_empty(struct both *b)
    CERASTES_REQUIRES(cerastes_owns_block(b) && b->items == NULL && b->root == NULL)
{
  free(b);
}
