#include <cerastes.h>
#include <stdlib.h>

struct node {
  CERASTES_OWNING struct node *next;
  int value;
};

struct two {
  CERASTES_OWNING struct node *a;
  int count;
  CERASTES_OWNING struct node *b;
};

void two_release_empty(struct two *t)
    CERASTES_REQUIRES(cerastes_owns_block(t) && t->a == NULL && t->b == NULL)
{
  free(t);
}
