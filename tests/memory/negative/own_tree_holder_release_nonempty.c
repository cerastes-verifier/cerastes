// expect: error precondition @ L61
// mode: c23, c++20
// twin: tests/memory/own_tree_holder.c
// Pins: 0073 item 4 (a holder's call): `main` pushes a leaf into the set and then releases it as if it were empty: the call's pure clause `s->root == NULL` does not hold: one `precondition` at the call
// Pre-registered from record 0073 item 4 by the pattern of own_list_release_nonempty_call.c, before any run; one error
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
  set_push_leaf(s, 1);
  set_release_empty(s);  // <- here
  return 0;
}
