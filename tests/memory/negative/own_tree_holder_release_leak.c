// expect: error leak @ L34
// mode: c23, c++20
// twin: tests/memory/own_tree_holder.c
// Pins: 0073 item 12 (leaks): `set_release` frees the holder and drops whatever tree it owned: the site's closure gave an instance over `s->root`, which the function neither frees nor hands back: one `leak` at the closing brace
// Pre-registered from record 0073 item 12 by the pattern of own_list_release_leak.c, before any run; one error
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

void set_release(struct set *s)
    CERASTES_REQUIRES(cerastes_owns_block(s))
{
  free(s);
}  // <- here
