// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 20 over records 0071 and 0073: the call's tree argument is folded when the call begins and the other argument reads the same node through a plain member: the call's `unfold` stands before the read, so the read is accepted (the program that writes the local itself is `permission` there: Audit A, should-fix 1)
// Written at session 6 after Part A's code (Audit A): not a pre-registered one
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct box {
  struct tree *plain;
};

void tree_dispose(struct tree *t)
    CERASTES_REQUIRES(t == NULL || cerastes_owns_block(t))
{
  if (t != NULL) {
    tree_dispose(t->left);
    tree_dispose(t->right);
    free(t);
  }
}

void tree_set(struct tree *t, int v)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
    CERASTES_ENSURES(cerastes_owns_block(t) && t->value == v)
{
  t->value = v;
}

void tree_expect([[maybe_unused]] struct tree *t, [[maybe_unused]] int v)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t) && v == 3)
    CERASTES_ENSURES(cerastes_owns_block(t))
{
}

void read_through_a_plain_member(struct tree *t)
    CERASTES_REQUIRES(t != NULL && cerastes_owns_block(t))
{
  struct box *b = (struct box *)malloc(sizeof(struct box));
  if (b == NULL) {
    abort();
  }
  tree_set(t, 3);
  b->plain = t;
  tree_expect(t, b->plain->value);
  free(b);
  tree_dispose(t);
}
