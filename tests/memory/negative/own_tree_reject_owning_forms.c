// expect: rejected cerastes-unsupported_annotation @ L23
// expect: rejected cerastes-unsupported_annotation @ L34
// expect: rejected cerastes-unsupported_annotation @ L39
// mode: c23, c++20
// twin: tests/memory/own_tree_holder.c
// Pins: 0073 item 3 (home M8): `owning` on a local pointer to a tree node, on a parameter pointing to a structure that holds a tree and on a function whose result does: `unsupported_annotation` at each
// Pre-registered from record 0073 item 3 and own_list_reject_owning_forms.c, before any run; three rejections (UNSURE: the line of a local's rejection, the declaration's)
#include <cerastes.h>
#include <stdlib.h>

struct tree {
  CERASTES_OWNING struct tree *left;
  CERASTES_OWNING struct tree *right;
  int value;
};

struct set {
  CERASTES_OWNING struct tree *root;
};

int owning_local(void)
{
  CERASTES_OWNING struct tree *t = (struct tree *)malloc(sizeof(struct tree));  // <- here
  if (t == NULL) {
    return 1;
  }
  t->left = NULL;
  t->right = NULL;
  t->value = 0;
  free(t);
  return 0;
}

void owning_param(CERASTES_OWNING struct set *s)  // <- here
{
  free(s);
}

CERASTES_OWNING struct set *owning_result(void)  // <- here
{
  abort();
}
