// expect: rejected cerastes-unsupported_declaration @ L21
// expect: rejected cerastes-unsupported_declaration @ L25
// expect: rejected cerastes-unsupported_declaration @ L32
// mode: c23, c++20
// twin: tests/memory/own_tree_holder.c
// Pins: 0073 item 3 (home M8, as 0071 item 3 for a list): a local, a `static` local and a global of a structure that holds a tree are refused at the declaration: no code that walks owners by name may meet a tree leaf
// Pre-registered from record 0073 item 3 and own_list_reject_objects.c, before any run; three `unsupported_declaration` rejections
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

struct set g_set;  // <- here

int use_local(void)
{
  struct set st;  // <- here
  st.root = NULL;
  return st.root == NULL;
}

int use_static(void)
{
  static struct set cache;  // <- here
  return cache.root == NULL;
}
