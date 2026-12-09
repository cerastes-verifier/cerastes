// expect: error postcondition @ L39
// mode: c23, c++20
// twin: tests/memory/own_tree_leaf.c
// Pins: 0073 item 4 (a strengthened postcondition at a site's return; closes the mutation group of the last conjunct of `r->left == NULL && r->right == NULL`): `tree_leaf` promises both children NULL but stores a fresh leaf into `right`: one `postcondition` at the return
// Pre-registered from record 0073 item 4 and the mutation lane's owed group (build/m4.5f5/s1/mut-a/owed-a.md), before any run; one error (UNSURE: the site's closure holds the instance over `r->right`, so no other row fails)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct tree *tree_leaf_plain(int value)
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

struct tree *tree_leaf(int value)
    CERASTES_ENSURES(r, cerastes_owns_block(r) && r->left == NULL && r->right == NULL)
{
  struct tree *c = tree_leaf_plain(value);
  struct tree *t = (struct tree *)malloc(sizeof(struct tree));
  if (t == NULL) {
    abort();
  }
  t->left = NULL;
  t->right = c;
  t->value = value;
  return t;  // <- here
}
