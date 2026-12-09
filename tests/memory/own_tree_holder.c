// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0073 items 2 and 4: a holder of a tree (`struct set { CERASTES_OWNING struct tree *root; }`): the holder's site covers its one link leaf with the tree instance; `set_new` gives an empty one, `set_push_leaf` stores a fresh leaf into `root`, `set_release_empty` frees an empty holder, and `main` makes and releases an empty one
// Pre-registered from record 0073 items 2 and 4 and the plan's section 3 (a holder of a tree), before any run; verifies in both modes
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_leaf(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left == NULL && r->right == NULL)
{
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = NULL;
  t->right = NULL;
  t->value = value;
  return t;
}

struct set {
  CERASTES_OWNING struct tree *root;
};

struct set *set_new(void)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->root == NULL)
{
  struct set *s = (struct set *)malloc(sizeof(struct set));
  if (s == NULL) {
    abort();
  }
  s->root = NULL;
  return s;
}

void set_push_leaf(struct set *s, int value)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->root == NULL)
    CERASTES_ENSURES(cerastes_owns_block(s) && s->root != NULL)
{
  struct tree *t = tree_leaf(value);
  s->root = t;
}

void set_release_empty(struct set *s)
    CERASTES_REQUIRES(cerastes_owns_block(s) && s->root == NULL)
{
  free(s);
}

int main(void)
{
  struct set *s = set_new();
  set_release_empty(s);
  return 0;
}
