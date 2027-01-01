#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *leaf(struct tree *l, struct tree *r0)
    CERASTES_REQUIRES((l == NULL || cerastes_owns_block(l)) && (r0 == NULL || cerastes_owns_block(r0)))
    CERASTES_ENSURES(r, (r == NULL || cerastes_owns_block(r)) && r != NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = l;
  t->right = r0;
  t->value = 1;
  return t;
}

void dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_DECREASES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    dispose(t->left);
    dispose(t->right);
    free(t);
  }
}

void walk(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
    CERASTES_ENSURES(t == NULL || cerastes_owns_block(t))
{
  CERASTES_INVARIANT(t == NULL || cerastes_owns_block(t))
  while (t != NULL) {
    t->right = t->left;
    t = t->left;
  }
}

int main(void)
{
  struct tree *a = leaf(NULL, NULL);
  struct tree *b = leaf(NULL, NULL);
  struct tree *t = leaf(a, b);
  walk(t);
  dispose(t);
  return 0;
}
