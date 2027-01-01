#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

int walk(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(r, t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    t->right = NULL;
    t = t->left;
  }
  return 0;
}

int main(void)
{
  struct tree *t = NULL;
  return walk(t);
}
